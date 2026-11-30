#include "party_visitor.h"

#include <memory>

#include "../party.h"
#include "common/requests/available_map_request.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/chest_close_request.h"
#include "common/requests/chest_put_request.h"
#include "common/requests/chest_take_request.h"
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
#include "common/requests/quit_party_request.h"
#include "common/requests/sell_item_request.h"
#include "common/requests/set_energy_request.h"
#include "common/requests/set_hp_request.h"
#include "common/requests/use_request.h"
#include "server/messages.h"


PartyVisitor::PartyVisitor(Party& party): party(party) {}

void PartyVisitor::visit(const CreateRequest& request) {
    throw std::runtime_error(CANNOT_FULFILL_REQUEST_FOR + request.getPartyName());
}

void PartyVisitor::visit(const JoinRequest& request) {
    throw std::runtime_error(CANNOT_FULFILL_REQUEST_FOR + request.username);
}

void PartyVisitor::visit(const AvailableMapRequest& request) {
    throw std::runtime_error(CANNOT_FULFILL_REQUEST_FOR + request.username);
}

void PartyVisitor::visit(const SelectSlotRequest& request) {
    if (party.canAct(request.getUsername())) {
        party.selectSlot(request);
    }
}

void PartyVisitor::visit(const MoveRequest& request) { party.move(request); }

void PartyVisitor::visit(const SendMessageRequest& request) { party.sendMessage(request); }

void PartyVisitor::visit(const GetCatalogRequest& request) {
    if (party.canAct(request.username)) {
        party.getNPCCatalog(request);
    }
}
void PartyVisitor::visit(const NPCInteractRequest& request) {
    if (party.canAct(request.username)) {
        party.interactWithNPC(request);
    }
}
void PartyVisitor::visit(const OpenChatRequest& request) {
    party.getChatHistory(request.getRequester());
}

void PartyVisitor::visit(const BuyItemRequest& request) {
    if (party.canAct(request.username)) {
        party.buyItem(request);
    }
}

void PartyVisitor::visit(const QuitPartyRequest& request) { party.quitParty(request); }

void PartyVisitor::visit(const SellItemRequest& request) {
    if (party.canAct(request.username)) {
        party.sellItem(request);
    }
}

void PartyVisitor::visit(const UseRequest& request) {
    if (party.canAct(request.username)) {
        party.useItem(request);
    }
}

void PartyVisitor::visit(const DonateRequest& request) {
    if (party.canAct(request.username)) {
        party.donate(request);
    }
}

void PartyVisitor::visit(const CustomizeCharacterRequest& request) {
    throw std::runtime_error(CANNOT_FULFILL_REQUEST_FOR + request.getUsername());
}

void PartyVisitor::visit(const CompleteBundleRequest& request) {
    if (party.canAct(request.username)) {
        party.fillBundle(request);
    }
}
void PartyVisitor::visit(const CompleteAllBundlesRequest& request) {
    if (party.canAct(request.username)) {
        party.fillBundles();
    }
}

void PartyVisitor::visit(const ModifyGoldRequest& request) {
    if (party.canAct(request.username)) {
        party.modifyGold(request);
    }
}

void PartyVisitor::visit(const SetHPRequest& request) {
    if (party.canAct(request.username)) {
        party.setHP(request);
    }
}
void PartyVisitor::visit(const SetEnergyRequest& request) {
    if (party.canAct(request.username)) {
        party.setEnergy(request);
    }
}

void PartyVisitor::visit(const ChestPutRequest& request) {
    if (party.canAct(request.username)) {
        party.putInChest(request);
    }
}

void PartyVisitor::visit(const ChestTakeRequest& request) {
    if (party.canAct(request.username)) {
        party.takeFromChest(request);
    }
}

void PartyVisitor::visit(const ChestCloseRequest& request) {
    if (party.canAct(request.username)) {
        party.closeChest(request);
    }
}
void PartyVisitor::visit(const SleepRequest& request) { party.sleepPlayer(request); }
void PartyVisitor::visit(const LeaveBedRequest& request) { party.leaveBed(request); }

void PartyVisitor::visit(const GiftAnswerRequest& request) { party.answerGift(request); }
