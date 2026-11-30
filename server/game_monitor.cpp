#include "game_monitor.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>

#include "common/opcodes.h"
#include "common/paths.h"
#include "common/queues_types.h"
#include "common/responses/party_response.h"
#include "common/responses/status_response.h"
#include "server/messages.h"
#include "utils/configuration.h"
#include "utils/persistence_parser.h"

#include "constants.h"
#include "party_store.h"

namespace {
// mundo para retomar partidas guardadas antes de que se registrara cual se eligio al crearlas
const char DEFAULT_MAP_ID[] = "demo";
}  // namespace

GameMonitor::GameMonitor(): existing_codes(persistence.parseExistingParties()) {
    for (const auto& code: existing_codes | std::views::keys) {
        parties.try_emplace(code, nullptr);
    }
}

PartyMembership GameMonitor::create_party(const std::string& username,
                                          const std::string& party_name,
                                          const std::shared_ptr<SenderQueue>& player_queue,
                                          const CharacterAppearance& appearance,
                                          const std::string& map_id) {
    const auto available_maps = getAvailableMaps();
    if (std::ranges::find(available_maps, map_id) == available_maps.end()) {
        throw std::invalid_argument(UNKNOWN_MAP + map_id);
    }
    auto recv_queue = std::make_shared<RecvQueue>(RECEIVER_BOUND);
    std::lock_guard<std::mutex> guard(lock);

    std::string new_code;
    for (size_t n = existing_codes.size() + 1;
         new_code.empty() || existing_codes.contains(new_code); ++n) {
        new_code = PARTY_CODE_PREFIX + std::to_string(n);
    }
    if (parties.contains(new_code)) {
        throw std::invalid_argument(COULD_NOT_CREATE_PARTY);
    }

    player_queue->push(std::make_shared<StatusResponse>(Opcode::CREATE, STATUS_OK, PARTY_CREATED));
    player_queue->push(std::make_shared<PartyResponse>(username, party_name, Opcode::NEW_PLAYER,
                                                       appearance, new_code));

    persistence.registerParty(new_code, party_name, map_id);
    persistence.registerPlayer(username, new_code, appearance);
    const auto appearances = persistence.parsePlayers(new_code);

    auto new_party = std::make_shared<Party>(recv_queue, player_queue, username, new_code,
                                             party_name, appearances, map_id);
    parties.try_emplace(new_code, new_party);
    existing_codes.try_emplace(new_code, party_name);
    new_party->start();
    return {recv_queue, new_party};
}

JoinStatus GameMonitor::join(const std::string& username, const std::string& code,
                             const std::shared_ptr<SenderQueue>& player_queue,
                             PartyMembership& membership) {
    std::lock_guard<std::mutex> guard(lock);
    if (!existing_codes.contains(code)) {
        player_queue->push(std::make_shared<StatusResponse>(
                Opcode::JOIN, static_cast<uint8_t>(JoinStatus::NOT_FOUND), PARTY_NOT_FOUND));
        return JoinStatus::NOT_FOUND;
    }

    if (isFull(code, username)) {
        player_queue->push(std::make_shared<StatusResponse>(
                Opcode::JOIN, static_cast<uint8_t>(JoinStatus::FULL), PARTY_FULL));
        return JoinStatus::FULL;
    }

    const auto players = persistence.parsePlayers(code);
    const auto player = players.find(username);
    if (player == players.end()) {
        player_queue->push(std::make_shared<StatusResponse>(
                Opcode::JOIN, static_cast<uint8_t>(JoinStatus::NOT_JOINED),
                CUSTOMIZE_YOUR_CHARACTER));
        return JoinStatus::NOT_JOINED;
    }
    player_queue->push(std::make_shared<StatusResponse>(
            Opcode::JOIN, static_cast<uint8_t>(JoinStatus::ALREADY_JOINED), JOINED));
    membership = enter_party(username, code, player_queue, player->second);
    return JoinStatus::ALREADY_JOINED;
}

PartyMembership GameMonitor::customize_player(const std::string& username, const std::string& code,
                                              const std::shared_ptr<SenderQueue>& player_queue,
                                              const CharacterAppearance& appearance) {
    std::lock_guard<std::mutex> guard(lock);
    if (!existing_codes.contains(code)) {
        throw std::invalid_argument(PARTY_NOT_FOUND);
    }
    const auto players = persistence.parsePlayers(code);
    if (players.contains(username)) {
        throw std::invalid_argument(ALREADY_JOINED_PARTY);
    }
    // se vuelve a chequear: entre el JOIN y la personalizacion pudo haber entrado otro
    if (isFull(code, username)) {
        throw std::invalid_argument(PARTY_FULL);
    }

    persistence.registerPlayer(username, code, appearance);
    player_queue->push(
            std::make_shared<StatusResponse>(Opcode::CUSTOMIZE_CHARACTER, STATUS_OK, PARTY_JOINED));
    return enter_party(username, code, player_queue, appearance);
}

bool GameMonitor::isFull(const std::string& code, const std::string& username) {
    const auto& party = parties.at(code);
    return party && party->connectedPlayersExcept(username) >=
                            Configuration::getInstance()->getGameConfig().max_players;
}

std::vector<std::string> GameMonitor::getAvailableMaps() {
    const std::filesystem::path base = paths::data(AVAILABLE_MAPS_DIR);
    std::vector<std::string> res;
    for (const auto& entry: std::filesystem::directory_iterator(base)) {
        if (entry.is_regular_file() && entry.path().extension() == MAP_FILE_EXTENSION)
            res.push_back(entry.path().stem().string());
    }
    return res;
}

PartyMembership GameMonitor::enter_party(const std::string& username, const std::string& code,
                                         const std::shared_ptr<SenderQueue>& player_queue,
                                         const CharacterAppearance& appearance) {
    player_queue->push(std::make_shared<PartyResponse>(username, existing_codes.at(code),
                                                       Opcode::NEW_PLAYER, appearance, code));

    auto& party = parties.at(code);
    std::shared_ptr<RecvQueue> recv_queue;
    const auto appearances = persistence.parsePlayers(code);

    if (party) {
        recv_queue = party->connect(username, player_queue, existing_codes.at(code), appearances);
        if (!recv_queue) {
            party->join();
            party.reset();
        }
    }
    if (!party) {
        recv_queue = std::make_shared<RecvQueue>(RECEIVER_BOUND);
        const auto map_id = persistence.parseMapId(code).value_or(DEFAULT_MAP_ID);
        party = std::make_shared<Party>(recv_queue, player_queue, username, code,
                                        existing_codes.at(code), appearances, map_id);
        party->start();
    }
    return {recv_queue, party};
}

void GameMonitor::shutdown() {
    std::lock_guard<std::mutex> guard(lock);
    for (auto& [code, party]: parties) {
        if (party) {
            party->stop();
            party->join();
            party.reset();
        }
    }
}

GameMonitor::~GameMonitor() { shutdown(); }
