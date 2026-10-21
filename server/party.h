#ifndef PARTY_H
#define PARTY_H

#include <memory>
#include <string>
#include <tuple>
#include <unordered_map>

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"
#include "common/receiver.h"
#include "common/requestDTO.h"
#include "common/sender.h"

#include "command_handler.h"
#include "map.h"


using SenderQueue = Queue<int>;

class Party: public Thread {
private:
    std::unordered_map<std::string, std::tuple<std::shared_ptr<SenderQueue>, Player>> senders;
    std::shared_ptr<Queue<std::shared_ptr<Request>>> recv_queue;
    bool is_collective(uint8_t opcode);

    void sleep_and_calc_next_it(int64_t& t1, int64_t& tick);
    Map map;
    int64_t now();
    Player get_player(const std::string& username);

public:
    Party(std::shared_ptr<Queue<std::shared_ptr<Request>>> recv_queue,
          std::shared_ptr<SenderQueue> starter_queue, const std::string& player_name);
    void add_player(const std::string& username, std::shared_ptr<Queue<int>> user_queue);

    void run() override;

    Party(const Party&) = delete;
    Party& operator=(const Party&) = delete;

    Party(Party&& other) = delete;
    Party& operator=(Party&& other) = delete;
};

#endif
