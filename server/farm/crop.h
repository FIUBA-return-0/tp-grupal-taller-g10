#ifndef CROP_H
#define CROP_H

#include "crop_attributes.h"

class Crop {
private:
    CropAttributes attributes;
    ItemType type;
    ItemType harvest_type;

public:
    Crop(ItemType type, ItemType harvest_type, CropAttributes attributes);
    void water();
    ItemType harvest();
    void update();
};

#endif
