#include "server_connector.h"

ServerConnector::ServerConnector(const std::string& hostname, const std::string& servname):
        hostname(hostname),
        servname(servname),
        status(ConnectionStatus::CONNECTING),
        protocol(std::nullopt) {}

void ServerConnector::run() {
    try {
        protocol.emplace(Socket(hostname.c_str(), servname.c_str()), ResponseParser::fromProtocol);
        status = ConnectionStatus::CONNECTED;
    } catch (const std::exception& e) {
        status = ConnectionStatus::FAILED;
        error = e.what();
    }
}

ConnectionStatus ServerConnector::getStatus() const { return this->status; }

std::optional<Protocol> ServerConnector::takeProtocol() {
    if (this->status != ConnectionStatus::CONNECTED)
        return std::nullopt;

    auto returnable = std::move(*this->protocol);
    this->protocol.reset();
    return returnable;
}

const std::string& ServerConnector::getError() const { return this->error; }
