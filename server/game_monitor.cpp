#include "game_monitor.h"

#include <memory>

std::shared_ptr<RecvQueue> GameMonitor::create_party(const std::string& username,
                                                     const std::string& party_name,
                                                     std::shared_ptr<SenderQueue> player_queue) {
    /*
     *que hago cuando creo una party?
     *ahora creo el jugador, la cola que va a usar para comunicarse con el servidor y nada mas
     *despues lo meto en el diccionario y
     */
    auto new_player = Player();
    auto recv_queue = std::make_shared<RecvQueue>();  // cliente -> servidor

    auto pair = PlayerPair(player_queue, new_player);
    auto new_party = std::make_shared<Party>(recv_queue, pair, username);

    std::lock_guard<std::mutex> guard(lock);

    auto [it, inserted] = parties.try_emplace(party_name, new_party);
    if (!inserted) {
        throw std::invalid_argument("could not create the party");
    }

    new_party->start();


    return recv_queue;
}

std::shared_ptr<RecvQueue> GameMonitor::join_player(
        const std::string& username, const std::string& party_name,
        const std::shared_ptr<SenderQueue>&
                player_queue) {  // const ref por recomendacion de clion mirar elconnect
    std::lock_guard<std::mutex> guard(lock);
    auto party_it = parties.find(party_name);

    if (party_it == parties.end()) {
        throw std::invalid_argument("party not found");
    }

    return party_it->second->connect(username, player_queue);
}
