#include "request_parser.h"

#include <iostream>
#include <memory>
#include <stdexcept>

#include "../opcodes.h"
#include "common/parseable.h"
#include "common/requests/available_map_request.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/chest_close_request.h"
#include "common/requests/chest_put_request.h"
#include "common/requests/chest_take_request.h"
#include "common/requests/complete_all_bundles_request.h"
#include "common/requests/complete_bundle_request.h"
#include "common/requests/create_request.h"
#include "common/requests/customize_character_request.h"
#include "common/requests/donate_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/gift_answer_request.h"
#include "common/requests/join_request.h"
#include "common/requests/leave_bed_request.h"
#include "common/requests/modify_gold_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/open_chat_request.h"
#include "common/requests/quit_party_request.h"
#include "common/requests/select_slot_request.h"
#include "common/requests/sell_item_request.h"
#include "common/requests/send_message_request.h"
#include "common/requests/set_energy_request.h"
#include "common/requests/set_hp_request.h"
#include "common/requests/sleep_request.h"
#include "common/requests/use_request.h"


std::shared_ptr<IParseable> RequestParser::fromProtocol(const uint8_t opcode, Protocol& protocol) {
    switch (opcode) {
        case MOVE:
            return MoveRequest::fromProtocol(protocol);
        case CREATE:
            return CreateRequest::fromProtocol(protocol);
        case JOIN:
            return JoinRequest::fromProtocol(protocol);
        case SEND_MESSAGE:
            return SendMessageRequest::fromProtocol(protocol);
        case GET_CATALOG:
            return GetCatalogRequest::fromProtocol(protocol);
        case NPC_INTERACT:
            return NPCInteractRequest::fromProtocol(protocol);
        case OPEN_CHAT:
            return OpenChatRequest::fromProtocol(protocol);
        case BUY_ITEM:
            return BuyItemRequest::fromProtocol(protocol);
        case QUIT_PARTY:
            return QuitPartyRequest::fromProtocol(protocol);
        case SELECT_SLOT:
            return SelectSlotRequest::fromProtocol(protocol);
        case SELL_ITEM:
            return SellItemRequest::fromProtocol(protocol);
        case USE:
            return UseRequest::fromProtocol(protocol);
        case DONATE:
            return DonateRequest::fromProtocol(protocol);
        case CUSTOMIZE_CHARACTER:
            return CustomizeCharacterRequest::fromProtocol(protocol);
        case COMPLETE_BUNDLE:
            return CompleteBundleRequest::fromProtocol(protocol);
        case COMPLETE_ALL_BUNDLES:
            return CompleteAllBundlesRequest::fromProtocol(protocol);
        case MODIFY_GOLD:
            return ModifyGoldRequest::fromProtocol(protocol);
        case SET_HP:
            return SetHPRequest::fromProtocol(protocol);
        case SET_ENERGY:
            return SetEnergyRequest::fromProtocol(protocol);
        case CHEST_PUT:
            return ChestPutRequest::fromProtocol(protocol);
        case CHEST_TAKE:
            return ChestTakeRequest::fromProtocol(protocol);
        case CHEST_CLOSE:
            return ChestCloseRequest::fromProtocol(protocol);
        case LEAVE_BED:
            return LeaveBedRequest::fromProtocol(protocol);
        case SLEEP:
            return SleepRequest::fromProtocol(protocol);
        case GIFT_ANSWER:
            return GiftAnswerRequest::fromProtocol(protocol);
        case AVAILABLE_MAPS:
            return AvailableMapRequest::fromProtocol(protocol);
        default:
            throw std::invalid_argument("Cant create a request with opcode: " +
                                        std::to_string(opcode));
    }
}
