#include "receive_message_response.h"

#include "../opcodes.h"
#include "common/utils/buffer_constructor.h"

ReceiveMessageResponse::ReceiveMessageResponse(const std::string& sender,
                                               const std::string& content):
        sender(sender), content(content) {
    opcode = static_cast<uint8_t>(Opcode::RECEIVE_MESSAGE);
}

std::shared_ptr<ReceiveMessageResponse> ReceiveMessageResponse::fromProtocol(Protocol& proto) {
    auto sender = proto.readString();
    auto content = proto.readString();
    return std::make_shared<ReceiveMessageResponse>(sender, content);
}

std::vector<char> ReceiveMessageResponse::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::RECEIVE_MESSAGE);
    buff.writeInt16(sender.size());
    buff.writeString(sender);
    buff.writeInt16(content.size());
    buff.writeString(content);
    return buff.getBuffer();
}

std::string ReceiveMessageResponse::getSender() const { return sender; }

std::string ReceiveMessageResponse::getContent() const { return content; }
