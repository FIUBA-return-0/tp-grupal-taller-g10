#include "key_down_command.h"

#include "../../../common/requests/move_request.h"

KeyDownCommand::KeyDownCommand(uint16_t diff_x, uint16_t diff_y): diff_x(diff_x), diff_y(diff_y) {}

void KeyDownCommand::execute(Context& ctx) {
    ctx.send(std::make_unique<MoveRequest>(ctx.my_username, diff_x, diff_y));
}
