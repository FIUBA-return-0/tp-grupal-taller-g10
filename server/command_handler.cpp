#include "command_handler.h"

#include <string>

int CommandHandler::handle_move(uint8_t player_id, int offset_x, int offset_y) {
    // hacer cosas magicas

    return player_id + offset_x + offset_y;
}

int CommandHandler::handle_join(uint16_t party_id, uint8_t player_id) {
    return party_id + player_id;
}

int CommandHandler::handle_create(const std::string& party_name) { return party_name.size(); }
