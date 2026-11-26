#include "receiver.h"

#include <utility>

#include "requests/request.h"
#include "server/client_handler.h"

Receiver::Receiver(Protocol& protocol,
                   std::shared_ptr<Queue<std::shared_ptr<IParseable>>> receiver_queue,
                   std::function<void(std::shared_ptr<IParseable>)> handler,
                   std::function<void()> on_finish):
        protocol(protocol),
        receiver_queue(std::move(receiver_queue)),
        handler(std::move(handler)),
        on_finish(std::move(on_finish)) {}

void Receiver::run() {
    while (should_keep_running()) {
        try {
            std::shared_ptr<IParseable> msg = protocol.recv();

            if (handler) {
                handler(std::move(msg));
            } else {
                receiver_queue->try_push(std::move(msg));
            }
        } catch (const std::exception& e) {
            if (should_keep_running()) {
                std::cerr << "Receiver terminó: " << e.what() << std::endl;
                if (is_alive())
                    disconnected = true;
            }
            break;
        }
    }
    if (receiver_queue) {
        try {
            receiver_queue->close();
        } catch (const std::exception&) {
            // ya estaba cerrada
        }
    }
    if (on_finish) {
        on_finish();
    }
}

bool Receiver::wasDisconnected() const { return disconnected; }
