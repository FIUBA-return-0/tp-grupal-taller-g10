#ifndef SERVER_CONNECTOR_H
#define SERVER_CONNECTOR_H

#include <optional>
#include <string>
#include <utility>

#include "../../common/libs/thread.h"
#include "../../common/protocol.h"
#include "../../common/utils/response_parser.h"

#include "connection_status.h"

class ServerConnector: public Thread {
private:
    std::string hostname, servname;
    std::atomic<ConnectionStatus> status;
    std::optional<Protocol> protocol;
    std::string error;

public:
    ServerConnector(const std::string& hostname, const std::string& servname);

    void run() override;

    ConnectionStatus getStatus() const;
    // Lo mueve
    std::optional<Protocol> takeProtocol();
    const std::string& getError() const;

    ServerConnector(const ServerConnector&) = delete;
    ServerConnector& operator=(const ServerConnector&) = delete;

    ServerConnector(ServerConnector&& other) = delete;
    ServerConnector& operator=(ServerConnector&& other) = delete;
};
#endif
