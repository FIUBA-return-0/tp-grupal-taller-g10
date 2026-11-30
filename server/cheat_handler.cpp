#include "cheat_handler.h"

#include "server/constants.h"
#include "server/messages.h"

#include "game_state.h"

CheatHandler::CheatHandler(GameState& game_state): game_state(game_state) {}

std::shared_ptr<StatusResponse> CheatHandler::modifyGold(const ModifyGoldRequest& request) const {
    auto& player = game_state.getPlayer(request.username);
    const int32_t new_gold = static_cast<int32_t>(player.getGold()) + request.additional_gold;
    if (new_gold < 0 || new_gold > UINT16_MAX) {
        return std::make_shared<StatusResponse>(Opcode::MODIFY_GOLD, STATUS_ERROR,
                                                INVALID_GOLD_AMOUNT);
    }
    player.setGold(static_cast<uint16_t>(new_gold));
    return std::make_shared<StatusResponse>(Opcode::MODIFY_GOLD, STATUS_OK, GOLD_UPDATED);
}

std::shared_ptr<StatusResponse> CheatHandler::setHP(const SetHPRequest& request) const {
    return setValue(request.username, request.new_hp, SET_HP);
}

std::shared_ptr<StatusResponse> CheatHandler::setEnergy(const SetEnergyRequest& request) const {
    return setValue(request.username, request.new_energy, SET_ENERGY);
}

std::shared_ptr<StatusResponse> CheatHandler::setValue(const std::string& username,
                                                       const int16_t new_value,
                                                       const Opcode value_name) const {
    if (new_value < 0) {
        return std::make_shared<StatusResponse>(value_name, STATUS_ERROR, INVALID_VALUE);
    }
    game_state.getPlayer(username).setValue(new_value, value_name);
    return std::make_shared<StatusResponse>(value_name, STATUS_OK, VALUE_UPDATED);
}

void CheatHandler::fillBundle(const CompleteBundleRequest& request) const {
    game_state.fillBundle(request.bundle_type);
}

void CheatHandler::fillBundles() const { game_state.fillBundles(); }
