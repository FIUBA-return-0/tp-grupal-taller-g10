#include <cstdint>
#include <stdexcept>
#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H

class IdGenerator {
    uint32_t next_id = 1;

public:
    uint32_t next() {
        if (next_id == 0)
            throw std::overflow_error("No more IDs available");

        return next_id++;
    }
};

#endif
