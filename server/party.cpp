#include "party.h"

#include <chrono>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

#include <unistd.h>

#include "common/receiver.h"

#include "command_handler.h"

// TODO pasar a constante
const auto collectives = std::unordered_map<uint8_t, bool>({{0, false}});
constexpr int64_t FRAMERATE = 1000000 / 60;
using std::chrono::duration_cast;
using std::chrono::microseconds;
using std::chrono::steady_clock;

Party::Party(std::shared_ptr<Queue<Request>> recv_queue, std::shared_ptr<SenderQueue> starter_queue,
             const std::string& player_name):
        recv_queue(recv_queue) {

    senders.try_emplace(player_name, starter_queue);
}

void Party::run() {
    auto t1 = now();
    int64_t tick = 0;

    while (should_keep_running() && !senders.empty()) {
        const auto req = recv_queue->pop();

        int response = 0;
        uint8_t opcode = 0;

        std::visit(
                [&](auto&& cmd) {
                    using T = std::decay_t<decltype(cmd)>;
                    if constexpr (std::is_same_v<T, MoveRequest>) {
                        opcode = 0;
                        response = CommandHandler::handle_move(cmd.player_id, cmd.offset_x,
                                                               cmd.offset_y);
                    } else if constexpr (std::is_same_v<T, CreateRequest>) {
                        opcode = 1;
                        response = CommandHandler::handle_create(cmd.party_name);
                    } else if constexpr (std::is_same_v<T, JoinRequest>) {
                        opcode = 2;
                        response = CommandHandler::handle_join(cmd.party_id, cmd.player_id);
                    }
                },
                req);

        if (is_collective(opcode)) {
            //? buscar a quien le mando
        }

        for (auto& [name, queue]: senders) {
            queue->try_push(response);
        }

        sleep_and_calc_next_it(t1, tick);
    }
}

// TODO pasar a constante
// cppcheck-suppress functionStatic
bool Party::is_collective(const uint8_t opcode) { return collectives.contains(opcode); }


void Party::sleep_and_calc_next_it(int64_t& t1, int64_t& tick) {
    const int64_t t2 = now();
    const int64_t rest = FRAMERATE - (t2 - t1);  // el tiempo que deberia descamsar

    if (rest < 0) {  // si no tengo que descansar ( me tomo mas tiempo de lo que ocupa un frame )
        const int64_t over = -rest;  // lo que me pase  5
        const int64_t lost =
                over -
                over % FRAMERATE;  // tmb es lo que me pase pero es util si me pase mas de unframe
        t1 += lost;
        tick += lost / FRAMERATE;  // cuantosticks ocuparon ese tiempo que me pase.
    } else {
        std::this_thread::sleep_for(microseconds(rest));
    }

    t1 += FRAMERATE;
    tick += 1;
}

void Party::add_player(const std::string& username, std::shared_ptr<Queue<int>> user_queue) {
    senders.try_emplace(username, user_queue);
}

int64_t Party::now() {
    return std::chrono::duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}
void Party::move(const MoveRequest& move) {
    Player p = get_player(move.username);
    map.move_player(p, move.offset_x, move.offset_y);
}

Player Party::get_player(const std::string& username) {
    auto it = senders.find(username);
    auto [_, p] = it->second;

    return p;
}
