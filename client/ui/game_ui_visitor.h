#ifndef GAME_UI_VISITOR
#define GAME_UI_VISITOR

#include <functional>

#include "../../common/responses/bundle_info_response.h"
#include "../../common/responses/chest_content_response.h"
#include "../../common/responses/finish_game_response.h"
#include "../../common/responses/get_catalog_response.h"
#include "../../common/responses/leave_bundle_room_response.h"
#include "../../common/responses/npc_interact_response.h"
#include "../../common/responses/open_chat_response.h"
#include "../../common/responses/receive_message_response.h"
#include "../../common/responses/status_response.h"
#include "../network/response_visitor.h"
#include "components/label.h"
#include "controllers/bundle_view_controller.h"
#include "controllers/game_over_controller.h"

class ChatController;
class ShopController;
class ChestController;
class GiftOfferOverlay;

class GameUIVisitor: public ResponseVisitor {
private:
    ChatController* chat_controller = nullptr;
    ShopController* shop_controller = nullptr;
    ChestController* chest_controller = nullptr;
    BundleViewController* bundle_view_controller = nullptr;
    GameOverController* game_over_controller = nullptr;
    bool& waiting_quit_response;
    GiftOfferOverlay& gift_offer;
    std::function<void()> return_to_menu;
    std::function<void()> on_kicked_from_party;

public:
    GameUIVisitor(bool& waiting_quit_response, GiftOfferOverlay& gift_offer,
                  std::function<void()> return_to_menu, std::function<void()> on_kicked_from_party);

    void setChatController(ChatController& controller);
    void setShopController(ShopController& controller);
    void setChestController(ChestController& controller);
    void setBundleViewController(BundleViewController& controller);
    void setGameOverController(GameOverController& controller);

    using ResponseVisitor::visit;
    void visit(const OpenChatResponse& r) override;
    void visit(const ReceiveMessageResponse& r) override;
    void visit(const NPCInteractResponse& r) override;
    void visit(const GetCatalogResponse& r) override;
    void visit(const StatusResponse& r) override;
    void visit(const ChestContentResponse& r) override;
    void visit(const GiftOfferResponse& r) override;
    void visit(const BundleInfoResponse& r) override;
    void visit(const LeaveBundleRoomResponse& r) override;
    void visit(const FinishGameResponse& r) override;
    void visit(const KickResponse&) override;
};

#endif
