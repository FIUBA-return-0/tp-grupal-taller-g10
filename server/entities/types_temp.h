#ifndef TYPES_TEMP_H
#define TYPES_TEMP_H

struct position_t {
    int x;
    int y;

    position_t operator+(const position_t& other) {
        return position_t{this->x + other.x, this->y + other.y};
    }
};

#endif
