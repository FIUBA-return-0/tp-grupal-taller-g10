#include "party.h"

void Party::run() {
    while (should_keep_running()) {
        const auto req = recv_queue.pop();
        auto response = req->execute();
        sender_queue.try_push(response);
    }
}
