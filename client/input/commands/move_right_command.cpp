#include "move_right_command.h"

#include "../../../common/requests/move_request.h"


void MoveRightCommand::execute(std::string username,
                               std::shared_ptr<Queue<std::shared_ptr<IRequest>>>& requests) {
    auto req = MoveRequest{username, 1, 0};
    requests.get()->try_push(std::make_shared<MoveRequest>(req));
}
