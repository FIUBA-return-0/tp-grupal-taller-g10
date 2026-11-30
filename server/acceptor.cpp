#include "acceptor.h"

#include <string>
#include <utility>

#include "common/libs/liberror.h"
#include "server/messages.h"
#include "utils/server_printer.h"

#include "constants.h"

Acceptor::Acceptor(AcceptorProtocol&& protocol, GameMonitor& monitor):
        protocol(std::move(protocol)), monitor(monitor) {}

void Acceptor::run() {
    while (should_keep_running()) {
        try {
            auto client = std::make_unique<ClientHandler>(protocol.accept_client(), monitor);
            reap();
            client->launch();
            clients.push_back(std::move(client));

        } catch (const std::exception& error) {
            if (should_keep_running()) {
                ServerPrinter::show_acceptor_error(UNEXPECTED_ERROR + std::string(error.what()));

            } else {
                ServerPrinter::show_acceptor_error(ACCEPTOR_SHUTDOWN);
            }
            break;
        }
    }
    clear();
}


void Acceptor::reap() {
    const auto iterator = std::ranges::remove_if(clients, [](const auto& client) {
                              const bool is_alive = client->is_alive();

                              if (!is_alive) {
                                  client->join();
                              }
                              return !is_alive;
                          }).begin();
    clients.erase(iterator, clients.end());
}


void Acceptor::clear() {
    for (const auto& client: clients) {
        try {
            client->hardKill();

        } catch (const LibError& error) {
            ServerPrinter::show_acceptor_error(CLOSING_CLIENT_ERROR + std::string(error.what()));

        } catch (const std::runtime_error& error) {
            ServerPrinter::show_acceptor_error(CLOSING_CLIENT_ERROR + std::string(error.what()));
        }

        client->join();
    }
    clients.clear();
}


void Acceptor::stop() {
    Thread::stop();
    protocol.stop_accepting();
}


Acceptor::~Acceptor() {
    Acceptor::stop();
    Thread::join();
}
