#ifndef LOBBY_VISITOR_H
#define LOBBY_VISITOR_H

#include <memory>

#include "common/queues_types.h"
#include "common/requests/join_request.h"
// #include "game_monitor.h"
#include "request_visitor.h"


class GameMonitor;
class LobbyVisitor: public RequestVisitor {
private:
    GameMonitor& game_monitor;
    std::shared_ptr<SenderQueue> sender_queue;
    std::shared_ptr<RecvQueue> party_queue;

public:
    LobbyVisitor(GameMonitor& game_monitor, std::shared_ptr<SenderQueue> sender_queue);
    std::shared_ptr<RecvQueue> getParty();
    void visit(const CreateRequest& request) override;
    void visit(const JoinRequest& request) override;
    void visit(const MoveRequest& request) override;
    void visit(const SendMessageRequest& request) override;
    void visit(const OpenChatRequest& request) override;
    void visit(const GetCatalogRequest& request) override;
    void visit(const SelectSlotRequest& request) override;
    void visit(const NPCInteractRequest& request) override;
    void visit(const GetMapRequest& request) override;
    void visit(const BuyItemRequest& request) override;
    void visit(const FertilizeEarthRequest& request) override;
    void visit(const QuitPartyRequest& request) override;
    void visit(const PlantSeedRequest& request) override;
    void visit(const WaterPlantRequest& request) override;
    void visit(const HarvestCropRequest& request) override;
    void visit(const SellItemRequest& request) override;
    void visit(const MilkCowRequest& request) override;
    void visit(const UseRequest& request) override;
};

#endif
