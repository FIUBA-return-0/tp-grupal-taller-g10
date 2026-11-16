#include "chat_controller.h"

#include <utility>

#include "../../../common/requests/open_chat_request.h"
#include "../../../common/requests/send_message_request.h"

ChatController::ChatController(ChatView& view, const std::string& username,
                               std::function<bool(std::shared_ptr<IParseable>)> send_request,
                               std::function<void()> on_open, std::function<void()> on_close):
        view(view),
        username(username),
        send_request(std::move(send_request)),
        on_open(std::move(on_open)),
        on_close(std::move(on_close)) {}

void ChatController::open() {
    send_request(std::make_shared<OpenChatRequest>(username));

    view.setVisible(true);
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

bool ChatController::sendMessage(const std::string& text) {
    if (text.empty())
        return false;

    return send_request(std::make_shared<SendMessageRequest>(username, text, ""));
}

std::string ChatController::formatMessage(const std::string& sender, const std::string& message) {
    return sender + ": " + message + "\n";
}

void ChatController::handleHistory(const OpenChatResponse& response) {
    history.clear();

    for (const auto& message: response.history) {
        history += formatMessage(message.speaker, message.content);
    }

    view.setHistoryText(history);
}

void ChatController::handleMessage(const ReceiveMessageResponse& response) {
    history += formatMessage(response.sender, response.content);
    view.setHistoryText(history);
}
