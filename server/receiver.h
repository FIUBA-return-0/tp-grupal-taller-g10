#ifndef RECEIVER_H
#define RECEIVER_H

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"

class Receiver: public Thread {
private:
    Protocol& protocol;
    Queue<void*>& receiver_queue;

public:
    explicit Receiver(Protocol& protocol, Queue<void*> receiver_queue);
    virtual void run() override;

    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;

    Receiver(Receiver&& other) = delete;
    Receiver& operator=(Receiver&& other) = delete;
};

#endif
