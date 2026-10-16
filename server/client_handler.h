#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"

class ClientHandler: public Thread {
private:
    Protocol protocol;
    Sender* sender;
    Receiver* receiver;
    GameMonitor& game_monitor;
    Queue<void*> sender_queue;
    Queue<void*> receiver_queue;

public:
    explicit ClientHandler(Monitor& monitor);

    virtual void run() override;
    void hard_kill();

    ClientHandler(const ClientHandler&) = delete;
    ClientHandler& operator=(const ClientHandler&) = delete;

    ClientHandler(ClientHandler&& other) = delete;
    ClientHandler& operator=(ClientHandler&& other) = delete;
};

#endif
