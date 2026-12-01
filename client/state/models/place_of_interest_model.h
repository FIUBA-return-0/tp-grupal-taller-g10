#ifndef PLACE_OF_INTEREST_MODEL_H
#define PLACE_OF_INTEREST_MODEL_H

#include <string>

#include "../positions.h"

struct PlaceOfInterestModel {
    std::string label;
    WorldPosition pos;
};

#endif
