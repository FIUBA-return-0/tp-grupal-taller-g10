#include "party_visitor.h"

#include <memory>

#include "../party.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/create_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/join_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/open_chat_request.h"

PartyVisitor::PartyVisitor(Party& party): party(party) {}

void PartyVisitor::visit(const CreateRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

void PartyVisitor::visit(const JoinRequest& request) {
    throw std::runtime_error("cannto fullfill request for " + request.getPartyName());
}

void PartyVisitor::visit(const MoveRequest& request) { party.move(request); }

void PartyVisitor::visit(const SendMessageRequest& request) { party.sendMessage(request); }

void PartyVisitor::visit(const GetCatalogRequest& request) { party.getNPCCatalog(request); }
void PartyVisitor::visit(const NPCInteractRequest& request) { party.interactWithNPC(request); }
void PartyVisitor::visit(const OpenChatRequest& request) {
    party.getChatHistory(request.getRequester());
}

void PartyVisitor::visit(const BuyItemRequest& request) {
    std::cout << request.username << std::endl;
}
