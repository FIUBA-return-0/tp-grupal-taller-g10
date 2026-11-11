#ifndef GAME_UI_VISITOR
#define GAME_UI_VISITOR

#include <functional>
#include <optional>

#include "../../common/responses/get_catalog_response.h"
#include "../../common/responses/npc_interact_response.h"
#include "../../common/responses/open_chat_response.h"
#include "../../common/responses/receive_message_response.h"
#include "../../common/responses/status_response.h"
#include "../network/response_visitor.h"
#include "components/label.h"
#include "hud/chat_view.h"
#include "hud/shop_view.h"

class GameUIVisitor: public ResponseVisitor {
    ChatView*& chat;
    ShopView*& shop;
    std::optional<NPCType>& requested_npc;
    bool& waiting_quit_response;
    Label& quit_message;
    std::function<void(NPCType)> open_shop;
    std::function<void()> return_to_menu;

public:
    GameUIVisitor(ChatView*& chat, ShopView*& shop, std::optional<NPCType>& requested_npc,
                  bool& waiting_quit_response, Label& quit_message,
                  std::function<void(NPCType)> open_shop, std::function<void()> return_to_menu);

    using ResponseVisitor::visit;
    void visit(const OpenChatResponse& r) override;
    void visit(const ReceiveMessageResponse& r) override;
    void visit(const NPCInteractResponse& r) override;
    void visit(const GetCatalogResponse& r) override;
    void visit(const StatusResponse& r) override;
};

#endif
