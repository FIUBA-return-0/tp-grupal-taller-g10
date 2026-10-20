#include "receiver.h"

#include <memory>
#include <utility>

#include "common/command_dto.h"

Receiver::Receiver(ServerProtocol& protocol,
                   std::shared_ptr<Queue<std::shared_ptr<CommandDTO>>>& receiver_queue):
        protocol(protocol), receiver_queue(receiver_queue) {}

void Receiver::run() {
    while (should_keep_running()) {
        try {
            auto message = protocol.recv_req();
            receiver_queue->try_push(message);
        } catch (const std::exception& e) {
            // Log error or break if connection closed
            break;
        }
    }
}
