#include "complete_all_bundles_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"


void CompleteAllBundlesRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> CompleteAllBundlesRequest::parse() {
    auto buff = BufferConstructor(1);
    buff.writeByte(Opcode::COMPLETE_ALL_BUNDLES);
    return buff.getBuffer();
}

std::shared_ptr<CompleteAllBundlesRequest> CompleteAllBundlesRequest::fromProtocol(
        Protocol& protocol) {
    return std::make_shared<CompleteAllBundlesRequest>();
}
