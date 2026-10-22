#include "game_monitor.h"

#include <memory>

QueuePair GameMonitor::create_party(const std::string& username, const std::string& party_name) {
    /*
     *que hago cuando creo una party?
     *creo la cola de Parseables por la que el cliente le manda al servidor
     *creo una cola de int ( en un futuro parseables ) por la que el servidor le manda al cliente
     *tomo el lock
     *guardo la partida con la queuePair en el diccionario
     */
    auto new_player = Player();
    auto recv_queue = std::make_shared<RecvQueue>();      // cliente -> servidor
    auto player_queue = std::make_shared<SenderQueue>();  // servidor -> cliente

    auto pair = PlayerPair(player_queue, new_player);
    auto new_party = std::make_shared<Party>(recv_queue, pair, username);

    std::lock_guard<std::mutex> guard(lock);

    auto [it, inserted] = parties.try_emplace(party_name, new_party);
    if (!inserted) {
        throw std::invalid_argument("couldnt create the party");
    }
    queues.try_emplace(party_name, recv_queue);

    new_party->start();

    auto res = std::make_shared<Response>(CreateResponse{0});
    player_queue->push(res);

    return join_player_locked(username, party_name, player_queue);
}

QueuePair GameMonitor::join_player(const std::string& username, const std::string& party_name) {
    std::lock_guard<std::mutex> guard(lock);
    return join_player_locked(username, party_name, std::nullopt);
}

QueuePair GameMonitor::join_player_locked(
        const std::string& username, const std::string& party_name,
        std::optional<std::shared_ptr<SenderQueue>> player_queue) {
    /*
     * que hago cuando joineo a alguien a una partida?
     * busco la cola [cliente->servidor] de esa partida en queues
     * si no me pasasron la player_queue ( puede ser porque vine de create_party) la creo
     * [servidor->cliente] devuelvo las dos colas, la creada para el cliente y para el servidor
     */

    const auto party_it = queues.find(party_name);

    if (party_it == queues.end()) {
        throw std::invalid_argument("This party has no players connected");
    }

    if (!player_queue) {
        player_queue = std::make_shared<SenderQueue>();
    }

    const auto it = parties.find(party_name);

    if (it == parties.end()) {
        throw std::invalid_argument("The party does not exist");
    }

    it->second->add_player(username, player_queue.value());

    auto res = std::make_shared<Response>(JoinResponse{0});
    player_queue.value()->push(res);

    return QueuePair{party_it->second, player_queue.value()};
}
