#include "lobby_visitor.h"

#include <memory>
#include <stdexcept>
#include <utility>

#include "../../common/join_status.h"
#include "../game_monitor.h"
#include "common/queues_types.h"
#include "common/requests/available_map_request.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/complete_all_bundles_request.h"
#include "common/requests/complete_bundle_request.h"
#include "common/requests/create_request.h"
#include "common/requests/customize_character_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/join_request.h"
#include "common/requests/modify_gold_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/open_chat_request.h"
#include "common/requests/sell_item_request.h"
#include "common/responses/available_maps_response.h"
#include "common/responses/status_response.h"

LobbyVisitor::LobbyVisitor(GameMonitor& game_monitor, std::shared_ptr<SenderQueue> sender_queue):
        game_monitor(game_monitor), sender_queue(std::move(sender_queue)) {}

void LobbyVisitor::visit(const AvailableMapRequest& request) {
    auto available_maps = GameMonitor::getAvailableMaps();
    try {

        sender_queue->push(std::make_shared<AvailableMapResponse>(request.username,
                                                                  std::move(available_maps)));
    } catch (const std::exception&) {
        // no se si es necesario pq en todo caso le devuelvo un coso vacio.
    }
}

void LobbyVisitor::visit(const CreateRequest& request) {
    try {
        party_membership = game_monitor.create_party(request.getUsername(), request.getPartyName(),
                                                     sender_queue, request.getAppearance(),
                                                     request.getMapId());
        username = request.getUsername();
    } catch (const std::exception& e) {
        sender_queue->push(std::make_shared<StatusResponse>(CREATE, 1, e.what()));
    }
}

void LobbyVisitor::visit(const JoinRequest& request) {
    try {
        PartyMembership membership;
        const JoinStatus status =
                game_monitor.join(request.username, request.party_code, sender_queue, membership);

        if (status == JoinStatus::ALREADY_JOINED) {
            party_membership = std::move(membership);
            username = request.username;
        } else if (status == JoinStatus::NOT_JOINED) {
            pending_username = request.username;
            pending_code = request.party_code;
        }
    } catch (const std::exception& e) {
        sender_queue->push(std::make_shared<StatusResponse>(Opcode::JOIN, 0, e.what()));
    }
}

void LobbyVisitor::visit(const CustomizeCharacterRequest& request) {
    try {
        if (pending_code.empty()) {
            throw std::invalid_argument("join the party first");
        }
        party_membership = game_monitor.customize_player(pending_username, pending_code,
                                                         sender_queue, request.getAppearance());
        username = pending_username;
        pending_username.clear();
        pending_code.clear();
    } catch (const std::exception& e) {
        sender_queue->push(
                std::make_shared<StatusResponse>(Opcode::CUSTOMIZE_CHARACTER, 1, e.what()));
    }
}

void LobbyVisitor::visit(const MoveRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.getUsername());
}

void LobbyVisitor::visit(const SendMessageRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.sender);
}

void LobbyVisitor::visit(const NPCInteractRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.username);
}

void LobbyVisitor::visit(const SelectSlotRequest&) {
    throw std::runtime_error("cannot fullfill SelectSlot request");
}

void LobbyVisitor::visit(const OpenChatRequest&) {
    throw std::runtime_error("cannot fullfill request  ");
}

PartyMembership LobbyVisitor::getPartyMembership() { return std::move(party_membership); }

void LobbyVisitor::visit(const GetCatalogRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.username);
}

void LobbyVisitor::visit(const BuyItemRequest& request) {
    throw std::runtime_error("cannot fullfill request for " + request.username);
}

void LobbyVisitor::visit(const QuitPartyRequest&) {
    throw std::runtime_error("you are not in a party.");
}

void LobbyVisitor::visit(const SellItemRequest&) {
    throw std::runtime_error("nothing to sell here");
}

void LobbyVisitor::visit(const UseRequest&) { throw std::runtime_error("nothing to use here"); }

void LobbyVisitor::visit(const CompleteBundleRequest&) {}
void LobbyVisitor::visit(const CompleteAllBundlesRequest&) {}
void LobbyVisitor::visit(const ModifyGoldRequest&) {}
void LobbyVisitor::visit(const SetHPRequest&) {}
void LobbyVisitor::visit(const SetEnergyRequest&) {}
void LobbyVisitor::visit(const SleepRequest&) {}
void LobbyVisitor::visit(const LeaveBedRequest&) {}

void LobbyVisitor::visit(const GiftAnswerRequest&) {}
void LobbyVisitor::visit(const DonateRequest&) {}
void LobbyVisitor::visit(const ChestPutRequest&) {}
void LobbyVisitor::visit(const ChestTakeRequest&) {}
void LobbyVisitor::visit(const ChestCloseRequest&) {}
