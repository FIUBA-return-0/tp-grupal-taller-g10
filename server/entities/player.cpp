#include "player.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "../farm/harvest.h"
#include "../map.h"
#include "common/responses/player_status_response.h"
#include "server/constants.h"
#include "server/map.h"
#include "server/messages.h"

Player::Player(const std::string& username, const PlayerConfig& player_config, Map& spawn_map,
               const position_t spawn_pos):
        position(spawn_pos),
        current_map(&spawn_map),
        username(username),
        current_energy(player_config.default_energy),
        current_hp(player_config.default_hp),
        status(PlayerState::ALIVE),
        hotbar(std::array<item_t, INVENTORY_SLOTS>()),
        gold(std::rand() % (INITIAL_GOLD_MAX + 1)),
        config(player_config) {}

const std::string& Player::getUsername() const { return username; }

uint16_t Player::getHP() const { return current_hp; }

uint16_t Player::getEnergy() const { return current_energy; }

void Player::setValue(const uint16_t new_value, const Opcode value_name) {
    if (value_name == SET_HP) {
        current_hp = new_value;
    } else {
        current_energy = new_value;
    }
    if (current_hp == 0 || current_energy == 0)
        setState(PlayerState::FAINTED);
}

// void Player::setHP(uint16_t new_hp) {
//     current_hp = new_hp;
//     if (current_hp == 0) {
//         setState(PlayerState::FAINTED);
//     }
// }
//
// void Player::setEnergy(uint16_t new_energy) {
//     current_energy = new_energy;
//     if (current_energy == 0) {
//         setState(PlayerState::FAINTED);
//     }
// }

void Player::updateEnergy(const int diff) {
    const int updated = int(current_energy) + diff;
    // gastar solo recorta en 0: si un cheat la puso por encima del maximo, se mantiene
    // recuperar no pasa del maximo, pero tampoco baja a quien ya estaba por encima
    const int top = std::max(int(current_energy), int(config.default_energy));
    current_energy =
            static_cast<uint16_t>(diff < 0 ? std::max(0, updated) : std::min(updated, top));
    if (current_energy == 0) {
        setState(PlayerState::FAINTED);
    }
}

void Player::takeDamage(uint16_t amount) {
    if (status == PlayerState::FAINTED || amount == 0) {
        return;
    }
    updateEnergy(-config.damage_energy_cost);
    took_damage = true;
    if (amount >= current_hp) {
        current_hp = 0;
        setState(PlayerState::FAINTED);
    } else {
        current_hp -= amount;
    }
}

void Player::recoverForNewDay() {
    const bool rested = status == PlayerState::ASLEEP || status == PlayerState::IN_BED;
    const int hp =
            rested ? config.default_hp : std::max(1, config.default_hp / UNRESTED_RECOVERY_DIVISOR);
    const int energy = rested ? config.default_energy :
                                std::max(1, config.default_energy / UNRESTED_RECOVERY_DIVISOR);
    current_hp = static_cast<uint16_t>(hp);
    current_energy = static_cast<uint16_t>(energy);
    status = PlayerState::ALIVE;
}

void Player::boostMaxStats(const uint8_t percent, const bool raise_current) {
    if (stats_boosted || percent == 0) {
        return;
    }
    stats_boosted = true;
    const auto boosted = [percent](const uint16_t value) {
        return static_cast<uint16_t>(
                std::min<uint32_t>(UINT16_MAX, value * (100u + percent) / 100u));
    };
    const uint16_t hp_bonus = boosted(config.default_hp) - config.default_hp;
    const uint16_t energy_bonus = boosted(config.default_energy) - config.default_energy;
    config.default_hp = static_cast<uint16_t>(config.default_hp + hp_bonus);
    config.default_energy = static_cast<uint16_t>(config.default_energy + energy_bonus);
    if (raise_current && status != PlayerState::FAINTED) {
        current_hp = static_cast<uint16_t>(std::min<uint32_t>(UINT16_MAX, current_hp + hp_bonus));
        current_energy = static_cast<uint16_t>(
                std::min<uint32_t>(UINT16_MAX, current_energy + energy_bonus));
    }
}

PlayerState Player::getState() const { return status; }

Map* Player::getMap() const { return current_map; }


bool Player::isInBed() const { return status == PlayerState::IN_BED; }

bool Player::isSleeping() const { return status == PlayerState::ASLEEP; }

bool Player::isBadlyHurt() const {
    return current_hp * PERCENT_SCALE <= config.default_hp * BADLY_HURT_PERCENT;
}

bool Player::isExhausted() const {
    return current_energy * PERCENT_SCALE <= config.default_energy * EXHAUSTED_PERCENT;
}

bool Player::canStep() {
    if (!isExhausted()) {
        took_tired_step = false;
        return true;
    }
    took_tired_step = !took_tired_step;
    return took_tired_step;
}
std::shared_ptr<PlayerStatusResponse> Player::getCurrentStatus() const {
    return std::make_shared<PlayerStatusResponse>(username, current_hp, config.default_hp,
                                                  current_energy, config.default_energy, hotbar,
                                                  selected_slot, gold, status);
}

void Player::updateGold(uint16_t amount) { gold += amount; }

void Player::setGold(uint16_t new_gold) { gold = new_gold; }

uint16_t Player::getGold() const { return gold; }

void Player::changeMap(Map* destination_map, const position_t destination_pos) {
    if (destination_map->getName().starts_with(DUNGEON_MAP_PREFIX)) {
        took_damage = false;
    }
    this->current_map = destination_map;
    this->position = destination_pos;
}

void Player::fillHotbar(const std::array<item_t, INVENTORY_SLOTS>& hbar) { hotbar = hbar; }

item_t* Player::getSelected() { return getSlot(selected_slot); }

void Player::addItem(const item_t& item) {
    if (getSelected()) {
        throw std::invalid_argument(CANNOT_PICK_UP);
    }
    hotbar.at(selected_slot) = item;
}

uint8_t Player::receive(const item_t& item) {
    validateQuantity(item);
    const auto available_slot = findSlotFor(item);
    if (!available_slot)
        return 0;

    return store(*available_slot, item);
}

void Player::give(const item_t& item) {
    validateQuantity(item);
    auto target = std::ranges::find_if(hotbar, [&](const item_t& slot) {
        return canStack(slot, item) && *slot.quantity + *item.quantity <= MAX_STACK;
    });
    if (target == hotbar.end()) {
        target = std::ranges::find_if(hotbar, [](const item_t& slot) { return isEmpty(slot); });
    }
    if (target == hotbar.end()) {
        throw std::invalid_argument(HOTBAR_FULL);
    }
    store(*target, item);
}

void Player::pickUp(const Harvest& harvest) {
    item_t item{};
    item.type = harvest.getType();
    item.category = ItemCategory::Crop;
    item.quality = harvest.getQuality();
    item.quantity = harvest.getAmount();
    item.buy_price = harvest.getFinalPrice();
    item.sell_price = std::nullopt;

    give(item);
}

void Player::consumeItem(const uint8_t slot) { removeFrom(slot, 1); }

void Player::sellSelected(const ItemType type, const uint8_t amount) {
    sellFrom(selected_slot, type, amount);
}

item_t* Player::getSlot(const uint8_t slot) {
    item_t& item = hotbar.at(slot);
    return isEmpty(item) ? nullptr : &item;
}

void Player::sellFrom(const uint8_t slot, const ItemType type, const uint8_t amount) {
    const item_t* item = getSlot(slot);
    if (!item || item->type != type) {
        throw std::invalid_argument(SLOT_ITEM_MISMATCH);
    }
    removeFrom(slot, amount);
}

uint8_t Player::take(const item_t& wanted, const uint8_t max) {
    uint8_t taken = 0;
    while (taken < max) {
        item_t* slot = findItem(wanted);
        if (slot == nullptr) {
            break;
        }
        const auto amount = static_cast<uint8_t>(std::min<uint16_t>(*slot->quantity, max - taken));
        taken += amount;
        decrease(*slot, amount);
    }
    return taken;
}

bool Player::hasInSlot(const uint8_t slot, const item_t& expected) const {
    const item_t& item = hotbar.at(slot);
    return !isEmpty(item) && item == expected && expected.quantity &&
           *item.quantity >= *expected.quantity;
}

uint16_t Player::takeGold(const uint16_t max) {
    const uint16_t taken = std::min(gold, max);
    gold -= taken;
    return taken;
}

PlayerData Player::data() const {
    PlayerData data{};

    data.name = username;
    data.gold = gold;
    data.hp = current_hp;
    data.energy = current_energy;
    data.position = position;
    // el mapa en el que estaba, para que al volver aparezca ahi y no en la granja
    data.map_name = current_map->getName();
    data.hotbar = hotbar;

    return data;
}

void Player::restoreState(const PlayerData& saved_data) {
    position = saved_data.position;
    gold = saved_data.gold;
    current_hp = saved_data.hp;
    current_energy = saved_data.energy;
    hotbar = saved_data.hotbar;

    setState(PlayerState::ALIVE);

    status = (current_hp == 0 || current_energy == 0) ? PlayerState::FAINTED : PlayerState::ALIVE;
}

void Player::setState(const PlayerState new_state) { this->status = new_state; }

bool Player::hasTakenDamage() const { return took_damage; }

bool Player::isEmpty(const item_t& slot) {
    return !slot.quantity.has_value() || *slot.quantity == 0;
}

bool Player::canStack(const item_t& slot, const item_t& item) {
    return !isEmpty(slot) && item == slot && *slot.quantity < MAX_STACK;
}

void Player::validateQuantity(const item_t& item) {
    if (!item.quantity.has_value() || *item.quantity == 0 || *item.quantity > MAX_STACK) {
        throw std::invalid_argument(INVALID_ITEM_QUANTITY);
    }
}

uint8_t Player::store(item_t& slot, const item_t& item) {
    const uint8_t current = isEmpty(slot) ? 0 : *slot.quantity;
    const auto stored = std::min<uint8_t>(*item.quantity, MAX_STACK - current);

    if (isEmpty(slot))
        slot = item;

    slot.quantity = current + stored;
    return stored;
}

item_t* Player::findItem(const item_t& item) {
    const auto it = std::ranges::find_if(
            hotbar, [&](const item_t& slot) { return !isEmpty(slot) && slot == item; });
    return it == hotbar.end() ? nullptr : &*it;
}

item_t* Player::findSlotFor(const item_t& item) {
    auto it = std::ranges::find_if(hotbar, [&](const item_t& s) { return canStack(s, item); });
    if (it == hotbar.end()) {
        it = std::ranges::find_if(hotbar, [](const item_t& s) { return isEmpty(s); });
    }
    return it == hotbar.end() ? nullptr : it;
}

void Player::removeFrom(const uint8_t slot, const uint8_t amount) {
    item_t* item = getSlot(slot);
    if (!item || amount == 0 || *item->quantity < amount) {
        throw std::invalid_argument(NOT_ENOUGH_ITEMS);
    }
    decrease(*item, amount);
}

void Player::decrease(item_t& slot, const uint8_t amount) {
    *slot.quantity -= amount;
    if (*slot.quantity == 0) {
        slot = item_t{};
    }
}


// cppcheck-suppress unusedPrivateFunction
uint8_t Player::getSelectedSlot() const { return selected_slot; }

// cppcheck-suppress unusedPrivateFunction
void Player::selectSlot(const uint8_t slot) {
    if (slot >= INVENTORY_SLOTS) {
        throw std::invalid_argument(INVALID_SLOT_SELECTION);
    }
    selected_slot = slot;
}
