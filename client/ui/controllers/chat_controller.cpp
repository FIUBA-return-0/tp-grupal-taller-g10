#include "chat_controller.h"

#include <utility>

#include "../../../common/requests/open_chat_request.h"
#include "../../../common/requests/send_message_request.h"

namespace ChatRules {
constexpr std::size_t MAX_HISTORY = 100;
constexpr char PRIVATE_PREFIX = '@';
constexpr char CHEATS_PREFIX = '/';

constexpr const char* SERVER_NAME = "Server";
constexpr const char* INVALID_COMMAND = "Invalid command";
}  // namespace ChatRules

ChatController::ChatController(ChatView& view, const std::string& username,
                               std::function<void(std::shared_ptr<IParseable>)> send_request,
                               std::function<void()> on_open, std::function<void()> on_close,
                               std::function<bool(const std::string&)> on_command,
                               std::function<void(bool)> on_unread_changed):
        view(view),
        username(username),
        send_request(std::move(send_request)),
        on_open(std::move(on_open)),
        on_close(std::move(on_close)),
        on_command(std::move(on_command)),
        on_unread_changed(std::move(on_unread_changed)) {}

void ChatController::open() {
    send_request(std::make_shared<OpenChatRequest>(username));

    view.setVisible(true);
    on_unread_changed(false);
    on_open();
}

void ChatController::close() {
    view.setVisible(false);
    on_close();
}

void ChatController::toggle() {
    if (view.isVisible())
        close();
    else
        open();
}

void ChatController::sendRequest(const std::string& content, const std::string& receiver) {
    send_request(std::make_shared<SendMessageRequest>(username, content, receiver));
}

bool ChatController::sendMessage(const std::string& text) {
    if (text.empty())
        return false;

    // cheats
    if (text[0] == ChatRules::CHEATS_PREFIX)
        return sendCommand(text);


    // chat publico
    if (text[0] != ChatRules::PRIVATE_PREFIX) {
        sendRequest(text, "");
        return true;
    }

    // chat privado
    const std::size_t space = text.find(' ');
    const bool has_username = space != std::string::npos && space > 1;
    const bool has_content = has_username && space + 1 < text.size();

    if (!has_content) {
        return false;
    }

    const std::string receiver = text.substr(1, space - 1);
    const std::string content = text.substr(space + 1);
    sendRequest(content, receiver);
    return true;
}

ChatEntry ChatController::toChatEntry(const std::string& sender, const std::string& receiver,
                                      const std::string& content) {
    // aviso del server
    if (sender.empty())
        return ChatEntry{ChatRules::SERVER_NAME, content, ChatMessageKind::SYSTEM};

    // publico
    if (receiver.empty())
        return ChatEntry{sender, content, ChatMessageKind::PUBLIC};

    // privado
    return ChatEntry{sender, content, ChatMessageKind::PRIVATE};
}

void ChatController::addChatEntry(ChatEntry entry) {
    history.push_back(std::move(entry));

    if (history.size() > ChatRules::MAX_HISTORY)
        history.erase(history.begin());

    view.setMessages(history);
}

void ChatController::handleHistory(const OpenChatResponse& response) {
    history.clear();

    for (const auto& message: response.history) {
        // cppcheck-suppress useStlAlgorithm
        history.push_back(toChatEntry(message.speaker, message.target, message.content));
    }

    // sacamos los mensajes mas viejos
    while (history.size() > ChatRules::MAX_HISTORY) {
        history.erase(history.begin());
    }

    view.setMessages(history);
}

void ChatController::handleMessage(const ReceiveMessageResponse& response) {
    addChatEntry(toChatEntry(response.sender, response.receiver, response.content));

    if (!view.isVisible() && response.sender != username)
        on_unread_changed(true);
}

bool ChatController::sendCommand(const std::string& text) {
    if (!on_command(text)) {
        showSystemMessage(ChatRules::INVALID_COMMAND);
        return false;
    }
    return true;
}

void ChatController::showSystemMessage(const std::string& message) {
    addChatEntry(ChatEntry{ChatRules::SERVER_NAME, message, ChatMessageKind::SYSTEM});
}
