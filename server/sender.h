#ifndef SENDER_H
#define SENDER_H

#include <memory>

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"

#include "server_protocol.h"

using SendQueue = Queue<int>;

class Sender: public Thread {
private:
    ServerProtocol& protocol;
    std::shared_ptr<SendQueue>& sender_queue;

public:
    explicit Sender(ServerProtocol& protocol, std::shared_ptr<SendQueue>& sender_queue);

    void run() override;

    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    Sender(Sender&& other) = delete;
    Sender& operator=(Sender&& other) = delete;
};

#endif
