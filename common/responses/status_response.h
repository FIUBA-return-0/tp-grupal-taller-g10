#ifndef STATUS_RESPONSE_H
#define STATUS_RESPONSE_H
#include <vector>

#include "common/opcodes.h"
#include "common/parseable.h"
class StatusResponse: public IParseable {
private:
    Opcode op;
    uint8_t status;

public:
    explicit StatusResponse(Opcode op, uint8_t status);
    std::vector<char> parse() override;
    uint8_t get_status() const;
    ~StatusResponse() override = default;
};

#endif
