#include "complete_bundle_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

CompleteBundleRequest::CompleteBundleRequest(uint8_t bundle_type): bundle_type(bundle_type) {}

void CompleteBundleRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> CompleteBundleRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::COMPLETE_BUNDLE);
    buff.writeByte(bundle_type);
    return buff.getBuffer();
}

std::shared_ptr<CompleteBundleRequest> CompleteBundleRequest::fromProtocol(Protocol& protocol) {
    uint8_t bundle_type = protocol.readByte();
    return std::make_shared<CompleteBundleRequest>(bundle_type);
}
