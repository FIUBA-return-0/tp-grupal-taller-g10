#include "create_request.h"

#include <cstdint>
#include <utility>

#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

CreateRequest::CreateRequest(std::string party_name, std::string username,
                             CharacterAppearance appearance, std::string map_id):
        PartyMessage(std::move(username), std::move(party_name), Opcode::CREATE, appearance),
        map_id(std::move(map_id)) {}

const std::string& CreateRequest::getMapId() const { return map_id; }

std::vector<char> CreateRequest::parse() {
    const auto base = PartyMessage::parse();

    BufferConstructor buff(base.size() + 2 + map_id.size());

    buff.writeVector(base);
    buff.writeInt16(static_cast<int16_t>(map_id.size()));
    buff.writeString(map_id);

    return buff.getBuffer();
}

void CreateRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::shared_ptr<CreateRequest> CreateRequest::fromProtocol(Protocol& protocol) {
    auto player_name = protocol.readString();
    auto party_name = protocol.readString();
    auto appearance = readAppearance(protocol);
    auto map_id = protocol.readString();

    return std::make_shared<CreateRequest>(std::move(party_name), std::move(player_name),
                                           appearance, std::move(map_id));
}
