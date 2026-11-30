#ifndef ACTION_RESOLVER_H
#define ACTION_RESOLVER_H

#include <string>

#include "common/action_type.h"
#include "common/types_temp.h"

class GameState;

class ActionResolver {
public:
    ActionResolver(const ActionResolver&) = delete;
    ActionResolver& operator=(const ActionResolver&) = delete;
    explicit ActionResolver(GameState& game_state): game_state(game_state) {}

    ActionType resolve(const std::string& username, const position_t& pos, ClickButton button);

private:
    GameState& game_state;

    ActionType resolveLeftClick(const std::string& map_name, const position_t& pos,
                                ItemType held_type) const;
    ActionType resolveRightClick(const std::string& map_name, const position_t& pos,
                                 const item_t* held) const;
};

#endif
