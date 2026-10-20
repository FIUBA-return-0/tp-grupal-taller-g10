#include "command_handler.h"

#include <string>

#include "party.h"

int CommandHandler::handle_move(const MoveRequest&, Party& party) { party.move(MoveRequest) }

int CommandHandler::handle_join(uint16_t party_id, uint8_t player_id) {
    return party_id + player_id;
}

int CommandHandler::handle_create(const std::string& party_name) { return party_name.size(); }


int CommandHandler::handle_command(const ClientRequest& req, Party& party) {
    if (auto val = std::get_if<&MoveRequest>()) {
        return handle_move(val, party);
    }
}
