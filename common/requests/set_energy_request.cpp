#include "set_energy_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

SetEnergyRequest::SetEnergyRequest(const std::string& username, int16_t new_energy):
        username(username), new_energy(new_energy) {}

void SetEnergyRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> SetEnergyRequest::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::SET_ENERGY);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(new_energy);
    return buff.getBuffer();
}

std::shared_ptr<SetEnergyRequest> SetEnergyRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto new_energy = protocol.readInt16();
    return std::make_shared<SetEnergyRequest>(username, new_energy);
}
