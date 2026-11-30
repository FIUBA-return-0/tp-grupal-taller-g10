#include "action_resolver.h"

#include <algorithm>
#include <cstdlib>

#include "common/furniture.h"

#include "constants.h"
#include "game_state.h"
#include "gift_manager.h"

ActionType ActionResolver::resolve(const std::string& username, const position_t& pos,
                                   ClickButton button) {
    Player& player = game_state.getPlayer(username);

    const int distance =
            std::max(std::abs(pos.x - player.position.x), std::abs(pos.y - player.position.y));
    if (distance > PLAYER_REACH) {
        return ActionType::NONE;
    }

    const auto& map_name = player.getMap()->getName();
    const item_t* held = player.getSelected();

    // click derecho sobre otro jugador con algo regalable en la mano: se le ofrece de regalo
    if (button == ClickButton::RIGHT && held && GiftManager::isGiftable(*held) &&
        game_state.otherPlayerAt(username, pos)) {
        return ActionType::GIFT;
    }

    if (button == ClickButton::LEFT) {
        return resolveLeftClick(map_name, pos, held ? held->type : ItemType::NONE);
    }
    return resolveRightClick(map_name, pos, held);
}

ActionType ActionResolver::resolveLeftClick(const std::string& map_name, const position_t& pos,
                                            ItemType held_type) const {
    const Farm& farm = game_state.farm;
    const bool in_farm = map_name == FARM_MAP_NAME;
    const bool in_dungeon = map_name.starts_with(DUNGEON_MAP_PREFIX);
    if (game_state.hasDecorationAt(map_name, pos)) {
        return ActionType::REMOVE_DECORATION;
    }
    if (held_type == ItemType::SWORD && in_dungeon &&
        Dungeon::hasEnemyAt(game_state.dungeon.getLevelFromName(map_name), pos)) {
        return ActionType::ATTACK;
    }
    if (held_type == ItemType::PICKAXE && in_dungeon &&
        Dungeon::hasMineralAt(game_state.dungeon.getLevelFromName(map_name), pos)) {
        return ActionType::MINE;
    }
    if (!in_farm) {
        return ActionType::NONE;
    }
    if (held_type == ItemType::SHOVEL && farm.can_fertilize(pos) && !farm.hasAnimal(pos)) {
        return ActionType::FERTILIZE;
    }
    if (held_type == ItemType::WATERING_CAN && farm.hasCrop(pos)) {
        return ActionType::WATER;
    }
    return ActionType::NONE;
}

ActionType ActionResolver::resolveRightClick(const std::string& map_name, const position_t& pos,
                                             const item_t* held) const {
    const Farm& farm = game_state.farm;
    const bool in_farm = map_name == FARM_MAP_NAME;
    if (game_state.canDecorate(map_name)) {
        if (game_state.hasTypeAt(map_name, pos, ItemType::CHEST)) {
            return ActionType::OPEN_CHEST;
        }
        if (game_state.hasTypeAt(map_name, pos, ItemType::BED)) {
            return ActionType::GO_TO_BED;
        }
        const bool holds_decoration = held && held->category == ItemCategory::Decoration &&
                                      Furniture::isFurniture(held->type);
        // en la granja, si hay cultivo o animal, el click derecho es para eso
        const bool farm_cell_free = !in_farm || (!farm.hasCrop(pos) && !farm.hasAnimal(pos));
        if (holds_decoration && farm_cell_free) {
            return ActionType::PLACE_DECORATION;
        }
    }

    if (!in_farm) {
        return ActionType::NONE;
    }
    if (held && held->category == ItemCategory::Seed && farm.can_plant(pos) && !farm.hasCrop(pos) &&
        !farm.hasAnimal(pos)) {
        return ActionType::PLANT;
    }
    if (farm.hasCrop(pos) && !(held && held->category == ItemCategory::Seed)) {
        return ActionType::HARVEST;
    }
    if (farm.hasMilkableCow(pos)) {
        return ActionType::MILK_COW;
    }
    return ActionType::NONE;
}
