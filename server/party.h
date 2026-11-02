#ifndef PARTY_H
#define PARTY_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include "../common/libs/queue.h"
#include "../common/libs/thread.h"
#include "common/parseable.h"
#include "common/queues_types.h"
#include "common/requests/move_request.h"
#include "common/requests/request.h"
#include "common/requests/send_message_request.h"

#include "map.h"

class PartyVisitor;

using PlayerPair = std::pair<std::shared_ptr<SenderQueue>, Player>;

class Party: public Thread {
private:
    std::unique_ptr<PartyVisitor> party_visitor;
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
    position_t move(const MoveRequest& movereq);

    void send_npcs(const std::shared_ptr<SenderQueue>& user_queue);
    void broadcast_status(const std::string& username);

    void sendMessage(const SendMessageRequest& message);

    ~Party() override;
    void run() override;

    Party(const Party&) = delete;
    Party& operator=(const Party&) = delete;

    Party(Party&& other) = delete;
    Party& operator=(Party&& other) = delete;
};

#endif
