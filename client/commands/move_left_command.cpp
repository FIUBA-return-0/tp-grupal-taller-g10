#include "move_left_command.h"

void MoveLeftCommand::execute(std::string username, std::shared_ptr<Queue<Request>>& requests) {
    requests.get()->try_push(MoveRequest{username, -1, 0});
}
