#include "sender.h"

template <typename T, typename P>
void Sender<T, P>::run() {
    while (should_keep_running()) {
        try {
            const auto response = sender_queue->pop();
            protocol.send_request(response);
        } catch (const std::exception& e) {
            break;
        }
    }
}

#include "../client/client_protocol.h"

#include "requestDTO.h"

template class Sender<Request, ClientProtocol>;
