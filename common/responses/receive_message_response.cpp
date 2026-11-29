#include "receive_message_response.h"

#include "../opcodes.h"
#include "client/network/response_visitor.h"
#include "common/utils/buffer_constructor.h"

ReceiveMessageResponse::ReceiveMessageResponse(const std::string& sender,
                                               const std::string& content,
                                               const std::string& receiver):
        sender(sender), content(content), receiver(receiver) {}

std::shared_ptr<ReceiveMessageResponse> ReceiveMessageResponse::fromProtocol(Protocol& proto) {
    auto sender = proto.readString();
    auto content = proto.readString();
    auto receiver = proto.readString();
    return std::make_shared<ReceiveMessageResponse>(sender, content, receiver);
}

std::vector<char> ReceiveMessageResponse::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::RECEIVE_MESSAGE);
    buff.writeString(sender);
    buff.writeString(content);
    buff.writeString(receiver);  // 0 si es publico
    return buff.getBuffer();
}

void ReceiveMessageResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
