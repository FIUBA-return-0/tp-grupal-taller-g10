#include "player_connections.h"

#include <ranges>
#include <stdexcept>
#include <utility>

#include "server/messages.h"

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

size_t PlayerConnections::size() const { return queues.size(); }

std::vector<std::string> PlayerConnections::names() const {
    const auto keys = queues | std::views::keys;
    return {keys.begin(), keys.end()};
}

std::shared_ptr<SenderQueue> PlayerConnections::queueOf(const std::string& username) const {
    const auto it = queues.find(username);
    return it == queues.end() ? nullptr : it->second;
}

void PlayerConnections::send(const std::string& username, const std::shared_ptr<IParseable>& msg) {
    const auto it = queues.find(username);
    if (it == queues.end()) {
        throw std::invalid_argument(PLAYER_NOT_FOUND);
    }
    push(username, it->second, msg);
}

void PlayerConnections::sendIfConnected(const std::string& username,
                                        const std::shared_ptr<IParseable>& msg) {
    if (contains(username)) {
        send(username, msg);
    }
}

bool PlayerConnections::push(const std::string& username, const std::shared_ptr<IParseable>& msg) {
    const auto it = queues.find(username);
    return it != queues.end() && push(username, it->second, msg);
}

void PlayerConnections::broadcast(const std::shared_ptr<IParseable>& msg) {
    for (const auto& [username, queue]: queues) {
        push(username, queue, msg);
    }
}

std::unordered_map<std::string, std::shared_ptr<SenderQueue>> PlayerConnections::takeFailed() {
    return std::exchange(failed, {});
}

bool PlayerConnections::push(const std::string& username, const std::shared_ptr<SenderQueue>& queue,
                             const std::shared_ptr<IParseable>& msg) {
    try {
        if (queue->try_push(msg)) {
            return true;
        }
    } catch (const ClosedQueue&) {}
    failed.insert_or_assign(username, queue);
    return false;
}
