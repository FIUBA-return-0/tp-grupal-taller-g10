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


PartyVisitor::PartyVisitor(Party& party): party(party) {}

void PartyVisitor::visit(const CreateRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

void PartyVisitor::visit(const JoinRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.username);
}

void PartyVisitor::visit(const AvailableMapRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.username);
}

void PartyVisitor::visit(const SelectSlotRequest& request) { party.selectSlot(request); }

void PartyVisitor::visit(const MoveRequest& request) { party.move(request); }

void PartyVisitor::visit(const SendMessageRequest& request) { party.sendMessage(request); }

void PartyVisitor::visit(const GetCatalogRequest& request) { party.getNPCCatalog(request); }
void PartyVisitor::visit(const NPCInteractRequest& request) { party.interactWithNPC(request); }
void PartyVisitor::visit(const OpenChatRequest& request) {
    party.getChatHistory(request.getRequester());
}

void PartyVisitor::visit(const BuyItemRequest& request) { party.buyItem(request); }

void PartyVisitor::visit(const QuitPartyRequest& request) { party.quitParty(request); }

void PartyVisitor::visit(const SellItemRequest& request) { party.sellItem(request); }

void PartyVisitor::visit(const UseRequest& request) { party.useItem(request); }

void PartyVisitor::visit(const DonateRequest& request) { party.donate(request); }

void PartyVisitor::visit(const CustomizeCharacterRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getUsername());
}

void PartyVisitor::visit(const CompleteBundleRequest& request) { party.fillBundle(request); }
void PartyVisitor::visit(const CompleteAllBundlesRequest& request) { party.fillBundles(request); }

void PartyVisitor::visit(const ModifyGoldRequest& request) { party.modifyGold(request); }

void PartyVisitor::visit(const SetHPRequest& request) { party.setHP(request); }
void PartyVisitor::visit(const SetEnergyRequest& request) { party.setEnergy(request); }

void PartyVisitor::visit(const ChestPutRequest& request) { party.putInChest(request); }

void PartyVisitor::visit(const ChestTakeRequest& request) { party.takeFromChest(request); }

void PartyVisitor::visit(const ChestCloseRequest& request) { party.closeChest(request); }
void PartyVisitor::visit(const SleepRequest& request) { party.sleepPlayer(request); }
void PartyVisitor::visit(const LeaveBedRequest& request) { party.leaveBed(request); }

void PartyVisitor::visit(const GiftAnswerRequest& request) { party.answerGift(request); }
