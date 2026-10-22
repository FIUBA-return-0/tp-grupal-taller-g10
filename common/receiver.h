#ifndef RECEIVER_H
#define RECEIVER_H

#include <exception>
#include <memory>
#include <utility>

#include "libs/queue.h"
#include "libs/thread.h"

template <typename T, typename P>
class Receiver: public Thread {
private:
    P& protocol;
    std::shared_ptr<Queue<std::shared_ptr<T>>> receiver_queue;

public:
    explicit Receiver(P& protocol, std::shared_ptr<Queue<std::shared_ptr<T>>> receiver_queue):
            protocol(protocol), receiver_queue(receiver_queue) {}

    void run() override {
        while (should_keep_running()) {
            try {
                auto message = protocol.recv_req();
                receiver_queue->try_push(std::make_shared<T>(std::move(message)));
            } catch (const std::exception& e) {
                break;
            }
        }
    }

    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;

    Receiver(Receiver&& other) = delete;
    Receiver& operator=(Receiver&& other) = delete;
};

#endif
