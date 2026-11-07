#include "game_ui_visitor.h"

GameUIVisitor::GameUIVisitor(ChatView*& chat): chat(chat) {}

void GameUIVisitor::visit(const OpenChatResponse& r) {
    if (chat)
        chat->setHistory(r.history);
}

void GameUIVisitor::visit(const ReceiveMessageResponse& r) {
    if (chat)
        chat->addNewMessage(r.sender, r.content);
}
