#include "move_down_command.h"

void MoveDownCommand::execute(std::string username,
                              std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests) {
    auto req = MoveRequest{username, 0, 1};
    requests.get()->try_push(std::make_shared<Request>(req));
}
