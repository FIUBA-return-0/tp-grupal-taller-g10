#ifndef CREATE_REQUEST_H
#define CREATE_REQUEST_H
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"
// aka createRequestDTO
//? de la mano con lo de abajo, evaluar si no conviene que sea struct en lugar de la clase, cosas de
// semantica i guess
class CreateRequest: public IParseable {
public:
    // me parece que esta bien que sean public pq sino meto un getter y setter sin ningun sentido
    uint8_t opcode;
    std::string party_name;
    std::string username;
    CreateRequest(std::string& party_name, std::string& username);
    std::vector<char> parse() override;
    static std::shared_ptr<IParseable> from_protocol(Protocol& protocol);
};
#endif
