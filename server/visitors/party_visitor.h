#ifndef PARTY_VISITOR_H
#define PARTY_VISITOR_H
#include <memory>

#include "../party.h"

#include "request_visitor.h"

class Party;

class PartyVisitor: public RequestVisitor {
private:
    Party& party;

public:
    PartyVisitor(const PartyVisitor&) = delete;
    PartyVisitor& operator=(const PartyVisitor&) = delete;
    explicit PartyVisitor(Party& party);
    void visit(const CreateRequest& request) override;
    void visit(const JoinRequest& request) override;
    void visit(const MoveRequest& request) override;
    void visit(const SendMessageRequest& request) override;
    void visit(const GetCatalogRequest& request) override;
    void visit(const NPCInteractRequest& request) override;
    void visit(const SelectSlotRequest& request) override;
    void visit(const OpenChatRequest& request) override;
    void visit(const BuyItemRequest& request) override;
    void visit(const QuitPartyRequest& request) override;
    void visit(const SellItemRequest& request) override;
    void visit(const UseRequest& request) override;
    void visit(const DonateRequest& request) override;
    void visit(const CustomizeCharacterRequest& request) override;
    void visit(const CompleteBundleRequest& request) override;
    void visit(const CompleteAllBundlesRequest& request) override;
    void visit(const ModifyGoldRequest& request) override;
    void visit(const SetHPRequest& request) override;
    void visit(const SetEnergyRequest& request) override;
    void visit(const ChestPutRequest& request) override;
    void visit(const ChestTakeRequest& request) override;
    void visit(const ChestCloseRequest& request) override;
    void visit(const SleepRequest& request) override;
    void visit(const LeaveBedRequest& request) override;
    void visit(const GiftAnswerRequest& request) override;
    void visit(const AvailableMapRequest& request) override;
};

#endif
