#include "server_printer.h"

#include <iostream>

void ServerPrinter::show_error(const std::string& message) { std::cerr << (message + '\n'); }

void ServerPrinter::show_result(const std::string& message) { std::cout << (message + '\n'); }

void ServerPrinter::show_acceptor_error(const std::string& message) {
    show_error("Acceptor: " + message);
}

void ServerPrinter::show_handler_error(const std::string& message) {
    show_error("ClientHandler: " + message);
}
