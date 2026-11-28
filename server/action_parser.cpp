#include "action_parser.h"

#include "common/responses/crop_change_response.h"
#include "common/responses/empty_crop_response.h"
#include "common/responses/new_tile_response.h"

#include "game_state.h"
#include "party.h"

ActionParser::ActionParser(Party& party, GameState& game_state):
        party(party), game_state(game_state) {}

std::shared_ptr<IParseable> ActionParser::dispatch(const ActionType action,
                                                   const UseRequest& request) {
    const auto& username = request.username;
    const auto& pos = request.pos;
    switch (action) {
        case ActionType::FERTILIZE:
            game_state.fertilize(username, pos);
            return std::make_shared<NewTileResponse>(pos, "fertilized_earth");
        case ActionType::PLANT:
            return std::make_shared<CropChangeResponse>(pos, game_state.plant(username, pos), 0);
        case ActionType::WATER:
            game_state.water(username, pos);
            return std::make_shared<NewTileResponse>(pos, "watered_earth");
        case ActionType::HARVEST:
            game_state.harvest(username, pos);
            return std::make_shared<EmptyCropResponse>(pos, "fertilized_earth");
        case ActionType::MILK_COW:
            game_state.milkCow(username, pos);
            break;
        case ActionType::ATTACK:
            game_state.attack(username, pos);
            break;
        case ActionType::MINE:
            game_state.mine(username, pos);
            break;
        case ActionType::PLACE_DECORATION:
            game_state.placeDecoration(username, pos);
            break;
        case ActionType::REMOVE_DECORATION:
            game_state.removeDecoration(username, pos);
            break;
        case ActionType::OPEN_CHEST:
            party.openChest(username, pos);
            break;
        case ActionType::GO_TO_BED:
            party.goToBed(username);
            break;
        case ActionType::GIFT:
            party.offerGift(username, pos);
            break;
        case ActionType::NONE:
            break;
    }
    return nullptr;
}
