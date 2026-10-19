#ifndef RECEIVER_H
#define RECEIVER_H

#include <memory>

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"
#include "common/executable.h"
#include "common/protocol.h"

using RecvQueue = Queue<std::shared_ptr<IExecutable>>;

class Receiver: public Thread {
private:
    Protocol& protocol;
    std::shared_ptr<RecvQueue>& receiver_queue;

public:
    explicit Receiver(Protocol& protocol, std::shared_ptr<RecvQueue>& receiver_queue);
    void run() override;

    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;

    Receiver(Receiver&& other) = delete;
    Receiver& operator=(Receiver&& other) = delete;
};

#endif
