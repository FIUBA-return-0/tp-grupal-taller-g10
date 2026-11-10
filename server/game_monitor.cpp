#include "game_monitor.h"

#include <cstdint>
#include <memory>
#include <ranges>

#include "common/queues_types.h"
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
    /*
     *que hago cuando creo una party?
     *ahora creo el jugador, la cola que va a usar para comunicarse con el servidor y nada mas
     *despues lo meto en el diccionario
     */
    auto recv_queue = std::make_shared<RecvQueue>();  // cliente -> servidor

    auto new_party = std::make_shared<Party>(recv_queue, player_queue, username);

    std::lock_guard<std::mutex> guard(lock);

    std::string new_code;
    for (size_t n = existing_codes.size() + 1;
         new_code.empty() || existing_codes.contains(new_code); ++n) {
        new_code = "P" + std::to_string(n);
    }

    auto [it, inserted] = parties.try_emplace(new_code, new_party);
    if (!inserted) {
        throw std::invalid_argument("could not create the party");
    }

    existing_codes.try_emplace(new_code, party_name);
    persistence.registerParty(new_code, party_name);
    persistence.registerPlayer(username, new_code, character_appearance);
    new_party->start();

    return recv_queue;
}

std::shared_ptr<RecvQueue> GameMonitor::join_player(
        const std::string& username, const std::string& code,
        const std::shared_ptr<SenderQueue>& player_queue,
        const CharacterAppearance& character_appearance) {
    std::lock_guard<std::mutex> guard(lock);
    if (!existing_codes.contains(code)) {
        throw std::invalid_argument("party not found");
    }

    const auto party_it = parties.find(code);
    if (party_it == parties.end()) {
        throw std::invalid_argument("party not found");
    }

    std::shared_ptr<RecvQueue> recv_queue;
    if (!party_it->second) {
        recv_queue = std::make_shared<RecvQueue>();
        const auto new_party = std::make_shared<Party>(recv_queue, player_queue, username);
        party_it->second = new_party;
        new_party->start();
    } else {
        recv_queue = party_it->second->connect(username, player_queue);
    }

    persistence.registerPlayer(username, code, character_appearance);
    return recv_queue;
}
