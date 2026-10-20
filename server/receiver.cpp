#include "receiver.h"

#include <memory>

#include "common/executable.h"

Receiver::Receiver(Protocol& protocol,
                   std::shared_ptr<Queue<std::shared_ptr<IParseable>>>& receiver_queue):
        protocol(protocol), receiver_queue(receiver_queue) {}


void Receiver::run() {
    while (should_keep_running()) {
        auto message = protocol.recv_req();
        receiver_queue->try_push(message);
    }
}
