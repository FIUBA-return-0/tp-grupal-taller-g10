#ifndef RECEIVER_H
#define RECEIVER_H

#include <exception>
#include <functional>
#include <memory>
#include <utility>

#include "libs/queue.h"
#include "libs/thread.h"

#include "protocol.h"

class Receiver: public Thread {
private:
    Protocol& protocol;
    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue;
    std::function<void(std::shared_ptr<IParseable>)> handler;
    std::atomic<bool> disconnected{false};

public:
    Receiver(Protocol& protocol, std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue,
             std::function<void(std::shared_ptr<IParseable>)> handler = {});

    void run() override;

    bool wasDisconnected() const;
    // Receiver(const Receiver&) = delete;
    // Receiver& operator=(const Receiver&) = delete;

    // Receiver(Receiver&& other) = delete;
    // Receiver& operator=(Receiver&& other) = delete;
};

#endif
