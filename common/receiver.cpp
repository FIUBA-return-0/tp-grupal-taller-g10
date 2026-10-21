#include "receiver.h"

template <typename T, typename P>
void Receiver<T, P>::run() {
    while (should_keep_running()) {
        try {
            auto message = protocol.recv_req();
            receiver_queue->try_push(message);
        } catch (const std::exception& e) {
            break;  // TODO
        }
    }
}
