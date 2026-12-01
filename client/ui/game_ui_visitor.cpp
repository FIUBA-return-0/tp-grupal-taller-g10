#include "game_ui_visitor.h"

#include <iostream>
#include <string>
#include <utility>

#include "controllers/chat_controller.h"
#include "controllers/chest_controller.h"
#include "controllers/shop_controller.h"
#include "overlays/gift_offer_overlay.h"

GameUIVisitor::GameUIVisitor(bool& waiting_quit_response, GiftOfferOverlay& gift_offer,
                             std::function<void()> return_to_menu,
                             std::function<void()> on_kicked_from_party):
        waiting_quit_response(waiting_quit_response),
        gift_offer(gift_offer),
        return_to_menu(std::move(return_to_menu)),
        on_kicked_from_party(std::move(on_kicked_from_party)) {}

void GameUIVisitor::setChatController(ChatController& controller) { chat_controller = &controller; }

void GameUIVisitor::setShopController(ShopController& controller) { shop_controller = &controller; }

void GameUIVisitor::setChestController(ChestController& controller) {
    chest_controller = &controller;
}

void GameUIVisitor::setBundleViewController(BundleViewController& controller) {
    this->bundle_view_controller = &controller;
}

void GameUIVisitor::setGameOverController(GameOverController& controller) {
    this->game_over_controller = &controller;
}

void GameUIVisitor::visit(const ChestContentResponse& r) {
    if (!waiting_quit_response)
        chest_controller->handleContent(r);
}

void GameUIVisitor::visit(const GiftOfferResponse& response) {
    if (!waiting_quit_response)
        gift_offer.show(response);
}

void GameUIVisitor::visit(const OpenChatResponse& r) { chat_controller->handleHistory(r); }

void GameUIVisitor::visit(const ReceiveMessageResponse& r) { chat_controller->handleMessage(r); }

void GameUIVisitor::visit(const NPCInteractResponse& response) {
    if (!waiting_quit_response)
        shop_controller->handleInteraction(response);
}

void GameUIVisitor::visit(const GetCatalogResponse& r) { shop_controller->handleCatalog(r); }

void GameUIVisitor::visit(const StatusResponse& response) {
    if (response.getOpcode() == Opcode::QUIT_PARTY) {
        if (!waiting_quit_response)
            return;

        waiting_quit_response = false;

        if (response.getStatus() != 0) {
            // TODO
            //  quit_message.setText(std::string(response.getMessage()));
            return;
        }

        return_to_menu();
        return;
    }

    if (response.getOpcode() == Opcode::BUY_ITEM || response.getOpcode() == Opcode::SELL_ITEM) {
        shop_controller->handleStatus(response);
        return;
    }

    if (response.getOpcode() == Opcode::GIFT) {
        gift_offer.handleStatus(response);
        return;
    }

    // cheats
    if (response.getOpcode() == Opcode::SET_HP || response.getOpcode() == Opcode::SET_ENERGY ||
        response.getOpcode() == Opcode::MODIFY_GOLD) {
        chat_controller->showSystemMessage(response.getMessage());
    }
}

void GameUIVisitor::visit(const BundleInfoResponse& r) {
    if (this->bundle_view_controller)
        this->bundle_view_controller->updateViewAndShowButton(r.bundle);
}

void GameUIVisitor::visit(const LeaveBundleRoomResponse&) {
    if (this->bundle_view_controller)
        this->bundle_view_controller->hideAllAndReset();
}

void GameUIVisitor::visit(const KickResponse&) { this->on_kicked_from_party(); }

void GameUIVisitor::visit(const FinishGameResponse&) {
    if (this->bundle_view_controller && this->bundle_view_controller->isVisible())
        this->bundle_view_controller->hideBundleAndShowButton();

    if (this->game_over_controller)
        this->game_over_controller->openOverlay();
}
