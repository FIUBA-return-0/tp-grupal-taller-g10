#ifndef ANIMAL_MODEL_H
#define ANIMAL_MODEL_H

#include <cstdint>

#include "../../../common/animal_type.h"
#include "../positions.h"

class AnimalModel {
public:
    uint32_t id;
    AnimalType type;
    WorldPosition position;

    AnimalModel(uint32_t id, AnimalType type, WorldPosition position):
            id(id), type(type), position(position) {}
};

#endif
