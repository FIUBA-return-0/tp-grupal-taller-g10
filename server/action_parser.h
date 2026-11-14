#ifndef ACTION_PARSER_H
#define ACTION_PARSER_H

#include "common/requests/use_request.h"

class Party;

class ActionParser {
private:
    Party& party;

public:
    explicit ActionParser(Party& party);

    void dispatch(const UseRequest& request);
};

#endif
