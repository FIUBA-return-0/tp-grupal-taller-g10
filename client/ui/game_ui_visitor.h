#ifndef GAME_UI_VISITOR
#define GAME_UI_VISITOR

#include "../../common/responses/open_chat_response.h"
#include "../../common/responses/receive_message_response.h"
#include "../network/response_visitor.h"
#include "hud/chat_view.h"

class GameUIVisitor: public ResponseVisitor {
    ChatView*& chat;

public:
    explicit GameUIVisitor(ChatView*& chat);

    using ResponseVisitor::visit;
    void visit(const OpenChatResponse& r) override;
    void visit(const ReceiveMessageResponse& r) override;
};

#endif
