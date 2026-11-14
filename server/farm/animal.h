#ifndef ANIMAL_H
#define ANIMAL_H

#include <optional>

#include "../../common/configuration_structs.h"
#include "../../common/types_temp.h"

class Animal {
public:
    virtual std::optional<item_t> onClick() = 0;
    virtual void update() = 0;
    explicit Animal(const AnimalConfig& attributes);
    ItemType getType() const;

    virtual ~Animal() = default;

protected:
    AnimalConfig attributes;
    uint8_t days_since_produced;
};

#endif
