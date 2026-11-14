#ifndef PLAYER_H
#define PLAYER_H
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "../../common/configuration_structs.h"
#include "../../common/types_temp.h"
#include "../farm/harvest.h"


class PlayerStatusResponse;

class Player {
public:
    Player(const std::string& username, const PlayerConfig& player_config);
    uint8_t getEnergy() const;
    const std::string& getUsername() const;
    position_t position;
    uint8_t selected_slot = 0;
    void fillHotbar(const std::array<item_t, 9>& hbar);
    std::shared_ptr<PlayerStatusResponse> getCurrentStatus() const;
    void setEnergy(int diff);
    void recoverForNewDay();
    void takeDamage(uint16_t amount);
    PlayerState getState() const;
    uint8_t getCurrentMap() const;
    void updateGold(uint16_t amount);
    void setGold(uint16_t new_gold);
    uint16_t getGold();
    void consumeItem(uint8_t slot);
    item_t* getSelected();
    void addItem(const item_t& item);
    void setSleeping(bool value);
    bool isSleeping() const;
    void pickUp(const Harvest& harvest);
    void receive(const item_t& item);
    void sellSelected(ItemType type, uint8_t amount);
    // temp
    size_t getCurrentLevel() const { return current_level; }

private:
    // todo cuando este implementado el editor y el refactor de los mapas , este current level va a
    // venir de ahi
    size_t current_level = 0;
    static constexpr uint16_t MAX_STACK = 50;
    ScenarioType current_map;
    void setState(PlayerState new_state);
    PlayerState status;
    uint8_t getSelectedSlot() const;
    void selectSlot(uint8_t slot);
    uint8_t current_hp;
    std::string username;
    std::array<item_t, 9> hotbar;
    uint8_t current_energy;
    uint16_t gold;
    bool sleeping = false;
    PlayerConfig config;
};

#endif
