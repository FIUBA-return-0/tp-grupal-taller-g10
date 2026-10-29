#include "sender.h"

#include <utility>

#include "parseable.h"
#include "protocol.h"

// ver despues las recomendaciones de clion, quiero subir el contador del shareed_ptr o no ?
Sender::Sender(Protocol& protocol,
               std::shared_ptr<Queue<std::shared_ptr<IParseable>>> sender_queue):
        protocol(protocol), sender_queue(std::move(sender_queue)) {}

void Sender::run() {
    while (should_keep_running()) {
        try {
            std::shared_ptr<IParseable> msg = sender_queue->pop();
            protocol.send(*msg);
        } catch (const std::exception& e) {
            break;
        }
    }
}
