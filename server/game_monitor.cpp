#include "game_monitor.h"

#include <cstdint>
#include <memory>

#include "common/queues_types.h"

#include "persistence_parser.h"

GameMonitor::GameMonitor():
        persistence(PersistenceParser()), existing_codes(persistence.parseExistingParties()) {
    for (const auto& [code, party_name]: existing_codes) {
        parties.try_emplace(party_name, nullptr);
    }
}

std::shared_ptr<RecvQueue> GameMonitor::create_party(
        const std::string& username, const std::string& party_name,
        const std::shared_ptr<SenderQueue>& player_queue) {
    /*
     *que hago cuando creo una party?
     *ahora creo el jugador, la cola que va a usar para comunicarse con el servidor y nada mas
     *despues lo meto en el diccionario
     */
    auto recv_queue = std::make_shared<RecvQueue>();  // cliente -> servidor

    auto pair = PlayerPair(player_queue, Player());
    auto new_party = std::make_shared<Party>(recv_queue, pair, username);

    std::lock_guard<std::mutex> guard(lock);

    std::string new_code = "P" + std::to_string(existing_codes.size() + 1);

    auto [it, inserted] = parties.try_emplace(party_name, new_party);
    if (!inserted) {
        throw std::invalid_argument("could not create the party");
    }

    existing_codes.try_emplace(new_code, party_name);
    persistence.registerParty(new_code, party_name);

    new_party->start();

    return recv_queue;
}

std::shared_ptr<RecvQueue> GameMonitor::join_player(
        const std::string& username, const std::string& code,
        const std::shared_ptr<SenderQueue>&
                player_queue) {  // const ref por recomendacion de clion mirar elconnect
    std::lock_guard<std::mutex> guard(lock);
    auto code_it = existing_codes.find(code);
    if (code_it == existing_codes.end()) {
        throw std::invalid_argument("party not found");
    }

    std::string party_name = code_it->second;
    auto party_it = parties.find(party_name);
    if (!party_it->second) {
        auto recv_queue = std::make_shared<RecvQueue>();
        auto pair = PlayerPair(player_queue, Player());
        auto new_party = std::make_shared<Party>(recv_queue, pair, username);
        party_it->second = new_party;
        new_party->start();
        return recv_queue;
    }

    return party_it->second->connect(username, player_queue);
}
