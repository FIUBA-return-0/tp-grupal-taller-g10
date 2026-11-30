#ifndef ANIMAL_H
#define ANIMAL_H

#include <optional>

#include "../../../common/configuration_structs.h"
#include "../../../common/types_temp.h"

class Animal {
public:
    Animal(const Animal&) = delete;
    Animal& operator=(const Animal&) = delete;
    explicit Animal(const AnimalConfig& attributes);

    virtual std::optional<item_t> onClick() { return std::nullopt; }
    virtual std::optional<item_t> dailyProduct() { return std::nullopt; }
    virtual void update() = 0;

    [[nodiscard]] ItemType getType() const;
    [[nodiscard]] uint8_t getDaysSinceProduced() const;
    [[nodiscard]] virtual bool productReady() const;
    virtual void restoreState(uint8_t days, bool ready);

    bool tickMovement();
    void setMoveCooldown(uint16_t ticks);

    virtual ~Animal() = default;

protected:
    AnimalConfig attributes;
    uint8_t days_since_produced;
    uint16_t move_cooldown = 0;
};

#endif
