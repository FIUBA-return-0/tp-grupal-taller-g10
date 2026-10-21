#include <iostream>

#include "../common/libs/socket.h"

#include "acceptor_protocol.h"
#include "server.h"

enum { PROGRAM, PORT };

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Too few arguments\n";
        return EXIT_FAILURE;
    }

    try {
        Socket socket(argv[PORT]);
        AcceptorProtocol protocol(std::move(socket));
        Server server(std::move(protocol));

        return server.run_server();

    } catch (const std::exception& error) {
        std::cerr << std::string(error.what()) << '\n';
        return EXIT_FAILURE;
    }
}
