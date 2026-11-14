#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H
#include <memory>

#include "../../common/types_temp.h"
#include "common/queues_types.h"


class GetMapRequest;
class OpenChatRequest;
class MoveRequest;
class JoinRequest;
class CreateRequest;
class SendMessageRequest;
class GetCatalogRequest;
class NPCInteractRequest;
class BuyItemRequest;
class FertilizeEarthRequest;
class QuitPartyRequest;
class SelectSlotRequest;
class PlantSeedRequest;
class WaterPlantRequest;
class HarvestCropRequest;
class SellItemRequest;
class MilkCowRequest;
class UseRequest;

class RequestVisitor {
public:
    virtual void visit(const CreateRequest& request) = 0;
    virtual void visit(const JoinRequest& request) = 0;
    virtual void visit(const MoveRequest& request) = 0;
    virtual void visit(const SendMessageRequest& request) = 0;
    virtual void visit(const OpenChatRequest& request) = 0;
    virtual void visit(const NPCInteractRequest& request) = 0;
    virtual void visit(const GetCatalogRequest& request) = 0;
    virtual void visit(const SelectSlotRequest& request) = 0;
    virtual void visit(const BuyItemRequest& request) = 0;
    virtual void visit(const FertilizeEarthRequest& request) = 0;
    virtual void visit(const GetMapRequest& request) = 0;
    virtual void visit(const QuitPartyRequest& request) = 0;
    virtual void visit(const PlantSeedRequest& request) = 0;
    virtual void visit(const WaterPlantRequest& request) = 0;
    virtual void visit(const HarvestCropRequest& request) = 0;
    virtual void visit(const SellItemRequest& request) = 0;
    virtual void visit(const MilkCowRequest& request) = 0;
    virtual void visit(const UseRequest& request) = 0;
    virtual ~RequestVisitor() = default;
};

#endif
