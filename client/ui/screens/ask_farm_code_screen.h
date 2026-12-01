#ifndef ASK_FARM_CODE_SCREEN_H
#define ASK_FARM_CODE_SCREEN_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../../common/join_status.h"
#include "../../../common/requests/join_request.h"
#include "../../../common/responses/status_response.h"
#include "../../app/context.h"
#include "../components/button.h"
#include "../components/form_field.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../constants.h"
#include "../interfaces/i_response_handler.h"

#include "screen.h"

class AskFarmCodeScreen: public Screen, public IResponseHandler {
private:
    FormField* code_field_p = nullptr;
    Label* info_label_p = nullptr;
    LinearLayout* label_layout_p = nullptr;
    LinearLayout* form_p = nullptr;
    Button* back_button_p = nullptr;

    void returnBack();
    void tryJoin();

public:
    IResponseHandler* asResponseHandler() override;
    void handleResponse(const IResponse& response) override;

    explicit AskFarmCodeScreen(Context& ctx);

    bool handleEvent(const SDL_Event& event) override;
};

#endif
