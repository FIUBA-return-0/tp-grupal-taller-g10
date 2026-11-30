#ifndef DAY_MANAGER_H
#define DAY_MANAGER_H

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "common/responses/status_response.h"
#include "utils/state_utils.h"

#include "persistence_structs.h"
#include "time_of_day.h"

class GameState;
class Player;

class DayManager {
public:
    DayManager(const DayManager&) = delete;
    DayManager& operator=(const DayManager&) = delete;
    DayManager(GameState& game_state, uint8_t game_speed);

    DayChanges update();

    [[nodiscard]] std::shared_ptr<StatusResponse> goToBed(const std::string& username) const;
    [[nodiscard]] std::shared_ptr<StatusResponse> leaveBed(const std::string& username) const;
    [[nodiscard]] std::shared_ptr<StatusResponse> sleep(const std::string& username) const;

    void grantMarketBonus();
    [[nodiscard]] uint8_t buyPercent() const;
    [[nodiscard]] uint8_t sellPercent() const;

    [[nodiscard]] daytime_t currentTime() const;
    [[nodiscard]] DayPhase dayPhase() const;

    void save(PartyData& data) const;
    void restore(const PartyData& data);

private:
    GameState& game_state;
    TimeOfDay time;
    uint16_t current_day = 1;
    bool market_bonus_pending = false;
    bool market_bonus_active = false;

    DayChanges skipToNextDay();
    DayChanges startNewDay();
    [[nodiscard]] bool allPlayersSleeping() const;
    // a la mañana todos amanecen en la granja, al lado de su cama si tienen una colocada
    void wakeUp(Player& player) const;
    void wakeUp(const std::string& username, PlayerData& saved) const;
    // mapa y celda donde amanece; nullopt si se queda donde esta
    [[nodiscard]] std::optional<std::pair<std::string, position_t>> wakeUpSpot(
            const std::string& username, const std::string& map_name) const;
};

#endif
