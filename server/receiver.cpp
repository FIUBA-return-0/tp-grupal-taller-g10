#include "receiver.h"

#include <memory>
Receiver::Receiver(Protocol& protocol, Queue<std::shared_ptr<Command>>& receiver_queue):
        protocol(protocol), receiver_queue(receiver_queue) {}

void Receiver::run() {
    while (should_keep_running()) {
        auto message = protocol.recv_message();
        receiver_queue.try_push(message);
    }
}
