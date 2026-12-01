#ifndef LOBBY_VISITOR_H
#define LOBBY_VISITOR_H

#include <memory>
#include <string>

#include "common/queues_types.h"
#include "common/requests/join_request.h"
// #include "game_monitor.h"
#include "server/game_monitor.h"

#include "request_visitor.h"


class GameMonitor;
class LobbyVisitor: public RequestVisitor {
private:
    GameMonitor& game_monitor;
    std::shared_ptr<SenderQueue> sender_queue;
    PartyMembership party_membership;
    std::string pending_username;  // quien consultó un join y todavía no se unió
    std::string pending_code;
    std::string username;

public:
    LobbyVisitor(const LobbyVisitor&) = delete;
    LobbyVisitor& operator=(const LobbyVisitor&) = delete;
    LobbyVisitor(GameMonitor& game_monitor, std::shared_ptr<SenderQueue> sender_queue);
    void visit(const AvailableMapRequest& request) override;
    PartyMembership getPartyMembership();
    [[nodiscard]] const std::string& getUsername() const { return username; }
    void visit(const CreateRequest& request) override;
    void visit(const JoinRequest& request) override;
    void visit(const MoveRequest& request) override;
    void visit(const SendMessageRequest& request) override;
    void visit(const OpenChatRequest& request) override;
    void visit(const GetCatalogRequest& request) override;
    void visit(const SelectSlotRequest& request) override;
    void visit(const NPCInteractRequest& request) override;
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
};

#endif
