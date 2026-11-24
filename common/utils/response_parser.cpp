#include "response_parser.h"

#include <stdexcept>

#include "common/opcodes.h"
#include "common/responses/action_response.h"
#include "common/responses/bundle_info_response.h"
#include "common/responses/chest_content_response.h"
#include "common/responses/crop_change_response.h"
#include "common/responses/empty_crop_response.h"
#include "common/responses/finish_game_response.h"
#include "common/responses/game_state_response.h"
#include "common/responses/get_catalog_response.h"
#include "common/responses/get_map_response.h"
#include "common/responses/gift_offer_response.h"
#include "common/responses/move_response.h"
#include "common/responses/new_tile_response.h"
#include "common/responses/npc_interact_response.h"
#include "common/responses/npc_response.h"
#include "common/responses/open_chat_response.h"
#include "common/responses/party_response.h"
#include "common/responses/player_status_response.h"
#include "common/responses/receive_message_response.h"
#include "common/responses/status_response.h"

std::shared_ptr<IParseable> ResponseParser::fromProtocol(const uint8_t opcode, Protocol& protocol) {
    const auto op = static_cast<Opcode>(opcode);
    switch (op) {
        case Opcode::MOVE:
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
        case Opcode::DONATE:
        case Opcode::GIFT:
            return StatusResponse::fromProtocol(protocol, op);
        case Opcode::NEW_PLAYER:
            return PartyResponse::fromProtocol(protocol);
        case Opcode::PLAYER_STATUS:
            return PlayerStatusResponse::fromProtocol(protocol);
        case Opcode::NPC:
            return NPCResponse::fromProtocol(protocol);
        case Opcode::GAME_STATE:
            return GameStateResponse::fromProtocol(protocol);
        case Opcode::OPEN_CHAT:
            return OpenChatResponse::fromProtocol(protocol);
        case Opcode::RECEIVE_MESSAGE:
            return ReceiveMessageResponse::fromProtocol(protocol);
        case Opcode::GET_CATALOG:
            return GetCatalogResponse::fromProtocol(protocol);
        case Opcode::GET_MAP:
            return GetMapResponse::fromProtocol(protocol);
        case Opcode::NEW_TILE:
            return NewTileResponse::fromProtocol(protocol);
        case Opcode::NPC_INTERACT:
            return NPCInteractResponse::fromProtocol(protocol);
        case Opcode::CROP_CHANGE:
            return CropChangeResponse::fromProtocol(protocol);
        case Opcode::ACTION_RESULT:
            return ActionResponse::fromProtocol(protocol);
        case Opcode::EMPTY_CROP:
            return EmptyCropResponse::fromProtocol(protocol);
        case Opcode::OPEN_CHEST:
            return ChestContentResponse::fromProtocol(protocol);
        case Opcode::FINISH_GAME:
            return FinishGameResponse::fromProtocol(protocol);
        case Opcode::BUNDLE_INFO:
            return BundleInfoResponse::fromProtocol(protocol);
        case Opcode::GIFT_OFFER:
            return GiftOfferResponse::fromProtocol(protocol);
        default:
            throw std::invalid_argument("Unknown response opcode: " + std::to_string(opcode));
    }
}
