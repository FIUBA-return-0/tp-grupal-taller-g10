#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <string>

#include "common/requestDTO.h"
#include "common/responseDTO.h"

class Party;  // forward de claration para evitar import circulares
class CommandHandler {
private:
    static Response handle_move(const MoveRequest&, Party& party);

public:
    static Response handle_command(const Request& req, Party& party);
};

#endif
