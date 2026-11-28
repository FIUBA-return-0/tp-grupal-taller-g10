#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H
#include <memory>

#include "../../common/types_temp.h"
#include "common/queues_types.h"


class AvailableMapRequest;
class SleepRequest;
class LeaveBedRequest;
class GiftAnswerRequest;
class OpenChatRequest;
class MoveRequest;
class JoinRequest;
class CreateRequest;
class SendMessageRequest;
class GetCatalogRequest;
class NPCInteractRequest;
class BuyItemRequest;
class QuitPartyRequest;
class SelectSlotRequest;
class SellItemRequest;
class UseRequest;
class DonateRequest;
class CustomizeCharacterRequest;
class CompleteBundleRequest;
class CompleteAllBundlesRequest;
class ModifyGoldRequest;
class SetHPRequest;
class SetEnergyRequest;
class ChestPutRequest;
class ChestTakeRequest;
class ChestCloseRequest;

class RequestVisitor {
public:
    RequestVisitor() = default;
    RequestVisitor(const RequestVisitor&) = delete;
    RequestVisitor& operator=(const RequestVisitor&) = delete;
    virtual void visit(const CreateRequest& request) = 0;
    virtual void visit(const JoinRequest& request) = 0;
    virtual void visit(const MoveRequest& request) = 0;
    virtual void visit(const SendMessageRequest& request) = 0;
    virtual void visit(const OpenChatRequest& request) = 0;
    virtual void visit(const NPCInteractRequest& request) = 0;
    virtual void visit(const GetCatalogRequest& request) = 0;
    virtual void visit(const SelectSlotRequest& request) = 0;
    virtual void visit(const BuyItemRequest& request) = 0;
    virtual void visit(const QuitPartyRequest& request) = 0;
    virtual void visit(const SellItemRequest& request) = 0;
    virtual void visit(const UseRequest& request) = 0;
    virtual void visit(const DonateRequest& request) = 0;
    virtual void visit(const CustomizeCharacterRequest& request) = 0;
    virtual void visit(const CompleteBundleRequest& request) = 0;
    virtual void visit(const CompleteAllBundlesRequest& request) = 0;
    virtual void visit(const ModifyGoldRequest& request) = 0;
    virtual void visit(const SetHPRequest& request) = 0;
    virtual void visit(const SetEnergyRequest& request) = 0;
    virtual void visit(const ChestPutRequest& request) = 0;
    virtual void visit(const ChestTakeRequest& request) = 0;
    virtual void visit(const ChestCloseRequest& request) = 0;
    virtual void visit(const SleepRequest& request) = 0;
    virtual void visit(const LeaveBedRequest& request) = 0;
    virtual void visit(const AvailableMapRequest& request) = 0;
    virtual void visit(const GiftAnswerRequest& request) = 0;
    virtual ~RequestVisitor() = default;
};

#endif
