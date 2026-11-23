#ifndef CHAT_CONTROLLER_H
#define CHAT_CONTROLLER_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "../../../common/parseable.h"
#include "../../../common/responses/open_chat_response.h"
#include "../../../common/responses/receive_message_response.h"
#include "../hud/chat_view.h"

class ChatController {
private:
    ChatView& view;
    const std::string& username;
    std::vector<ChatEntry> history;

    std::function<bool(std::shared_ptr<IParseable>)> send_request;
    std::function<void()> on_open;
    std::function<void()> on_close;
    std::function<bool(const std::string&)> on_command;
    std::function<void(bool)> on_unread_changed;

    static ChatEntry toChatEntry(const std::string& sender, const std::string& receiver,
                                 const std::string& content);

    void addChatEntry(ChatEntry entry);

    bool sendRequest(const std::string& content, const std::string& receiver);

    bool sendCommand(const std::string& text);

public:
    ChatController(ChatView& view, const std::string& username,
                   std::function<bool(std::shared_ptr<IParseable>)> send_request,
                   std::function<void()> on_open, std::function<void()> on_close,
                   std::function<bool(const std::string&)> on_command,
                   std::function<void(bool)> on_unread_changed);

    void open();
    void close();
    void toggle();
    bool sendMessage(const std::string& text);
    void handleHistory(const OpenChatResponse& response);
    void handleMessage(const ReceiveMessageResponse& response);

    void showSystemMessage(const std::string& message);
};

#endif
