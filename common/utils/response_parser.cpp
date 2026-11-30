#include "response_parser.h"

#include <stdexcept>

#include "common/opcodes.h"
#include "common/responses/action_response.h"
#include "common/responses/available_maps_response.h"
#include "common/responses/bundle_info_response.h"
#include "common/responses/chest_content_response.h"
#include "common/responses/crop_change_response.h"
#include "common/responses/empty_crop_response.h"
#include "common/responses/farm_update_response.h"
#include "common/responses/finish_game_response.h"
#include "common/responses/game_state_response.h"
#include "common/responses/get_catalog_response.h"
#include "common/responses/get_map_response.h"
#include "common/responses/gift_offer_response.h"
#include "common/responses/kick_response.h"
#include "common/responses/leave_bundle_room_response.h"
#include "common/responses/move_response.h"
#include "common/responses/new_tile_response.h"
#include "common/responses/npc_interact_response.h"
#include "common/responses/open_chat_response.h"
#include "common/responses/party_response.h"
#include "common/responses/player_status_response.h"
#include "common/responses/receive_message_response.h"
#include "common/responses/status_response.h"

std::shared_ptr<IParseable> ResponseParser::fromProtocol(const uint8_t opcode, Protocol& protocol) {
    const auto op = static_cast<Opcode>(opcode);
    switch (op) {
        case Opcode::AVAILABLE_MAPS:
            return AvailableMapResponse::fromProtocol(protocol);
        case MOVE:
            return MoveResponse::fromProtocol(protocol);
        case Opcode::CREATE:
        case Opcode::JOIN:
        case Opcode::CUSTOMIZE_CHARACTER:
        case Opcode::BUY_ITEM:
        case Opcode::SELL_ITEM:
        case Opcode::QUIT_PARTY:
        case Opcode::CHEST_PUT:
        case Opcode::CHEST_TAKE:
        case Opcode::SLEEP:
        case Opcode::GO_TO_BED:
        case Opcode::LEAVE_BED:
        case Opcode::MODIFY_GOLD:
        case Opcode::SET_HP:
        case Opcode::SET_ENERGY:
        case Opcode::GIFT:
        case Opcode::DONATE:
            return StatusResponse::fromProtocol(protocol, op);
        case NEW_PLAYER:
            return PartyResponse::fromProtocol(protocol);
        case PLAYER_STATUS:
            return PlayerStatusResponse::fromProtocol(protocol);
        case Opcode::GAME_STATE:
            return GameStateResponse::fromProtocol(protocol);
        case OPEN_CHAT:
            return OpenChatResponse::fromProtocol(protocol);
        case RECEIVE_MESSAGE:
            return ReceiveMessageResponse::fromProtocol(protocol);
        case GET_CATALOG:
            return GetCatalogResponse::fromProtocol(protocol);
        case GET_MAP:
            return GetMapResponse::fromProtocol(protocol);
        case NEW_TILE:
            return NewTileResponse::fromProtocol(protocol);
        case NPC_INTERACT:
            return NPCInteractResponse::fromProtocol(protocol);
        case CROP_CHANGE:
            return CropChangeResponse::fromProtocol(protocol);
        case FARM_UPDATE:
            return FarmUpdateResponse::fromProtocol(protocol);
        case ACTION_RESULT:
            return ActionResponse::fromProtocol(protocol);
        case EMPTY_CROP:
            return EmptyCropResponse::fromProtocol(protocol);
        case OPEN_CHEST:
            return ChestContentResponse::fromProtocol(protocol);
        case Opcode::GIFT_OFFER:
            return GiftOfferResponse::fromProtocol(protocol);
        case Opcode::LEAVE_BUNDLE_ROOM:
            return LeaveBundleRoomResponse::fromProtocol(protocol);
        case KICK:
            return std::make_shared<KickResponse>();
        case FINISH_GAME:
            return FinishGameResponse::fromProtocol(protocol);
        case BUNDLE_INFO:
            return BundleInfoResponse::fromProtocol(protocol);
        default:
            throw std::invalid_argument("Unknown response opcode: " + std::to_string(opcode));
    }
}
