#include "action_parser.h"

#include "party.h"

ActionParser::ActionParser(Party& party): party(party) {}

void ActionParser::dispatch(const ActionType action, const UseRequest& request) {
    switch (action) {
        case ActionType::FERTILIZE:
            party.fertilizeEarth(request.username, request.pos);
            break;
        case ActionType::PLANT:
            party.plantSeed(request.username, request.pos);
            break;
        case ActionType::WATER:
            party.waterPlant(request.username, request.pos);
            break;
        case ActionType::HARVEST:
            party.harvestCrop(request.username, request.pos);
            break;
        case ActionType::MILK_COW:
            party.milkCow(request.username, request.pos);
            break;
        case ActionType::ATTACK:
            party.attackEnemy(request.username, request.pos);
            break;
        case ActionType::MINE:
            party.mineOre(request.username, request.pos);
            break;
        case ActionType::PLACE_DECORATION:
            party.placeDecoration(request.username, request.pos);
            break;
        case ActionType::REMOVE_DECORATION:
            party.removeDecoration(request.username, request.pos);
            break;
        case ActionType::OPEN_CHEST:
            party.openChest(request.username, request.pos);
            break;
        case ActionType::GO_TO_BED:
            party.goToBed(request.username);
            break;
        case ActionType::GIFT:
            party.offerGift(request.username, request.pos);
            break;
        case ActionType::NONE:
            break;
    }
}
