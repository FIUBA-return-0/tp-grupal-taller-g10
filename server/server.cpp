#include "server.h"

#include <string>
#include <utility>

#include "acceptor.h"

Server::Server(AcceptorProtocol&& protocol): protocol(std::move(protocol)) {}

int Server::run_server() {
    Acceptor acceptor(std::move(protocol), monitor);
    acceptor.start();

    ServerReader::wait_exit_command();

    return EXIT_SUCCESS;
}
