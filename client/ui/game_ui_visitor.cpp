#include "game_ui_visitor.h"

#include <utility>

GameUIVisitor::GameUIVisitor(ChatView*& chat, ShopView*& shop,
                             std::function<void(NPCType)> open_shop):
        chat(chat), shop(shop), open_shop(std::move(open_shop)) {}

void GameUIVisitor::visit(const OpenChatResponse& r) {
    if (chat)
        chat->setHistory(r.history);
}

void GameUIVisitor::visit(const ReceiveMessageResponse& r) {
    if (chat)
        chat->addNewMessage(r.sender, r.content);
}

void GameUIVisitor::visit(const NPCInteractResponse& r) {
    if (shop && r.commands.contains("consultar-catalogo"))
        open_shop(r.npc);
}

void GameUIVisitor::visit(const GetCatalogResponse& r) {
    if (shop && shop->isVisible() && shop->getNPC() == r.npc)
        shop->setCatalog(r.catalog);
}

void GameUIVisitor::visit(const StatusResponse& r) {
    if (shop && shop->isVisible() && r.getOpcode() == Opcode::BUY_ITEM)
        shop->showMessage(r.getMessage());
}
