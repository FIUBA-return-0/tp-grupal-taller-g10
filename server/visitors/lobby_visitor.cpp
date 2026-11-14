#include "lobby_visitor.h"

#include <memory>
#include <stdexcept>
#include <utility>

#include "../game_monitor.h"
#include "common/queues_types.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/create_request.h"
#include "common/requests/fertilize_earth_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/get_map_request.h"
#include "common/requests/join_request.h"
#include "common/requests/milk_cow_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/open_chat_request.h"
#include "common/requests/sell_item_request.h"
#include "common/requests/water_plant_request.h"
#include "common/responses/status_response.h"

LobbyVisitor::LobbyVisitor(GameMonitor& game_monitor, std::shared_ptr<SenderQueue> sender_queue):
        game_monitor(game_monitor), sender_queue(std::move(sender_queue)) {}

void LobbyVisitor::visit(const CreateRequest& request) {
    try {
        party_queue = game_monitor.create_party(request.getUsername(), request.getPartyName(),
                                                sender_queue, request.getAppearance());
    } catch (const std::exception& e) {
        sender_queue->push(std::make_shared<StatusResponse>(Opcode::CREATE, 1, e.what()));
    }
}

void LobbyVisitor::visit(const JoinRequest& request) {
    // todo cambiar a game.monitor_joinParty()
    try {
        party_queue = game_monitor.join_player(request.getUsername(), request.getPartyName(),
                                               sender_queue, request.getAppearance());
    } catch (const std::exception& e) {
        sender_queue->push(std::make_shared<StatusResponse>(Opcode::JOIN, 1, e.what()));
    }
}

void LobbyVisitor::visit(const MoveRequest& request) {
    // puse el username solo porque sino no uso el request
    throw std::runtime_error("cannot fullfill request for " + request.getUsername());
}

void LobbyVisitor::visit(const SendMessageRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.sender);
}

void LobbyVisitor::visit(const NPCInteractRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.username);
}
void LobbyVisitor::visit(const GetMapRequest& request) {
    throw std::runtime_error("cannot fullfill request for: " + request.username);
}

void LobbyVisitor::visit(const SelectSlotRequest&) {
    throw std::runtime_error("cannot fullfill SelectSlot request");
}

void LobbyVisitor::visit(const OpenChatRequest&) {
    throw std::runtime_error("cannot fullfill request  ");
}

std::shared_ptr<RecvQueue> LobbyVisitor::getParty() { return std::move(party_queue); }

void LobbyVisitor::visit(const GetCatalogRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.username);
}

void LobbyVisitor::visit(const BuyItemRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.username);
}

void LobbyVisitor::visit(const FertilizeEarthRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + std::to_string(request.x));
}

void LobbyVisitor::visit(const QuitPartyRequest&) {
    throw std::runtime_error("you are not in a party.");
}

void LobbyVisitor::visit(const PlantSeedRequest&) {
    throw std::runtime_error("can't plant a seed");
}

void LobbyVisitor::visit(const WaterPlantRequest&) {
    throw std::runtime_error("can't water the plant");
}

void LobbyVisitor::visit(const HarvestCropRequest&) {
    throw std::runtime_error("can't harvest nothing here");
}

void LobbyVisitor::visit(const SellItemRequest&) {
    throw std::runtime_error("nothing to sell here");
}

void LobbyVisitor::visit(const MilkCowRequest&) {
    throw std::runtime_error("nothing to sell here");
}

void LobbyVisitor::visit(const UseRequest&) { throw std::runtime_error("nothing to use here"); }
