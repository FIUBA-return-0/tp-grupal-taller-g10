#ifndef RECEIVER_H
#define RECEIVER_H

#include <exception>
#include <memory>
#include <utility>

#include "libs/queue.h"
#include "libs/thread.h"

#include "protocol.h"


class ClientHandler;
class Receiver: public Thread {
private:
    Protocol& protocol;
    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue;
    ClientHandler* client_handler;

public:
    Receiver(Protocol& protocol, std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue,
             ClientHandler* client_handler);

    void run() override;

    // Receiver(const Receiver&) = delete;
    // Receiver& operator=(const Receiver&) = delete;

    Receiver(Receiver&& other) = delete;
    Receiver& operator=(Receiver&& other) = delete;
};

#endif
