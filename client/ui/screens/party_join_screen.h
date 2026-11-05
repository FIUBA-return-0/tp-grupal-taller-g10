#ifndef PARTY_JOIN_SCREEN_H
#define PARTY_JOIN_SCREEN_H

#include <memory>
#include <string>
#include <utility>

#include "../../../common/requests/join_request.h"
#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/centered_gapped_column_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"

#include "screen.h"
#include "screen_id.h"

class PartyJoinScreen: public Screen {
private:
    InputBox* party_name_ib_p;

    std::unique_ptr<Panel> createFormField(std::string text, InputBox** ib_reference);

    void joinWithData();

public:
    explicit PartyJoinScreen(Context& ctx);
};

#endif
