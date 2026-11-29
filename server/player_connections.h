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

    bool add(const std::string& username, const std::shared_ptr<SenderQueue>& queue);
    std::shared_ptr<SenderQueue> remove(const std::string& username);

    [[nodiscard]] bool contains(const std::string& username) const;
    [[nodiscard]] bool empty() const;
    [[nodiscard]] size_t size() const;
    [[nodiscard]] std::vector<std::string> names() const;
    [[nodiscard]] std::shared_ptr<SenderQueue> queueOf(const std::string& username) const;

    void send(const std::string& username, const std::shared_ptr<IParseable>& msg);
    void sendIfConnected(const std::string& username, const std::shared_ptr<IParseable>& msg);
    bool push(const std::string& username, const std::shared_ptr<IParseable>& msg);
    void broadcast(const std::shared_ptr<IParseable>& msg);

    // jugadores a los que no se les pudo mandar algo (cola llena o cerrada) desde la ultima llamada
    std::unordered_map<std::string, std::shared_ptr<SenderQueue>> takeFailed();

private:
    std::unordered_map<std::string, std::shared_ptr<SenderQueue>> queues;
    std::unordered_map<std::string, std::shared_ptr<SenderQueue>> failed;

    bool push(const std::string& username, const std::shared_ptr<SenderQueue>& queue,
              const std::shared_ptr<IParseable>& msg);
};

#endif
