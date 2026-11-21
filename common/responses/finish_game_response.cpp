#include "finish_game_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

std::shared_ptr<FinishGameResponse> FinishGameResponse::fromProtocol(Protocol&) {
    return std::make_shared<FinishGameResponse>();
}

std::vector<char> FinishGameResponse::parse() {
    auto buff = BufferConstructor(1);
    buff.writeByte(Opcode::FINISH_GAME);
    return buff.getBuffer();
}

// TODO(cliente): agregar visit(const FinishGameResponse&) a ResponseVisitor y despachar aca
void FinishGameResponse::accept(ResponseVisitor&) const {}
