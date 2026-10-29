#include "move_up_command.h"

#include "../../../common/requests/move_request.h"

void MoveUpCommand::execute(std::string username,
                            std::shared_ptr<Queue<std::shared_ptr<IRequest>>>& requests) {
    auto req = MoveRequest{username, 0, -1};
    requests.get()->try_push(std::make_shared<MoveRequest>(req));
}
