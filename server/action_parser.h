#ifndef ACTION_PARSER_H
#define ACTION_PARSER_H

#include "common/action_type.h"
#include "common/requests/use_request.h"

class Party;

class ActionParser {
private:
    Party& party;

public:
    explicit ActionParser(Party& party);

    void dispatch(ActionType action, const UseRequest& request);
};

#endif
