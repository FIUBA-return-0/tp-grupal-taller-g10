#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <string>

class CommandHandler {
public:
    static int handle_move(uint8_t player_id, int offset_x, int offset_y);
    static int handle_join(uint16_t party_id, uint8_t player_id);
    static int handle_create(const std::string& party_name);
};

#endif
