#ifndef STATUS_RESPONSE_H
#define STATUS_RESPONSE_H

#include <memory>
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

public:
    explicit StatusResponse(Opcode op, uint8_t status);

    std::vector<char> parse() override;

    uint8_t getStatus() const;

    static std::shared_ptr<StatusResponse> fromProtocol(Protocol& protocol, Opcode op);

    void accept(ResponseVisitor& visitor) const override;

    ~StatusResponse() override = default;
};

#endif
