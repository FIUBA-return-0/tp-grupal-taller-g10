#include "server_connector.h"

ServerConnector::ServerConnector(const std::string& hostname, const std::string& servname):
        hostname(hostname),
        servname(servname),
        status(ConnectionStatus::CONNECTING),
        error(ConnectionFailsCatalog::DEFAULT),
        protocol(std::nullopt) {}

void ServerConnector::run() {
    try {
        protocol.emplace(Socket(hostname.c_str(), servname.c_str()), ResponseParser::fromProtocol);
        status = ConnectionStatus::CONNECTED;
    } catch (const std::exception& e) {
        status = ConnectionStatus::FAILED;
        error = this->getFriendlyMessage(e.what());
    }
}

ConnectionFailsCatalog ServerConnector::getFriendlyMessage(const std::string& e) {
    if (e.find("Servname") != std::string::npos)
        return ConnectionFailsCatalog::SERVNAME_ERROR;
    if (e.find("Name or service not known") != std::string::npos)
        return ConnectionFailsCatalog::HOSTNAME_ERROR;
    if (e.find("refused") != std::string::npos)
        return ConnectionFailsCatalog::REFUSE;
    return ConnectionFailsCatalog::DEFAULT;
}

ConnectionStatus ServerConnector::getStatus() const { return this->status; }

std::optional<Protocol> ServerConnector::takeProtocol() {
    if (this->status != ConnectionStatus::CONNECTED)
        return std::nullopt;

    auto returnable = std::move(*this->protocol);
    this->protocol.reset();
    return returnable;
}

ConnectionFailsCatalog ServerConnector::getError() const { return this->error; }
