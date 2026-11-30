#include <iostream>

#include "../common/libs/socket.h"
#include "server/messages.h"

#include "acceptor_protocol.h"
#include "server.h"

enum { PROGRAM, PORT, MODE, EXPECTED_ARGS };

int main(int argc, char* argv[]) {
    if (argc != EXPECTED_ARGS) {
        std::cerr << WRONG_ARGUMENTS;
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
