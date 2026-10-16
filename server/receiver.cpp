#include "receiver.h"

void Receiver::run() {
    while (should_keep_running()) {
        void* message = protocol.recv_message();
        receiver_queue.try_push(message);
    }
}
