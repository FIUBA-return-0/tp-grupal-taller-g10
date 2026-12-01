#ifndef SERVER_CONNECTOR_H
#define SERVER_CONNECTOR_H

#include <optional>
#include <string>
#include <utility>

#include "../../common/libs/thread.h"
#include "../../common/protocol.h"
#include "../../common/utils/response_parser.h"

#include "connection_fails_catalog.h"
#include "connection_status.h"

class ServerConnector: public Thread {
private:
    std::string hostname, servname;
    std::atomic<ConnectionStatus> status;
    std::atomic<ConnectionFailsCatalog> error;
    std::optional<Protocol> protocol;

    ConnectionFailsCatalog getFriendlyMessage(const std::string& e);

public:
    ServerConnector(const std::string& hostname, const std::string& servname);

    void run() override;

    ConnectionStatus getStatus() const;
    ConnectionFailsCatalog getError() const;

    // Lo mueve
    std::optional<Protocol> takeProtocol();

    ServerConnector(const ServerConnector&) = delete;
    ServerConnector& operator=(const ServerConnector&) = delete;

    ServerConnector(ServerConnector&& other) = delete;
    ServerConnector& operator=(ServerConnector&& other) = delete;
};
#endif
