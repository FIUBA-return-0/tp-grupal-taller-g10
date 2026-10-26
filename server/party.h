#ifndef PARTY_H
#define PARTY_H

#include <memory>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"
#include "common/receiver.h"
#include "common/requestDTO.h"
#include "common/sender.h"

#include "command_handler.h"
#include "map.h"


using SenderQueue = Queue<std::shared_ptr<Response>>;
using RecvQueue = Queue<std::shared_ptr<Request>>;
using PlayerPair = std::pair<std::shared_ptr<SenderQueue>, Player>;

class Party: public Thread {
private:
    std::unordered_map<std::string, PlayerPair> senders;
    std::shared_ptr<RecvQueue> recv_queue;
    bool is_collective(uint8_t opcode);

    void sleep_and_calc_next_it(int64_t& t1, int64_t& tick);
    Map map;
    int64_t now();
    Player& get_player(const std::string& username);

public:
    Party(std::shared_ptr<RecvQueue> recv_queue, PlayerPair starter_player,
          const std::string& player_name);

    std::shared_ptr<RecvQueue> connect(const std::string& username,
                                       const std::shared_ptr<SenderQueue>& user_queue);
    position_t move(const MoveRequest& move);

    void run() override;

    Party(const Party&) = delete;
    Party& operator=(const Party&) = delete;

    Party(Party&& other) = delete;
    Party& operator=(Party&& other) = delete;
};

#endif
