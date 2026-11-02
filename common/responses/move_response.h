#ifndef MOVE_RESPONSE_H
#define MOVE_RESPONSE_H
#include <memory>
#include <string>
#include <utility>

#include "../opcodes.h"
#include "client/network/response_visitor.h"
#include "common/messages/move_message.h"
#include "common/protocol.h"

#include "response.h"


// esencialmente es lo mismo que moveRequest? si, pero es mas claro leer MoveResponse
class MoveResponse: public IResponse, public MoveMessage {
public:
    // es codigo en el .h, pero me parece un monton un cpp para estos getters nada mas;
    int16_t posX() const;
    int16_t posY() const;
    std::string getUsername() const;

    MoveResponse(std::string username, int16_t pos_x, int16_t pos_y);

    static std::shared_ptr<MoveResponse> fromProtocol(Protocol& protocol);

    void accept(ResponseVisitor& visitor) const override;
};


#endif
