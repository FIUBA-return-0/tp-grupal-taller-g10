#include "move_down_command.h"

void MoveDownCommand::execute(std::string username, std::shared_ptr<Queue<Request>>& requests) {
    requests.get()->try_push(MoveRequest{username, 0, 1});
}
