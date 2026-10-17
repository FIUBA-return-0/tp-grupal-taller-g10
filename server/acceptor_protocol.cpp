#include "acceptor_protocol.h"

#include <iostream>
#include <string>
#include <utility>

#include <liberror.h>

#include "server_printer.h"

AcceptorProtocol::AcceptorProtocol(Socket&& socket): acceptor(std::move(socket)) {}

Protocol AcceptorProtocol::accept_client() {
    Socket peer = acceptor.accept();
    return Protocol(std::move(peer));
}

void AcceptorProtocol::stop_accepting() {
    try {
        acceptor.shutdown(2);
    } catch (const LibError& error) {
        ServerPrinter::show_acceptor_error("Error: " + std::string(error.what()));
    }

    try {
        acceptor.close();
    } catch (const std::runtime_error& error) {
        ServerPrinter::show_acceptor_error("Error: " + std::string(error.what()));
    }
}
