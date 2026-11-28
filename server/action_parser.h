#ifndef ACTION_PARSER_H
#define ACTION_PARSER_H

#include "common/action_type.h"
#include "common/requests/use_request.h"

class Party;

class ActionParser {
private:
    Party& party;

public:
    ActionParser(const ActionParser&) = delete;
    ActionParser& operator=(const ActionParser&) = delete;
    explicit ActionParser(Party& party);

    void dispatch(ActionType action, const UseRequest& request);
};

#endif
