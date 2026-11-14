#include "request_parser.h"

#include <iostream>
#include <memory>
#include <stdexcept>

#include "../opcodes.h"
#include "common/parseable.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/create_request.h"
#include "common/requests/fertilize_earth_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/get_map_request.h"
#include "common/requests/harvest_crop_request.h"
#include "common/requests/join_request.h"
#include "common/requests/milk_cow_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/open_chat_request.h"
#include "common/requests/plant_seed_request.h"
#include "common/requests/quit_party_request.h"
#include "common/requests/select_slot_request.h"
#include "common/requests/sell_item_request.h"
#include "common/requests/send_message_request.h"
#include "common/requests/use_request.h"
#include "common/requests/water_plant_request.h"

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
        case GET_MAP:
            return GetMapRequest::fromProtocol(protocol);
        case NPC_INTERACT:
            return NPCInteractRequest::fromProtocol(protocol);
        case OPEN_CHAT:
            return OpenChatRequest::fromProtocol(protocol);
        case BUY_ITEM:
            return BuyItemRequest::fromProtocol(protocol);
        case FERTILIZE_EARTH:
            return FertilizeEarthRequest::fromProtocol(protocol);
        case QUIT_PARTY:
            return QuitPartyRequest::fromProtocol(protocol);
        case SELECT_SLOT:
            return SelectSlotRequest::fromProtocol(protocol);
        case PLANT_SEED:
            return PlantSeedRequest::fromProtocol(protocol);
        case WATER_PLANT:
            return WaterPlantRequest::fromProtocol(protocol);
        case HARVEST_CROP:
            return HarvestCropRequest::fromProtocol(protocol);
        case SELL_ITEM:
            return SellItemRequest::fromProtocol(protocol);
        case MILK_COW:
            return MilkCowRequest::fromProtocol(protocol);
        case USE:
            return UseRequest::fromProtocol(protocol);
        default:
            throw std::invalid_argument("Cant create a request with opcode: " +
                                        std::to_string(opcode));
    }
}
