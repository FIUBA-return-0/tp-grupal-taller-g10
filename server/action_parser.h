#ifndef ACTION_PARSER_H
#define ACTION_PARSER_H

#include <memory>

#include "common/action_type.h"
#include "common/parseable.h"
#include "common/requests/use_request.h"

class Party;
class GameState;

class ActionParser {
private:
    Party& party;
    GameState& game_state;

public:
    ActionParser(const ActionParser&) = delete;
    ActionParser& operator=(const ActionParser&) = delete;
    ActionParser(Party& party, GameState& game_state);

    // ejecuta la accion y devuelve lo que hay que avisarles a todos ademas de la accion (el tile o
    // el cultivo que cambio), o nullptr si no hay nada. Tira invalid_argument si no se pudo hacer
    std::shared_ptr<IParseable> dispatch(ActionType action, const UseRequest& request);
};

#endif
