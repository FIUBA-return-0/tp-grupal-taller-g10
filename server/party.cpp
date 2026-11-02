#include "party.h"

#include <chrono>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>

#include <sys/socket.h>
#include <unistd.h>

#include "common/receiver.h"
#include "common/requests/move_request.h"
#include "common/requests/request.h"
#include "common/responses/move_response.h"
#include "common/responses/npc_response.h"
#include "common/responses/player_status_response.h"
#include "common/responses/receive_message_response.h"

#include "configuration.h"
#include "party_visitor.h"


// TODO pasar a constante
const auto collectives = std::unordered_map<uint8_t, bool>({{0, false}});
constexpr int64_t FRAMERATE = 1000000 / 60;
using std::chrono::duration_cast;
using std::chrono::microseconds;
using std::chrono::steady_clock;

Party::Party(std::shared_ptr<RecvQueue> recv_queue, PlayerPair starter_player,
             const std::string& player_name):
        party_visitor(std::make_unique<PartyVisitor>(*this)), recv_queue(recv_queue) {
    senders.try_emplace(player_name, starter_player);
}
// todo poner el trycatch
void Party::run() {
    for (auto& [name, _]: senders) broadcast_status(name);
    auto t1 = now();
    int64_t tick = 0;
    while (should_keep_running() && !senders.empty()) {
        //* cambiar a trypop
        const auto msg = recv_queue->pop();

        uint8_t opcode = 0;
        if (const auto req = std::dynamic_pointer_cast<IRequest>(msg)) {
            try {
                req->accept(*party_visitor);
            } catch (const std::exception&) {
                // request inválida para este estado: se ignora
            }
        }

        if (is_collective(opcode)) {
            // Buscar a quién se lo mando
        }
        /*
        auto resp_ptr = std::make_shared<Response>(response);
        for (auto& [name, pair]: senders) {
            pair.first->try_push(resp_ptr);
        }
        */
        for (auto& [username, player_pair]: senders) {
            auto player = player_pair.second;
            auto hp_energy_response =
                    PlayerStatusResponse(std::move(username), player.getHP(), player.getEnergy());
            for (auto& [sender_username, sender_player_pair]: senders) {
                auto queue = sender_player_pair.first;
                queue->push(std::make_shared<PlayerStatusResponse>(hp_energy_response));
            }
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

// se cambia de add_player a connect para que seea mas fescriptivo y se entienda que devuelve una
// forma de comunicarse con la partida ( la cola C->S )
std::shared_ptr<RecvQueue> Party::connect(const std::string& username,
                                          const std::shared_ptr<SenderQueue>& user_queue) {
    /* const ref por clion, la unica parte donde se copia ( aumenta el contador en uno )
     * es cuando creo el PlayerPair.
     */
    //! ponerun mutex
    auto [it, inserted] = senders.try_emplace(username, PlayerPair(user_queue, Player()));
    broadcast_status(username);
    send_npcs(user_queue);
    if (!inserted) {
        throw std::invalid_argument("Could not connect playher to party");
    }
    return recv_queue;
}

int64_t Party::now() {
    return std::chrono::duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}
position_t Party::move(const MoveRequest& movereq) {
    Player& p = get_player(movereq.getUsername());
    const position_t pos = map.move_player(p, movereq.offsetX(), movereq.offsetY());

    // MOVE es colectivo: todos los jugadores de la party ven el movimiento
    for (auto& [name, pair]: senders) {
        try {
            pair.first->try_push(std::make_shared<MoveResponse>(movereq.getUsername(),
                                                                static_cast<int16_t>(pos.x),
                                                                static_cast<int16_t>(pos.y)));
        } catch (const ClosedQueue&) {
            // ese jugador se desconectó
        }
    }
    return pos;
}
Party::~Party() = default;

Player& Party::get_player(const std::string& username) {
    auto it = senders.find(username);
    // todo if it.end() -> hacer algo
    return it->second.second;
}

void Party::broadcast_status(const std::string& username) {
    const Player& player = get_player(username);
    const auto status = std::make_shared<PlayerStatusResponse>(std::string(username),
                                                               player.getHP(), player.getEnergy());
    for (auto& [name, pair]: senders) {
        try {
            pair.first->try_push(status);  // mismo mensaje, inmutable
        } catch (const ClosedQueue&) {}
    }
}

void Party::send_npcs(const std::shared_ptr<SenderQueue>& user_queue) {
    Configuration* config = Configuration::getInstance();
    auto npcs = config->getGameConfig().npcs;
    for (auto& [npc, npc_info]: npcs) {
        const auto npc_res = std::make_shared<NPCResponse>(npc_info.name, position_t{0, 0});
        try {
            user_queue->try_push(npc_res);
        } catch (const ClosedQueue&) {}
    }
}

void Party::sendMessage(const SendMessageRequest& message) {
    const auto res =
            std::make_shared<ReceiveMessageResponse>(message.getSender(), message.getContent());
    std::string message_receiver = message.getReceiver();
    if (message_receiver.empty()) { /*si el mensaje no tiene receiver, se lo envío a todos*/
        for (auto& [name, pair]: senders) {
            try {
                pair.first->push(res);
            } catch (const ClosedQueue&) {}
        }
    }
    auto it = senders.find(message.getReceiver());
    if (it == senders.end()) { /*si el receiver no existe, le mando error al sender*/
        return
    }
    try {
        it->second.first->push(res);
    } catch (const ClosedQueue&) {}
}
