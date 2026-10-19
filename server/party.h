#ifndef PARTY_H
#define PARTY_H

#include <memory>

#include "../common/executable.h"
#include "../common/libs/queue.h"
#include "../common/libs/thread.h"

#include "command_handler.h"

class Party: public Thread {
private:
    Queue<int>& sender_queue;
    Queue<std::shared_ptr<IExecutable>>& recv_queue;
    CommandHandler command_handler;

public:
    Party();

    void run() override;

    Party(const Party&) = delete;
    Party& operator=(const Party&) = delete;

    Party(Party&& other) = delete;
    Party& operator=(Party&& other) = delete;
};

#endif
