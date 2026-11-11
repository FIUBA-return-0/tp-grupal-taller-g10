#include "game_ui_visitor.h"

#include <string>
#include <utility>

GameUIVisitor::GameUIVisitor(ChatView*& chat, ShopView*& shop,
                             std::optional<NPCType>& requested_npc, bool& waiting_quit_response,
                             Label& quit_message, std::function<void(NPCType)> open_shop,
                             std::function<void()> return_to_menu):
        chat(chat),
        shop(shop),
        requested_npc(requested_npc),
        waiting_quit_response(waiting_quit_response),
        quit_message(quit_message),
        open_shop(std::move(open_shop)),
        return_to_menu(std::move(return_to_menu)) {}

void GameUIVisitor::visit(const OpenChatResponse& r) {
    if (chat)
        chat->setHistory(r.history);
}

void GameUIVisitor::visit(const ReceiveMessageResponse& r) {
    if (chat)
        chat->addNewMessage(r.sender, r.content);
}

void GameUIVisitor::visit(const NPCInteractResponse& response) {
    if (waiting_quit_response || !requested_npc || *requested_npc != response.npc)
        return;

    if (shop && response.commands.contains("consultar-catalogo"))
        open_shop(response.npc);
}

void GameUIVisitor::visit(const GetCatalogResponse& r) {
    if (shop && shop->isVisible() && shop->getNPC() == r.npc)
        shop->setCatalog(r.catalog);
}

void GameUIVisitor::visit(const StatusResponse& response) {
    if (response.getOpcode() == Opcode::QUIT_PARTY) {
        if (!waiting_quit_response)
            return;

        waiting_quit_response = false;

        if (response.getStatus() != 0) {
            quit_message.setText(std::string(response.getMessage()));
            return;
        }

        return_to_menu();
        return;
    }

    if (response.getOpcode() == Opcode::BUY_ITEM && shop && shop->isVisible())
        shop->showMessage(response.getMessage());
}
