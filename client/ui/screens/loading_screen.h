#ifndef LOADING_SCREEN_H
#define LOADING_SCREEN_H

#include <memory>
#include <utility>

#include "../../network/connection_fails_catalog.h"
#include "../../network/connection_status.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../constants.h"
#include "../interfaces/i_updatable.h"

#include "screen.h"

class LoadingScreen: public Screen, public IUpdatable {
private:
    bool is_connected;
    bool min_time_passed;

    float min_time_rest;

    ScreenId screenForFailure(ConnectionFailsCatalog fail);

public:
    explicit LoadingScreen(Context& ctx);

    IUpdatable* asUpdatable() override;
    void update(float delta_time) override;
};

#endif
