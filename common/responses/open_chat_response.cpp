#include "open_chat_response.h"

#include "client/network/response_visitor.h"
#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"


OpenChatResponse::OpenChatResponse(const std::string& username, std::vector<message_t>&& history):
        username(username), history(std::move(history)) {}

std::vector<char> OpenChatResponse::parse() {
    auto buff = BufferConstructor(2);

    buff.writeByte(Opcode::OPEN_CHAT);

    buff.writeInt16(username.size());
    buff.writeString(username);

    buff.writeInt16(history.size());

    for (const auto& [sender, target, content]: history) {
        buff.writeInt16(sender.size());
        buff.writeString(sender);
        buff.writeInt16(content.size());
        buff.writeString(content);
        buff.writeInt16(target.size());  // 0 si es publico
        buff.writeString(target);
    }

    return buff.getBuffer();
}

std::shared_ptr<OpenChatResponse> OpenChatResponse::fromProtocol(Protocol& protocol) {
    auto user = protocol.readString();
    auto n = protocol.readInt16();
    std::vector<message_t> read_history;

    for (uint16_t i = 0; i < n; ++i) {
        const auto sender = protocol.readString();
        const auto content = protocol.readString();
        const auto target = protocol.readString();
        read_history.push_back({sender, target, content});
    }

    return std::make_shared<OpenChatResponse>(user, std::move(read_history));
}

void OpenChatResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
