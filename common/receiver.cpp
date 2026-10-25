#include "receiver.h"

#include <utility>

Receiver::Receiver(Protocol& protocol,
                   std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue):
        protocol(protocol), receiver_queue(std::move(receiver_queue)) {}

void Receiver::run() {
    while (should_keep_running()) {
        try {
            std::shared_ptr<IParseable> msg = protocol.recv();
            receiver_queue->try_push(msg);
        } catch (const std::exception& e) {
            break;
        }
    }
}
