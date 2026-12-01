#ifndef SENDER_H
#define SENDER_H

#include <memory>

#include "libs/queue.h"
#include "libs/thread.h"

#include "parseable.h"
#include "protocol.h"

class Sender: public Thread {
private:
    Protocol& protocol;
    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> sender_queue;

public:
    Sender(Protocol& protocol, std::shared_ptr<Queue<std::shared_ptr<IParseable>>> sender_queue);

    void run() override;

    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    Sender(Sender&& other) = delete;
    Sender& operator=(Sender&& other) = delete;
};

#endif
