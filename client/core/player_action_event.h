#ifndef PLAYER_ACTION_EVENT_H
#define PLAYER_ACTION_EVENT_H

#include <string>

#include "common/action_type.h"

#include "positions.h"

struct PlayerActionEvent {
    std::string username;
    ActionType action;
    WorldPosition target;
    // el jugador <username> hizo <action> sobre el tile <target>
};

#endif
