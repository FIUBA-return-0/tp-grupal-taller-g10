#include "sender.h"

Sender::Sender(Protocol& protocol, Queue<int>& sender_queue):
        protocol(protocol), sender_queue(sender_queue) {}

void Sender::run() {
    while (should_keep_running()) {
        const auto response = sender_queue.pop();
        protocol.send_res(response);
    }
}
