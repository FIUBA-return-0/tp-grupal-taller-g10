#ifndef STATUS_RESPONSE_H
#define STATUS_RESPONSE_H
#include <memory>
#include <vector>

#include "common/opcodes.h"
#include "common/parseable.h"
#include "common/protocol.h"


class StatusResponse: public IParseable {
private:
    Opcode op;
    uint8_t status;

public:
    explicit StatusResponse(Opcode op, uint8_t status);
    std::vector<char> parse() override;
    uint8_t getStatus() const;

    static std::shared_ptr<StatusResponse> fromProtocol(Protocol& protocol, Opcode op);
    ~StatusResponse() override = default;
};

#endif
