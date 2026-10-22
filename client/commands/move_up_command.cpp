#include "move_up_command.h"

void MoveUpCommand::execute(std::string username, std::shared_ptr<Queue<Request>>& requests) {
    requests.get()->try_push(MoveRequest{username, 0, -1});
}
