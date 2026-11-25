#include "game_ui_visitor.h"

#include <iostream>
#include <string>
#include <utility>

#include "controllers/chat_controller.h"
#include "controllers/chest_controller.h"
#include "controllers/shop_controller.h"

GameUIVisitor::GameUIVisitor(bool& waiting_quit_response, std::function<void()> return_to_menu):
        waiting_quit_response(waiting_quit_response), return_to_menu(std::move(return_to_menu)) {}

void GameUIVisitor::setChatController(ChatController& controller) { chat_controller = &controller; }

void GameUIVisitor::setShopController(ShopController& controller) { shop_controller = &controller; }

void GameUIVisitor::setChestController(ChestController& controller) {
    chest_controller = &controller;
}

void GameUIVisitor::visit(const ChestContentResponse& r) {
    if (!waiting_quit_response)
        chest_controller->handleContent(r);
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

    // cheats
    if (response.getOpcode() == Opcode::SET_HP || response.getOpcode() == Opcode::SET_ENERGY ||
        response.getOpcode() == Opcode::MODIFY_GOLD) {
        chat_controller->showSystemMessage(response.getMessage());
    }
}

// TODO(debug): por ahora solo imprime lo que llega para verificar el protocolo
void GameUIVisitor::visit(const BundleInfoResponse& r) {
    std::cout << "[BundleInfo] map=" << r.map_name << " type=" << static_cast<int>(r.bundle.type)
              << " completed=" << r.bundle.completed << '\n';
    for (const auto& item: r.bundle.items) {
        std::cout << "  item=" << static_cast<int>(item.item) << " " << item.current << "/"
                  << item.required << '\n';
    }
    for (const auto& goal: r.bundle.goals) {
        std::cout << "  goal=" << static_cast<int>(goal.goal) << " done=" << goal.done << '\n';
    }
    std::cout << std::flush;
}
