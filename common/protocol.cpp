#include "protocol.h"

#include <memory>
#include <stdexcept>
#include <utility>

#include "move_command.h"
Protocol::Protocol(Socket skt): skt(std::move(skt)) {}

void Protocol::send_msg(Command& msg) {
    const auto aux = msg.parse();
    if (const int s = skt.sendall(msg.parse().data(), aux.size()); s == 0) {
        throw std::runtime_error("Error: Message not sent");
    }
}
void Protocol::send_msg(const int msg) {
    const char aux = static_cast<char>(msg);
    if (const int s = skt.sendall(&aux, sizeof(int)); s == 0) {
        throw std::runtime_error("Error: Message not sent");
    }
}

std::shared_ptr<Command> Protocol::recv_message() {
    return std::make_shared<MoveCommand>(1, 1, 1, 1);
}
