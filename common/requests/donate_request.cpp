#include "donate_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

DonateRequest::DonateRequest(std::string username, BundleType bundle):
        username(std::move(username)), bundle(bundle) {}

void DonateRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> DonateRequest::parse() {
    auto buff = BufferConstructor(4 + username.size());
    buff.writeByte(Opcode::DONATE);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(static_cast<uint8_t>(bundle));
    return buff.getBuffer();
}

std::shared_ptr<DonateRequest> DonateRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const auto bundle = static_cast<BundleType>(protocol.readByte());
    return std::make_shared<DonateRequest>(std::move(username), bundle);
}
