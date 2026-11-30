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
    const std::string& getUsername() const;
    position_t position;
    uint8_t selected_slot = 0;
    uint16_t getHP() const;
    uint16_t getEnergy() const;
    void setValue(uint16_t new_value, Opcode value_name);
    void setHP(uint16_t new_hp);
    void setEnergy(uint16_t new_energy);
    void updateEnergy(int diff);
    void takeDamage(uint16_t amount);
    void recoverForNewDay();
    // sube la vida y energia maximas un percent% (premio del set de pelea); se aplica una sola vez.
    // raise_current tambien suma la diferencia a la vida y energia actuales
    void boostMaxStats(uint8_t percent, bool raise_current);
    PlayerState getState() const;
    Map* getMap() const;
    bool isInBed() const;
    bool isSleeping() const;
    // vida <= 20% del maximo: es la mitad de efectivo
    bool isBadlyHurt() const;
    // energia <= 10% del maximo: camina a la mitad de velocidad
    bool isExhausted() const;
    // con poca energia acepta un paso de cada dos; sin cansancio siempre true
    bool canStep();
    std::shared_ptr<PlayerStatusResponse> getCurrentStatus() const;

    void updateGold(uint16_t amount);
    void setGold(uint16_t new_gold);
    uint16_t getGold() const;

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
    // true si en el slot sigue el item esperado (mismo tipo y calidad) con al menos esa cantidad
    bool hasInSlot(uint8_t slot, const item_t& expected) const;
    void removeFrom(uint8_t slot, uint8_t amount);
    PlayerData data() const;
    void restoreState(const PlayerData& data);
    void setState(PlayerState new_state);
    bool hasTakenDamage() const;

private:
    Map* current_map;
    static bool isEmpty(const item_t& slot);
    static bool canStack(const item_t& slot, const item_t& item);
    static void validateQuantity(const item_t& item);
    static uint8_t store(item_t& slot, const item_t& item);
    item_t* findItem(const item_t& item);

    item_t* findSlotFor(const item_t& item);
    static void decrease(item_t& slot, uint8_t amount);

    // todo cuando este implementado el editor y el refactor de los mapas , este current level va a
    // venir de ahi
    uint8_t getSelectedSlot() const;
    void selectSlot(uint8_t slot);
    // para la dungeon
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
