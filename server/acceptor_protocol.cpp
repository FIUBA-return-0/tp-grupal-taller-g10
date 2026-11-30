#include "acceptor_protocol.h"

#include <iostream>
#include <string>
#include <utility>

#include "common/libs/liberror.h"
#include "common/protocol.h"
#include "common/utils/request_parser.h"
#include "server/messages.h"
#include "utils/server_printer.h"

#include "constants.h"

AcceptorProtocol::AcceptorProtocol(Socket&& socket): acceptor(std::move(socket)) {}

Protocol AcceptorProtocol::accept_client() {
    Socket peer = acceptor.accept();
    return Protocol(std::move(peer), RequestParser::fromProtocol);
}

void AcceptorProtocol::stop_accepting() {
    try {
        acceptor.shutdown(SHUT_RDWR);
    } catch (const LibError& error) {
        ServerPrinter::show_acceptor_error(SHUTDOWN_ERROR + std::string(error.what()));
    }

    try {
        acceptor.close();
    } catch (const std::runtime_error& error) {
        ServerPrinter::show_acceptor_error(CLOSING_SOCKET_ERROR + std::string(error.what()));
    }
}
