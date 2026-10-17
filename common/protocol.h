#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <memory>

#include "libs/socket.h"

#include "command.h"
class Protocol {
private:
    Socket skt;

public:
    explicit Protocol(Socket skt);
    void send_msg(Command& msg);
    void send_msg(int msg);
    std::shared_ptr<Command> recv_message();
};

#endif
