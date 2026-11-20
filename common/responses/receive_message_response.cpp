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
    buff.writeInt16(sender.size());
    buff.writeString(sender);
    buff.writeInt16(content.size());
    buff.writeString(content);
    buff.writeInt16(receiver.size());  // 0 si es publico
    buff.writeString(receiver);
    return buff.getBuffer();
}

void ReceiveMessageResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
