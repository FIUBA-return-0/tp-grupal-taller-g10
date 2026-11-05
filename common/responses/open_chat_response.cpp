#include "open_chat_response.h"

#include "client/network/response_visitor.h"
#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"


OpenChatResponse::OpenChatResponse(const std::string& username, ChatLog&& history):
        username(username), history(std::move(history)) {}
std::vector<char> OpenChatResponse::parse() {
    auto buff = BufferConstructor(2);

    buff.writeByte(Opcode::OPEN_CHAT);

    buff.writeInt16(username.size());
    buff.writeString(username);

    buff.writeInt16(history.size());
    for (const auto& [sender, content]: history) {
        buff.writeInt16(sender.size());
        buff.writeString(sender);
        buff.writeInt16(content.size());
        buff.writeString(content);
    }

    return buff.getBuffer();
}

std::shared_ptr<OpenChatResponse> OpenChatResponse::fromProtocol(Protocol& protocol) {
    auto user = protocol.readString();
    auto read_history = ChatLog(protocol.readInt16());

    for (uint16_t i = 0; i < read_history.size(); ++i) {
        auto sender = protocol.readString();
        auto content = protocol.readString();
        read_history.emplace_back(sender, content);
    }

    return std::make_shared<OpenChatResponse>(user, std::move(read_history));
}

void OpenChatResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
