#include "status_response.h"

#include <vector>
StatusResponse::StatusResponse(const Opcode op, const uint8_t status): op(op), status(status) {}

std::vector<char> StatusResponse::parse() {
    // no se si vale la pena llamar al buffer constructor por un solo byte ....
    std::vector<char> res;
    res.push_back(static_cast<char>(op));
    return res;
}

uint8_t StatusResponse::get_status() const { return status; }
