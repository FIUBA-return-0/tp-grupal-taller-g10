#include "sender.h"

void Sender::run() {
    while (should_keep_running()) {
        void* response = sender_queue.pop();
        protocol.send_message(response);
    }
}
