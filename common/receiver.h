#ifndef RECEIVER_H
#define RECEIVER_H

#include <exception>
#include <memory>

#include "libs/queue.h"
#include "libs/thread.h"

template <typename T, typename P>
class Receiver: public Thread {
private:
    P& protocol;
    std::shared_ptr<Queue<T>>& receiver_queue;

public:
    explicit Receiver(P& protocol, std::shared_ptr<Queue<T>>& receiver_queue):
            protocol(protocol), receiver_queue(receiver_queue) {}

    void run() override;

    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;

    Receiver(Receiver&& other) = delete;
    Receiver& operator=(Receiver&& other) = delete;
};

#endif
