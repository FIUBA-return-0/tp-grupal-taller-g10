#include <exception>
#include <iomanip>
#include <iostream>

#include "common/commands/create_command.h"
#include "common/commands/join_command.h"
#include "common/commands/move_command.h"
#include "common/libs/socket.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "common/utils/serializer.h"


int main() {
    // Socket skt = Socket("127.0.0.1", "8080");
    // Protocol client_protocol = Protocol(std::move(skt));
    // auto comando1 = CreateCommand("partida1", "facundo");
    // auto comando2 = JoinCommand(7, 4, "gero");
    // auto comando0 = MoveCommand(7, 4, 1, 1);

    // for (unsigned char c: comando1.parse()) {
    //     if (std::isprint(c)) {
    //         std::cout << c;
    //     } else {
    //         std::cout << "\\x" << std::hex << std::setw(2) << std::setfill('0')
    //                   << static_cast<int>(c) << std::dec;
    //     }
    // };

    // std::cout << " mandando create command \n";
    // client_protocol.send_req(comando1);
    // auto n = client_protocol.recv_res();
    // std::cout << "\\x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(n)
    //           << std::dec << std::endl;
    //
    // std::cout << " mandando join command \n";
    // client_protocol.send_req(comando2);
    // auto n2 = client_protocol.recv_res();
    // std::cout << "\\x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(n2)
    //           << std::dec << std::endl;
    //
    // std::cout << " mandando move command \n";
    // client_protocol.send_req(comando0);
    // auto n3 = client_protocol.recv_res();
    // std::cout << "\\x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(n3)
    //           << std::dec << std::endl;
}
