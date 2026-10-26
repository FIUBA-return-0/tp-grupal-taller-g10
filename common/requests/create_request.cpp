#include "create_request.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

CreateRequest::CreateRequest(std::string party_name, std::string username):
        opcode(1), party_name(std::move(party_name)), username(std::move(username)) {}

std::vector<char> CreateRequest::parse() {
    auto buff = BufferConstructor(5);
    buff.write_byte(opcode);
    buff.write_int16(username.size());
    buff.write_string(username);
    buff.write_int16(party_name.size());
    buff.write_string(party_name);
    return buff.get_buffer();
}

std::shared_ptr<IParseable> CreateRequest::from_protocol(Protocol& protocol) {

    auto player_name = protocol.read_string();
    auto party_name = protocol.read_string();

    return std::make_shared<CreateRequest>(std::move(party_name), std::move(player_name));
}
