#ifndef CHAT_CONTROLLER_H
#define CHAT_CONTROLLER_H

#include <functional>
#include <memory>
#include <string>

#include "../../../common/parseable.h"
#include "../../../common/responses/open_chat_response.h"
#include "../../../common/responses/receive_message_response.h"
#include "../hud/chat_view.h"

class ChatController {
private:
    ChatView& view;
    const std::string& username;
    std::string history;

    std::function<bool(std::shared_ptr<IParseable>)> send_request;
    std::function<void()> on_open;
    std::function<void()> on_close;

    static std::string formatMessage(const std::string& sender, const std::string& message);

public:
    ChatController(ChatView& view, const std::string& username,
                   std::function<bool(std::shared_ptr<IParseable>)> send_request,
                   std::function<void()> on_open, std::function<void()> on_close);

    void open();

    void close();

    void toggle();

    bool sendMessage(const std::string& text);

    void handleHistory(const OpenChatResponse& response);

    void handleMessage(const ReceiveMessageResponse& response);
};

#endif
