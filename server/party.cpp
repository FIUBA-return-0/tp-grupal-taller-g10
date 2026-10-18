#include "party.h"

void Party::run() {
    while (should_keep_running) {
        const auto req = recv_queue.pop();
        int response = command_handler.handle_command(req.get());
        sender_queue.try_push(response);
    }
}
