#include "move_right_command.h"

void MoveRightCommand::execute(std::string username, std::shared_ptr<Queue<Request>>& requests) {
    requests.get()->try_push(MoveRequest{username, 1, 0});
}
