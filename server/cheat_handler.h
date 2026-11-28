#ifndef CHEAT_HANDLER_H
#define CHEAT_HANDLER_H

#include <cstdint>
#include <memory>
#include <string>

#include "common/opcodes.h"
#include "common/requests/complete_bundle_request.h"
#include "common/requests/modify_gold_request.h"
#include "common/requests/set_energy_request.h"
#include "common/requests/set_hp_request.h"
#include "common/responses/status_response.h"

class GameState;

class CheatHandler {
public:
    CheatHandler(const CheatHandler&) = delete;
    CheatHandler& operator=(const CheatHandler&) = delete;
    explicit CheatHandler(GameState& game_state);

    std::shared_ptr<StatusResponse> modifyGold(const ModifyGoldRequest& request);
    std::shared_ptr<StatusResponse> setHP(const SetHPRequest& request);
    std::shared_ptr<StatusResponse> setEnergy(const SetEnergyRequest& request);
    void fillBundle(const CompleteBundleRequest& request);
    void fillBundles();

private:
    GameState& game_state;

    std::shared_ptr<StatusResponse> setValue(const std::string& username, int16_t new_value,
                                             Opcode value_name);
};

#endif
