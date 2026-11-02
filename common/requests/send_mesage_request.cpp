#include "../opcodes.h"
#include "common/utils/buffer_constructor.h"

#include "send_message_request.h"

SendMessageRequest::SendMessageRequest(const std::string& sender, const std::string& content,
                                       const std::string& receiver = ""):
        sender(sender), content(content), receiver(receiver) {
    opcode = static_cast<int>(Opcode::SEND_MESSAGE);
}

std::shared_ptr<SendMessageRequest> SendMessageRequest::fromProtocol(Protocol& proto) {
    auto sender = proto.readString();
    auto content = proto.readString();
    auto is_collective = proto.readByte();
    std::string receiver = "";
    if (is_collective) {
        receiver = proto.readString();
    }
    return std::make_shared<SendMessageRequest>(sender, content, receiver);
}

std::vector<char> SendMessageRequest::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::SEND_MESSAGE);
    buff.writeInt16(sender.size());
    buff.writeString(sender);
    buff.writeInt16(content.size());
    buff.writeString(content);
    if (receiver.empty()) {
        return buff.getBuffer();
    }
    buff.writeInt16(receiver.size());
    buff.writeString(receiver);
    return buff.getBuffer();
}

std::string SendMessageRequest::getSender() const { return sender; }

std::string SendMessageRequest::getContent() const { return content; }

std::string SendMessageRequest::getReceiver() const { return receiver; }

void SendMessageRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
