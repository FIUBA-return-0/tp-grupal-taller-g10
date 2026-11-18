#include "complete_all_bundles_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

CompleteAllBundlesRequest::CompleteAllBundlesRequest(const std::string& username):
        username(username) {}

void CompleteAllBundlesRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> CompleteAllBundlesRequest::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::COMPLETE_ALL_BUNDLES);
    buff.writeInt16(username.size());
    buff.writeString(username);
    return buff.getBuffer();
}

std::shared_ptr<CompleteAllBundlesRequest> CompleteAllBundlesRequest::fromProtocol(
        Protocol& protocol) {
    auto username = protocol.readString();
    return std::make_shared<CompleteAllBundlesRequest>(username);
}
