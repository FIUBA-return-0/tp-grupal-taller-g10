#ifndef PARTY_ID_H
#define PARTY_ID_H
#include <cstdint>

template <typename T>

class Id {
private:
    T id;
    inline static uint32_t next_id = 1;
    /*
     * tiene que ser inline pq party_id se va a importar de varios lguares y puede causar que se
     * repita. es uint32_t por que tiene que poder ser mayor a lo que yo quiero almacenar. entonces
     * cuando llegue a ese valor mayor , va atirar un error.
     */

public:
    Id();
    T value() const;
};
#endif
