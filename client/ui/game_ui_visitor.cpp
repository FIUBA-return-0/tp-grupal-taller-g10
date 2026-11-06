#include "game_ui_visitor.h"

GameUIVisitor::GameUIVisitor(ChatView*& chat): chat(chat) {}

void GameUIVisitor::visit(const OpenChatResponse& r) {
    if (chat)
        chat->setHistory(r.history);
}

void GameUIVisitor::visit(const ReceiveMessageResponse& r) {
    // TODO show
    std::cout << "new message: " << r.sender << ": " << r.content << std::endl;
}
