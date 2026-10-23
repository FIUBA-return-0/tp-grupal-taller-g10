#include "create_request.h"

#include <stri>
#include <utility>
#include <vector>

#include "common/utils/buffer_constructor.h" ng
CreateRequest::CreateRequest(const std::string& party_name, const std::string& username) {
    this->opcode = 1;
    this->party_name = std::move(party_name);
    this->username = std::move(username);
}
std::vector<char> CreateRequest::parse() {
    auto buff = BufferConstructor(5);
    buff.write_byte(opcode);
    buff.write_uint16(username.size());
    buff.write_string(username);
    buff.write_uint16(party_name.size());
    buff.write_string(party_name);
    return buff.get_buffer();
}
