#include "receiver.h"

#include <utility>

#include "requests/request.h"
#include "server/client_handler.h"

Receiver::Receiver(Protocol& protocol,
                   std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue,
                   ClientHandler* client_handler):
        protocol(protocol),
        receiver_queue(std::move(receiver_queue)),
        client_handler(client_handler) {}

void Receiver::run() {
    while (should_keep_running()) {
        try {
            std::shared_ptr<IParseable> msg = protocol.recv();
            if (client_handler) {
                auto req = std::dynamic_pointer_cast<IRequest>(msg);
                client_handler->handle(req);
            } else {
                receiver_queue->try_push(msg);
            }
        } catch (const std::exception& e) {
            break;
        }
    }
}
