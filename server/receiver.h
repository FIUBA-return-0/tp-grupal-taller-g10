#ifndef RECEIVER_H
#define RECEIVER_H

#include <memory>

#include "../common/command_dto.h"
#include "../common/libs/queue.h"
#include "../common/libs/thread.h"

#include "server_protocol.h"


class Receiver: public Thread {
private:
    ServerProtocol& protocol;
    std::shared_ptr<Queue<std::shared_ptr<CommandDTO>>>& receiver_queue;

public:
    explicit Receiver(ServerProtocol& protocol,
                      std::shared_ptr<Queue<std::shared_ptr<CommandDTO>>>& receiver_queue);
    void run() override;

    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;

    Receiver(Receiver&& other) = delete;
    Receiver& operator=(Receiver&& other) = delete;
};

#endif
