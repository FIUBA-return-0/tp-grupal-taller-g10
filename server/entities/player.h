#ifndef PLAYER_H
#define PLAYER_H

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "../../common/configuration_structs.h"
#include "../../common/inventory_rules.h"
#include "../../common/types_temp.h"
#include "../persistence_structs.h"
#include "common/opcodes.h"

class PlayerStatusResponse;
class Harvest;
class Map;

class Player {
public:
    static constexpr int BADLY_HURT_PERCENT = 20;
    static constexpr int EXHAUSTED_PERCENT = 10;
    static constexpr int HURT_DAMAGE_DIVISOR = 2;
    static constexpr int UNRESTED_RECOVERY_DIVISOR = 2;
    static constexpr int INITIAL_GOLD_MAX = 100;

    Player(const std::string& username, const PlayerConfig& player_config, Map& spawn_map,
           position_t spawn_pos);
    [[nodiscard]] const std::string& getUsername() const;
    position_t position;
    uint8_t selected_slot = 0;
    [[nodiscard]] uint16_t getHP() const;
    [[nodiscard]] uint16_t getEnergy() const;
    void setValue(uint16_t new_value, Opcode value_name);
    void updateEnergy(int diff);
    void takeDamage(uint16_t amount);
    void recoverForNewDay();

    void boostMaxStats(uint8_t percent, bool raise_current);
    [[nodiscard]] PlayerState getState() const;
    [[nodiscard]] Map* getMap() const;
    [[nodiscard]] bool isInBed() const;
    [[nodiscard]] bool isSleeping() const;

    [[nodiscard]] bool isBadlyHurt() const;

    [[nodiscard]] bool isExhausted() const;

    bool canStep();
    [[nodiscard]] std::shared_ptr<PlayerStatusResponse> getCurrentStatus() const;

    void updateGold(uint16_t amount);
    void setGold(uint16_t new_gold);
    [[nodiscard]] uint16_t getGold() const;

    void changeMap(Map* destination_map, position_t destination_pos);
    void fillHotbar(const std::array<item_t, INVENTORY_SLOTS>& hbar);
    item_t* getSelected();
    void addItem(const item_t& item);
    uint8_t receive(const item_t& item);
    void give(const item_t& item);
    void pickUp(const Harvest& harvest);
    void consumeItem(uint8_t slot);
    void sellSelected(ItemType type, uint8_t amount);
    item_t* getSlot(uint8_t slot);
    void sellFrom(uint8_t slot, ItemType type, uint8_t amount);
    uint8_t take(const item_t& wanted, uint8_t max);
    uint16_t takeGold(uint16_t max);
    [[nodiscard]] bool hasInSlot(uint8_t slot, const item_t& expected) const;
    void removeFrom(uint8_t slot, uint8_t amount);
    [[nodiscard]] PlayerData data() const;
    void restoreState(const PlayerData& data);
    void setState(PlayerState new_state);
    [[nodiscard]] bool hasTakenDamage() const;

private:
    Map* current_map;
    static bool isEmpty(const item_t& slot);
    static bool canStack(const item_t& slot, const item_t& item);
    static void validateQuantity(const item_t& item);
    static uint8_t store(item_t& slot, const item_t& item);
    item_t* findItem(const item_t& item);

    item_t* findSlotFor(const item_t& item);
    static void decrease(item_t& slot, uint8_t amount);

    [[nodiscard]] uint8_t getSelectedSlot() const;
    void selectSlot(uint8_t slot);

    bool took_damage = false;

    std::string username;
    uint16_t current_energy;
    uint16_t current_hp;
    PlayerState status;
    std::array<item_t, INVENTORY_SLOTS> hotbar;
    uint16_t gold;
    PlayerConfig config;
    bool took_tired_step = false;
    bool stats_boosted = false;
};

#endif
