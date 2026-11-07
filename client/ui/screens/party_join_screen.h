#ifndef PARTY_JOIN_SCREEN_H
#define PARTY_JOIN_SCREEN_H

#include <memory>
#include <string>
#include <utility>

#include "../../../common/requests/join_request.h"
#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/form_field.h"
#include "../components/image.h"
#include "../components/linear_layout.h"

#include "screen.h"
#include "screen_id.h"

class PartyJoinScreen: public Screen {
private:
    FormField* party_name_field = nullptr;

    void joinWithData();

public:
    explicit PartyJoinScreen(Context& ctx);
};

#endif
