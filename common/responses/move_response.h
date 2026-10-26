#ifndef MOVE_RESPONSE_H
#define MOVE_RESPONSE_H
#include <string>
#include <utility>

#include "common/messages/move_message.h"
// esencialmente es lo mismo que moveRequest? si, pero es mas claro leer MoveResponse
class MoveResponse: public MoveMessage {
public:
    // es codigo en el .h, pero me parece un monton un cpp para estos getters nada mas;
    int16_t pos_x() const { return x; }
    int16_t pos_y() const { return y; }

    MoveResponse(std::string username, const int16_t pos_x, const int16_t pos_y):
            MoveMessage(std::move(username), pos_x, pos_y) {}
};

#endif
