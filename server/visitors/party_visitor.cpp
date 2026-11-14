#include "party_visitor.h"

#include <memory>

#include "../party.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/create_request.h"
#include "common/requests/fertilize_earth_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/harvest_crop_request.h"
#include "common/requests/join_request.h"
#include "common/requests/milk_cow_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/open_chat_request.h"
#include "common/requests/plant_seed_request.h"
#include "common/requests/quit_party_request.h"
#include "common/requests/sell_item_request.h"
#include "common/requests/use_request.h"
#include "common/requests/water_plant_request.h"

PartyVisitor::PartyVisitor(Party& party): party(party) {}

void PartyVisitor::visit(const CreateRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

void PartyVisitor::visit(const JoinRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

void PartyVisitor::visit(const SelectSlotRequest& request) { party.selectSlot(request); }

void PartyVisitor::visit(const MoveRequest& request) { party.move(request); }

void PartyVisitor::visit(const SendMessageRequest& request) { party.sendMessage(request); }

void PartyVisitor::visit(const GetCatalogRequest& request) { party.getNPCCatalog(request); }
void PartyVisitor::visit(const NPCInteractRequest& request) { party.interactWithNPC(request); }
void PartyVisitor::visit(const OpenChatRequest& request) {
    party.getChatHistory(request.getRequester());
}
void PartyVisitor::visit(const GetMapRequest& request) { party.getMap(request); }

void PartyVisitor::visit(const BuyItemRequest& request) { party.buyItem(request); }

void PartyVisitor::visit(const FertilizeEarthRequest& request) { party.fertilizeEarth(request); }

void PartyVisitor::visit(const QuitPartyRequest& request) { party.quitParty(request); }

void PartyVisitor::visit(const PlantSeedRequest& request) { party.plantSeed(request); }

void PartyVisitor::visit(const WaterPlantRequest& request) { party.waterPlant(request); }

void PartyVisitor::visit(const HarvestCropRequest& request) { party.harvestCrop(request); }

void PartyVisitor::visit(const SellItemRequest& request) { party.sellItem(request); }

void PartyVisitor::visit(const MilkCowRequest& request) { party.milkCow(request); }

void PartyVisitor::visit(const UseRequest& request) { std::cout << request.username << std::endl; }
