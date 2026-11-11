#include "game_monitor.h"

#include <cstdint>
#include <memory>
#include <ranges>

#include "common/opcodes.h"
#include "common/queues_types.h"
#include "common/responses/party_response.h"
#include "common/responses/status_response.h"
#include "utils/persistence_parser.h"

GameMonitor::GameMonitor():
        persistence(PersistenceParser()), existing_codes(persistence.parseExistingParties()) {
    for (const auto& code: existing_codes | std::views::keys) {
        parties.try_emplace(code, nullptr);
    }
}

std::shared_ptr<RecvQueue> GameMonitor::create_party(
        const std::string& username, const std::string& party_name,
        const std::shared_ptr<SenderQueue>& player_queue,
        const CharacterAppearance& character_appearance) {
    auto recv_queue = std::make_shared<RecvQueue>();

    std::lock_guard<std::mutex> guard(lock);

    std::string new_code;
    for (size_t n = existing_codes.size() + 1;
         new_code.empty() || existing_codes.contains(new_code); ++n) {
        new_code = "P" + std::to_string(n);
    }

    if (parties.contains(new_code)) {
        throw std::invalid_argument("could not create the party");
    }

    persistence.registerParty(new_code, party_name);
    persistence.registerPlayer(username, new_code, character_appearance);
    player_queue->push(std::make_shared<StatusResponse>(Opcode::CREATE, 0, "Succesfully created!"));
    player_queue->push(std::make_shared<PartyResponse>(username, party_name, Opcode::NEW_PLAYER,
                                                       character_appearance));

    auto new_party = std::make_shared<Party>(recv_queue, player_queue, username);

    parties.try_emplace(new_code, new_party);
    existing_codes.try_emplace(new_code, party_name);
    new_party->start();

    return recv_queue;
}

std::shared_ptr<RecvQueue> GameMonitor::join_player(
        const std::string& username, const std::string& code,
        const std::shared_ptr<SenderQueue>& player_queue,
        const CharacterAppearance& character_appearance) {
    std::lock_guard<std::mutex> guard(lock);

    const auto code_it = existing_codes.find(code);
    if (code_it == existing_codes.end()) {
        throw std::invalid_argument("party not found");
    }

    const auto party_it = parties.find(code);
    if (party_it == parties.end()) {
        throw std::invalid_argument("party not found");
    }

    persistence.registerPlayer(username, code, character_appearance);
    player_queue->push(std::make_shared<StatusResponse>(Opcode::JOIN, 0, "Succesfully joined!"));
    player_queue->push(std::make_shared<PartyResponse>(username, code_it->second,
                                                       Opcode::NEW_PLAYER, character_appearance));

    auto& party = party_it->second;
    std::shared_ptr<RecvQueue> recv_queue;

    if (party) {
        recv_queue = party->connect(username, player_queue);
        if (!recv_queue) {
            party->join();
            party.reset();
        }
    }

    if (!party) {
        recv_queue = std::make_shared<RecvQueue>();
        party = std::make_shared<Party>(recv_queue, player_queue, username);
        party->start();
    }

    return recv_queue;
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
