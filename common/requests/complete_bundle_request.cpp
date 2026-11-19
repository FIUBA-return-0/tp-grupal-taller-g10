#include "complete_bundle_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

CompleteBundleRequest::CompleteBundleRequest(const std::string& username, BundleType bundle_type):
        username(username), bundle_type(bundle_type) {}

void CompleteBundleRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> CompleteBundleRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::COMPLETE_BUNDLE);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(static_cast<uint8_t>(bundle_type));
    return buff.getBuffer();
}

std::shared_ptr<CompleteBundleRequest> CompleteBundleRequest::fromProtocol(Protocol& protocol) {
    std::string username = protocol.readString();
    BundleType bundle_type = static_cast<BundleType>(protocol.readByte());
    return std::make_shared<CompleteBundleRequest>(username, bundle_type);
}
