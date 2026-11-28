#include "player_connections.h"

#include <ranges>
#include <stdexcept>

bool PlayerConnections::add(const std::string& username,
                            const std::shared_ptr<SenderQueue>& queue) {
    return queues.insert_or_assign(username, queue).second;
}

std::shared_ptr<SenderQueue> PlayerConnections::remove(const std::string& username) {
    const auto it = queues.find(username);
    if (it == queues.end()) {
        return nullptr;
    }
    auto queue = it->second;
    queues.erase(it);
    return queue;
}

bool PlayerConnections::contains(const std::string& username) const {
    return queues.contains(username);
}

bool PlayerConnections::empty() const { return queues.empty(); }

std::vector<std::string> PlayerConnections::names() const {
    const auto keys = queues | std::views::keys;
    return {keys.begin(), keys.end()};
}

void PlayerConnections::send(const std::string& username,
                             const std::shared_ptr<IParseable>& msg) const {
    const auto it = queues.find(username);
    if (it == queues.end()) {
        throw std::invalid_argument("Player not found");
    }
    push(*it->second, msg);
}

void PlayerConnections::sendIfConnected(const std::string& username,
                                        const std::shared_ptr<IParseable>& msg) const {
    if (contains(username)) {
        send(username, msg);
    }
}

bool PlayerConnections::push(const std::string& username,
                             const std::shared_ptr<IParseable>& msg) const {
    const auto it = queues.find(username);
    return it != queues.end() && push(*it->second, msg);
}

void PlayerConnections::broadcast(const std::shared_ptr<IParseable>& msg) const {
    for (const auto& queue: queues | std::views::values) {
        push(*queue, msg);
    }
}

bool PlayerConnections::push(SenderQueue& queue, const std::shared_ptr<IParseable>& msg) {
    try {
        queue.push(msg);
        return true;
    } catch (const ClosedQueue&) {
        return false;
    }
}
