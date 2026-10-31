/*
#include "select_slot_request.h"

#include "../../server/request_visitor.h"
#include "common/utils/buffer_constructor.h"


SelectSlotRequest::SelectSlotRequest(std::string username, uint8_t slot) :
    username(username), slot_index(slot) {
        opcode = Opcode::SELECT_SLOT;
    }

const std::string& SelectSlotRequest::getUsername() const { return username; }

uint8_t SelectSlotRequest::getSlotIndex() const { return slot_index; }

// void SelectSlotRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> SelectSlotRequest::parse() {
    auto buff = BufferConstructor(4 + username.size());
    buff.writeByte(opcode);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(slot_index);

    return buff.getBuffer();
}

std::shared_ptr<SelectSlotRequest> SelectSlotRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto slot_index = protocol.readByte();

    return std::make_shared<SelectSlotRequest>(std::move(username), slot_index);
}
*/
