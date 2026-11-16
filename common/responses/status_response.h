#ifndef STATUS_RESPONSE_H
#define STATUS_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/opcodes.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

#include "response.h"

class StatusResponse: public IResponse, public IParseable {
private:
    Opcode op;
    uint8_t status;
    std::string message;

public:
    StatusResponse(Opcode op, uint8_t status, const std::string& message);

    std::vector<char> parse() override;

    uint8_t getStatus() const;

    Opcode getOpcode() const;

    const std::string& getMessage() const;

    static std::shared_ptr<StatusResponse> fromProtocol(Protocol& protocol, Opcode op);

    void accept(ResponseVisitor& visitor) const override;

    ~StatusResponse() override = default;
};

#endif
