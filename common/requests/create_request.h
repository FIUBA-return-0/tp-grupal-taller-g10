#ifndef CREATE_REQUEST_H
#define CREATE_REQUEST_H
#include <string>
#include <vector>

#include "common/parseable.h"

// aka createRequestDTO
//? de la mano con lo de abajo, evaluar si no conviene que sea struct en lugar de la clase, cosas de
// semantica i guess
class CreateRequest: public IParseable {
public:
    // me parece que esta bien que sean public pq sino meto un getter y setter sin ningun sentido
    uint8_t opcode;
    std::string party_name;
    std::string username;
    std::vector<char> parse() override;
    CreateRequest(const std::string& party_name, const std::string& username);
};
#endif
