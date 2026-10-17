#ifndef SENDER_H
#define SENDER_H

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"
#include "common/protocol.h"

class Sender: public Thread {
private:
    Protocol& protocol;
    Queue<int>& sender_queue;

public:
    explicit Sender(Protocol& protocol, Queue<int>& sender_queue);

    void run() override;

    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    Sender(Sender&& other) = delete;
    Sender& operator=(Sender&& other) = delete;
};

#endif
