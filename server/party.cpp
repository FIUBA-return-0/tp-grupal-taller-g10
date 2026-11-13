#include "party.h"

#include <chrono>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>

#include <sys/socket.h>
#include <unistd.h>

#include "common/receiver.h"
#include "common/requests/get_map_request.h"
#include "common/requests/move_request.h"
#include "common/requests/request.h"
#include "common/requests/water_plant_request.h"
#include "common/responses/crop_change_response.h"
#include "common/responses/game_state_response.h"
#include "common/responses/get_catalog_response.h"
#include "common/responses/get_map_response.h"
#include "common/responses/move_response.h"
#include "common/responses/new_tile_response.h"
#include "common/responses/npc_interact_response.h"
#include "common/responses/npc_response.h"
#include "common/responses/open_chat_response.h"
#include "common/responses/player_status_response.h"
#include "common/responses/receive_message_response.h"
#include "common/responses/status_response.h"
#include "utils/configuration.h"
#include "visitors/party_visitor.h"

#include "json_parser.h"

// TODO pasar a constante
constexpr int64_t FRAMERATE = 1000000 / 60;
using std::chrono::duration_cast;
using std::chrono::microseconds;
using std::chrono::steady_clock;

Party::Party(std::shared_ptr<RecvQueue> recv_queue,
             std::shared_ptr<SenderQueue> starter_player_queue, const std::string& player_name):
        party_visitor(std::make_unique<PartyVisitor>(*this)),
        recv_queue(recv_queue),
        configuration(Configuration::getInstance()->getGameConfig()),
        game_state(2) {
    connect(player_name, starter_player_queue);
    for (auto& [type, config]: configuration.npcs) {
        npcs.try_emplace(type, NonPlayableCharacter(type, configuration.npcs));
    }
    auto [scenario] = JsonParser::parseWorld("./mock.json");
    game_state.setMap(scenario);
}

Party::~Party() = default;
// todo poner el trycatch
void Party::run() {
    auto t1 = now();
    int64_t tick = 0;
    int frames_since_call = 0;
    while (should_keep_running()) {
        {
            std::lock_guard<std::mutex> guard(mtx);

            std::shared_ptr<IParseable> msg;
            while (recv_queue->try_pop(msg)) {
                if (const auto req = std::dynamic_pointer_cast<IRequest>(msg)) {
                    try {
                        req->accept(*party_visitor);
                    } catch (const std::exception& e) {
                        std::cerr << "Error procesando request: " << e.what() << std::endl;
                    }
                }
            }

            if (senders.empty()) {
                closed = true;
                break;
            }

            const auto current_state = game_state.getGameState();
            if (++frames_since_call >= 210) {
                frames_since_call = 0;
                game_state.updatePlayerStatus();
            }

            bool player_removed = false;
            for (auto it = senders.begin(); it != senders.end();) {
                try {
                    auto player_status = game_state.getPlayer(it->first).getCurrentStatus();
                    it->second->push(current_state);
                    it->second->push(player_status);
                    ++it;
                } catch (const ClosedQueue&) {
                    game_state.removePlayer(it->first);
                    it = senders.erase(it);
                    player_removed = true;
                }
            }
            if (player_removed) {
                endDayIfAllSleeping();
            }

            broadcastDayChanges(game_state.update());
        }
        sleep_and_calc_next_it(t1, tick);
    }
}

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

std::shared_ptr<RecvQueue> Party::connect(const std::string& username,
                                          const std::shared_ptr<SenderQueue>& user_queue) {
    std::lock_guard<std::mutex> guard(mtx);

    if (closed) {
        return nullptr;
    }

    const auto [it, inserted] = senders.insert_or_assign(username, user_queue);
    if (inserted) {
        game_state.addPlayer(username);
        game_state.getPlayer(username).fillHotbar(configuration.initial_kit);
    }
    chat_history.logMessage({});  // creo q no lo necesito
    send_npcs(user_queue);
    return recv_queue;
}

void Party::move(const MoveRequest& move_req) { game_state.move(move_req); }

int64_t Party::now() {
    return std::chrono::duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}

void Party::send_npcs(const std::shared_ptr<SenderQueue>& user_queue) {
    for (const auto& [npc_type, npc_config]: configuration.npcs) {
        const auto npc_res = std::make_shared<NPCResponse>(npc_type, position_t{0, 0});
        try {
            user_queue->try_push(npc_res);
        } catch (const ClosedQueue&) {}
    }
}

void Party::getMap(const GetMapRequest& request) {
    auto q = senders.find(request.username);
    if (q == senders.end()) {
        throw std::invalid_argument("Player Not Found");
    }
    const auto res = std::make_shared<GetMapResponse>(game_state.getMapInfo(request.map_requested));
    sendToPlayer(res, q->second);
}

void Party::sendMessage(const SendMessageRequest& message) {
    const auto speaker = message.sender;
    const auto target = message.receiver;
    const auto content = message.content;
    const auto res = std::make_shared<ReceiveMessageResponse>(message.sender, message.content);

    try {
        if (target.empty()) {
            for (const auto& p_queue: senders | std::views::values) {
                p_queue->push(res);
            }
            chat_history.logMessage({speaker, target, content});
        } else {
            if (const auto it = senders.find(target); it == senders.end()) {
                // TODO: mandarle status error al speaker
            } else {
                it->second->push(res);
                chat_history.logMessage({speaker, target, content});
            }
        }

    } catch (...) {}
}

void Party::interactWithNPC(const NPCInteractRequest& request) {
    auto npc_it = npcs.find(request.npc);
    if (npc_it == npcs.end()) {
        throw std::invalid_argument("Ese NPC no existe");
    }
    std::set commands = npc_it->second.onClick();

    auto it = senders.find(request.username);
    auto res = std::make_shared<NPCInteractResponse>(npc_it->second.getType(), commands);
    try {
        it->second->push(res);
    } catch (const ClosedQueue&) {}
}

void Party::getChatHistory(const std::string& username) const {
    const auto q = senders.find(username);

    if (q == senders.end()) {
        throw std::invalid_argument("Player Not Found");
    }

    auto history = chat_history.getHistoryFor(username);

    const auto history_res = std::make_shared<OpenChatResponse>(username, std::move(history));

    q->second->push(history_res);
}

void Party::getNPCCatalog(const GetCatalogRequest& request) {
    auto npc_it = npcs.find(request.npc);
    if (npc_it == npcs.end()) {
        throw std::invalid_argument("Ese NPC no existe");
    }
    auto catalog = npc_it->second.getCatalog();
    const auto catalog_res =
            std::make_shared<GetCatalogResponse>(npc_it->second.getType(), catalog);
    auto it = senders.find(request.username);
    try {
        it->second->push(catalog_res);
    } catch (const ClosedQueue&) {}
}

void Party::buyItem(const BuyItemRequest& request) {
    auto npc_it = npcs.find(request.npc);
    if (npc_it == npcs.end()) {
        throw std::invalid_argument("Ese NPC no existe");
    }
    auto it = senders.find(request.username);
    if (it == senders.end()) {
        throw std::invalid_argument("Player Not Found");
    }
    auto& player = game_state.getPlayer(request.username);
    uint16_t new_balance;

    try {
        new_balance = npc_it->second.sellProduct(request.item, player.getGold(), request.amount);
    } catch (const std::exception& e /*TODO excepción adecuada*/) {
        auto fail_res = std::make_shared<StatusResponse>(Opcode::BUY_ITEM, 1, e.what());
        sendToPlayer(fail_res, it->second);
        return;
    }

    player.setGold(new_balance);
    auto success_res =
            std::make_shared<StatusResponse>(Opcode::BUY_ITEM, 0, "Succesful transaction!");
    sendToPlayer(success_res, it->second);
}

void Party::quitParty(const QuitPartyRequest& request) {
    const auto it = senders.find(request.username);
    if (it == senders.end()) {
        return;
    }

    const auto user_queue = it->second;
    senders.erase(it);
    game_state.removePlayer(request.username);

    try {
        user_queue->push(std::make_shared<StatusResponse>(Opcode::QUIT_PARTY, 0,
                                                          "Successfully left the party!"));
    } catch (const ClosedQueue&) {}

    endDayIfAllSleeping();
}

void Party::selectSlot(const SelectSlotRequest& request) {
    if (request.getSlotIndex() >= 9) {
        throw std::invalid_argument("slot out of range");
    }
    auto& player = game_state.getPlayer(request.getUsername());
    player.selected_slot = request.getSlotIndex();
}


void Party::fertilizeEarth(const FertilizeEarthRequest& request) {
    try {
        game_state.fertilize(request);
    } catch (const std::invalid_argument&) {
        return;
    }
    const position_t pos{request.x, request.y};
    broadcast(std::make_shared<NewTileResponse>(pos, TileId::FERTILIZED_EARTH));
}

void Party::plantSeed(const PlantSeedRequest& request) {
    const auto crop = makeCropFromSeed(request.seed);
    if (!crop) {
        return;  // no es una semilla
    }

    try {
        game_state.plant(request, *crop);
    } catch (const std::invalid_argument&) {
        return;
    }

    broadcast(std::make_shared<CropChangeResponse>(request.pos, request.seed, 0));
}

void Party::waterPlant(const WaterPlantRequest& request) {
    try {
        game_state.water(request);
    } catch (const std::invalid_argument&) {
        return;
    }
    broadcast(std::make_shared<NewTileResponse>(request.pos, TileId::WATERED_EARTH));
}

void Party::harvestCrop(const HarvestCropRequest& request) {
    try {
        Player& player = game_state.getPlayer(request.username);
        game_state.harvest(request, player);
    } catch (const std::invalid_argument&) {
        return;
    }
    broadcast(std::make_shared<NewTileResponse>(request.pos, TileId::FERTILIZED_EARTH));
}

std::optional<Crop> Party::makeCropFromSeed(ItemType seed_type) const {
    const auto it = configuration.crops.find(seed_type);
    if (it == configuration.crops.end()) {
        return std::nullopt;
    }
    return Crop(seed_type, configuration.crops, configuration.quality_multipliers);
}


void Party::goToSleep(const std::string& username) {
    game_state.getPlayer(username).setSleeping(true);
    endDayIfAllSleeping();
}

void Party::endDayIfAllSleeping() {
    if (!game_state.allPlayersSleeping()) {
        return;
    }
    // TODO camas
    broadcastDayChanges(game_state.updateDay());
}

void Party::sendToPlayer(const std::shared_ptr<IParseable>& msg, std::shared_ptr<SenderQueue>& q) {
    try {
        q->push(msg);
    } catch (const ClosedQueue&) {}
}

void Party::broadcastDayChanges(const DayChanges& changes) {
    for (const auto& pos: changes.dried) {
        broadcast(std::make_shared<NewTileResponse>(pos, TileId::FERTILIZED_EARTH));
    }
    for (const auto& g: changes.grown) {
        broadcast(std::make_shared<CropChangeResponse>(g.pos, g.seed, g.stage));
    }
}
