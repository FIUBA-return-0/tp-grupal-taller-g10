#include "id.h"

#include <limits>
#include <stdexcept>

template <typename T>
Id<T>::Id() {
    // supongamos que t es uint8_t, el limite va a ser 255, si el proximo id es 256, falla.
    if (next_id > std::numeric_limits<T>::max()) {
        throw std::overflow_error("No more ID's left");
    }
    id = static_cast<T>(next_id++);
}


template <typename T>
T Id<T>::value() const {
    return id;
}
