#ifndef PLAYER_CONNECTIONS_H
#define PLAYER_CONNECTIONS_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/parseable.h"
#include "common/queues_types.h"

class PlayerConnections {
public:
    PlayerConnections(const PlayerConnections&) = delete;
    PlayerConnections& operator=(const PlayerConnections&) = delete;
    PlayerConnections() = default;

    // true si el jugador no estaba conectado; si ya estaba, le reemplaza la cola
    bool add(const std::string& username, const std::shared_ptr<SenderQueue>& queue);
    // la cola que tenia, o nullptr si no estaba conectado
    std::shared_ptr<SenderQueue> remove(const std::string& username);

    [[nodiscard]] bool contains(const std::string& username) const;
    [[nodiscard]] bool empty() const;
    [[nodiscard]] std::vector<std::string> names() const;

    // tira invalid_argument si username no esta conectado
    void send(const std::string& username, const std::shared_ptr<IParseable>& msg) const;
    void sendIfConnected(const std::string& username, const std::shared_ptr<IParseable>& msg) const;
    // false si la cola ya esta cerrada (el cliente se desconecto)
    bool push(const std::string& username, const std::shared_ptr<IParseable>& msg) const;
    void broadcast(const std::shared_ptr<IParseable>& msg) const;

    static bool push(SenderQueue& queue, const std::shared_ptr<IParseable>& msg);

private:
    std::unordered_map<std::string, std::shared_ptr<SenderQueue>> queues;
};

#endif
