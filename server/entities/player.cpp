#include "player.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>

#include "../utils/configuration.h"
#include "common/responses/player_status_response.h"
Player::Player(const std::string& username, const PlayerConfig& player_config):
        position(position_t{0, 0}),
        current_map(ScenarioType::FARM),
        status(PlayerState::ALIVE),
        current_hp(static_cast<uint8_t>(player_config.default_hp)),
        username(username),
        hotbar(std::array<item_t, 9>()),
        current_energy(static_cast<uint8_t>(player_config.default_energy)),
        gold(std::rand() % 101),
        config(player_config) {}

// uint8_t Player::getHP() const { return current_hp; }
//
uint8_t Player::getEnergy() const { return current_energy; }

const std::string& Player::getUsername() const { return username; }
//
// const std::array<item_t, 9>& Player::getHotbar() const { return hotbar; }

void Player::fillHotbar(const std::array<item_t, 9>& hbar) { hotbar = hbar; }

std::shared_ptr<PlayerStatusResponse> Player::getCurrentStatus() const {
    return std::make_shared<PlayerStatusResponse>(username, current_hp, current_energy, hotbar,
                                                  selected_slot, gold);
}

void Player::setEnergy(const int diff) {
    current_energy = static_cast<uint8_t>(
            std::clamp(int(current_energy) + diff, 0, int(config.default_energy)));
    if (current_energy == 0) {
        setState(PlayerState::FAINTED);
    }
}

void Player::recoverForNewDay() {
    current_hp = config.default_hp;
    current_energy = config.default_energy;
    sleeping = false;
    status = PlayerState::ALIVE;
}


void Player::takeDamage(uint16_t amount) {
    if (status == PlayerState::FAINTED || amount == 0) {
        return;
    }
    setEnergy(-config.damage_energy_cost);
    if (amount >= current_hp) {
        current_hp = 0;
        setState(PlayerState::FAINTED);
    } else {
        current_hp -= amount;
    }
}

void Player::setState(const PlayerState new_state) { this->status = new_state; }

PlayerState Player::getState() const { return status; }
uint8_t Player::getCurrentMap() const { return static_cast<uint8_t>(current_map); }

// cppcheck-suppress unusedPrivateFunction
uint8_t Player::getSelectedSlot() const { return selected_slot; }

// cppcheck-suppress unusedPrivateFunction
void Player::selectSlot(const uint8_t slot) {
    if (slot >= 9) {
        throw std::invalid_argument("can only select slots 0-8");
    }
    selected_slot = slot;
}

void Player::updateGold(uint16_t amount) { gold += amount; }

uint16_t Player::getGold() { return gold; }

void Player::setGold(uint16_t new_gold) { gold = new_gold; }

void Player::consumeItem(uint8_t slot) {
    item_t& item = hotbar[slot];
    --*item.quantity;
    if (*item.quantity == 0) {
        item = item_t{};
    }
}

item_t* Player::getSelected() {
    item_t& item = hotbar[selected_slot];

    if (!item.quantity.has_value() || *item.quantity == 0) {
        return nullptr;
    }

    return &item;
}

void Player::addItem(const item_t& item) {
    if (getSelected()) {
        throw std::invalid_argument("can't pick up an item");
    }
    hotbar[selected_slot] = item;
}

void Player::setSleeping(const bool value) { sleeping = value; }
bool Player::isSleeping() const { return sleeping; }

void Player::pickUp(const Harvest& harvest) {
    item_t item{};
    item.type = harvest.getType();
    item.category = ItemCategory::Crop;
    item.quality = harvest.getQuality();
    item.quantity = harvest.getAmount();
    item.buy_price = harvest.getFinalPrice();
    item.sell_price = std::nullopt;

    receive(item);
}

void Player::receive(const item_t& item) {
    if (!item.quantity.has_value() || *item.quantity == 0 || *item.quantity > MAX_STACK) {
        throw std::invalid_argument("invalid item quantity");
    }

    item_t* selected = getSelected();

    if (selected == nullptr) {
        hotbar[selected_slot] = item;
        return;
    }

    if (selected->type != item.type || selected->quality != item.quality ||
        selected->buy_price != item.buy_price || selected->sell_price != item.sell_price ||
        *selected->quantity + *item.quantity > MAX_STACK) {
        throw std::invalid_argument("selected slot can't hold that item");
    }

    *selected->quantity += *item.quantity;
}


void Player::sellSelected(ItemType type, uint8_t amount) {
    item_t* selected = getSelected();

    if (!selected || selected->type != type) {
        throw std::invalid_argument("Selected item doesn't match requested item");
    }

    if (amount == 0 || *selected->quantity < amount) {
        throw std::invalid_argument("Not enough items to sell");
    }

    *selected->quantity -= amount;

    if (*selected->quantity == 0) {
        hotbar[selected_slot] = item_t{};
    }
}
