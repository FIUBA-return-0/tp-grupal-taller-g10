#ifndef LEAVE_BUNDLE_ROOM_RESPONSE_H
#define LEAVE_BUNDLE_ROOM_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "response.h"

// se manda al salir de una habitacion del community center, para que el cliente deje de mostrar
// el boton de donar de ese bundle
class LeaveBundleRoomResponse: public IResponse, public IParseable {
public:
    std::string map_name;  // la habitacion de la que salio

    explicit LeaveBundleRoomResponse(std::string map_name);

    static std::shared_ptr<LeaveBundleRoomResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
    void accept(ResponseVisitor& visitor) const override;
};

#endif
