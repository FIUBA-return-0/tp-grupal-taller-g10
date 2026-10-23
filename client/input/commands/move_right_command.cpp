#include "move_right_command.h"

void MoveRightCommand::execute(std::string username,
                               std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests) {
    auto req = MoveRequest{username, 1, 0};
    requests.get()->try_push(std::make_shared<Request>(req));
}
