#ifndef SENDER_H
#define SENDER_H

#include <memory>

#include "libs/queue.h"
#include "libs/thread.h"

template <typename T, typename P>
class Sender: public Thread {
private:
    P& protocol;
    std::shared_ptr<Queue<T>>& sender_queue;

public:
    explicit Sender(P& protocol, std::shared_ptr<Queue<T>>& sender_queue):
            protocol(protocol), sender_queue(sender_queue) {}

    void run() override;

    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    Sender(Sender&& other) = delete;
    Sender& operator=(Sender&& other) = delete;
};

#endif
