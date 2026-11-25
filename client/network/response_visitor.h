#ifndef RESPONSE_VISITOR_H
#define RESPONSE_VISITOR_H


class AvailableMapResponse;
class GetMapResponse;
class MoveResponse;
class StatusResponse;
class PlayerStatusResponse;
class GameStateResponse;
class NPCResponse;
class OpenChatResponse;
class ReceiveMessageResponse;
class GetCatalogResponse;
class NPCInteractResponse;
class PartyResponse;
class NewTileResponse;
class CropChangeResponse;
class ActionResponse;
class EmptyCropResponse;
class ChestContentResponse;
class BundleInfoResponse;
class LeaveBundleRoomResponse;

class ResponseVisitor {
public:
    virtual void visit(const MoveResponse&) {}
    virtual void visit(const StatusResponse&) {}
    virtual void visit(const PlayerStatusResponse&) {}
    virtual void visit(const GameStateResponse&) {}
    virtual void visit(const NPCResponse&) {}
    virtual void visit(const OpenChatResponse&) {}
    virtual void visit(const ReceiveMessageResponse&) {}
    virtual void visit(const GetCatalogResponse&) {}
    virtual void visit(const NPCInteractResponse&) {}
    virtual void visit(const GetMapResponse&) {}
    virtual void visit(const PartyResponse&) {}
    virtual void visit(const NewTileResponse&) {}
    virtual void visit(const CropChangeResponse&) {}
    virtual void visit(const ActionResponse&) {}
    virtual void visit(const EmptyCropResponse&) {}
    virtual void visit(const ChestContentResponse&) {}
    virtual void visit(const BundleInfoResponse&) {}
    virtual void visit(const LeaveBundleRoomResponse&) {}
    virtual void visit(const AvailableMapResponse&) {}
    virtual void visit(const BundleInfoResponse&) {}
    virtual ~ResponseVisitor() = default;
};

#endif
