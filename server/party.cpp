#include "party.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>

#include <sys/socket.h>
#include <unistd.h>

#include "common/inventory_rules.h"
#include "common/receiver.h"
#include "common/requests/complete_bundle_request.h"
#include "common/requests/leave_bed_request.h"
#include "common/requests/move_request.h"
#include "common/requests/request.h"
#include "common/requests/sleep_request.h"
#include "common/requests/use_request.h"
#include "common/responses/bundle_info_response.h"
#include "common/responses/chest_content_response.h"
#include "common/responses/crop_change_response.h"
#include "common/responses/empty_crop_response.h"
#include "common/responses/finish_game_response.h"
#include "common/responses/game_state_response.h"
#include "common/responses/get_catalog_response.h"
#include "common/responses/get_map_response.h"
#include "common/responses/gift_offer_response.h"
#include "common/responses/kick_response.h"
#include "common/responses/leave_bundle_room_response.h"
#include "common/responses/move_response.h"
#include "common/responses/new_tile_response.h"
#include "common/responses/npc_interact_response.h"
#include "common/responses/open_chat_response.h"
#include "common/responses/party_response.h"
#include "common/responses/player_status_response.h"
#include "common/responses/receive_message_response.h"
#include "common/responses/status_response.h"
#include "utils/configuration.h"
#include "visitors/party_visitor.h"

#include "json_parser.h"

// TODO pasar a constante
constexpr int64_t FRAMERATE = 1000000 / 60;
constexpr int64_t MOVE_INTERVAL_US = 150'000;
using std::chrono::duration_cast;
using std::chrono::microseconds;
using std::chrono::steady_clock;


Party::Party(std::shared_ptr<RecvQueue> recv_queue,
             std::shared_ptr<SenderQueue> starter_player_queue, const std::string& player_name,
             const std::string& party_code, const std::string& party_name,
             const std::unordered_map<std::string, CharacterAppearance>& appearances,
             const std::string& map_id):
        party_visitor(std::make_unique<PartyVisitor>(*this)),
        action_parser(std::make_unique<ActionParser>(*this)),
        recv_queue(std::move(recv_queue)),
        configuration(Configuration::getInstance()->getGameConfig()),
        catalog(editor::Catalog()),
        game_state(TimeOfDay::speedFor(configuration.day_velocity), configuration, catalog,
                   loadMaps(catalog, map_id)),
        party_store(party_code, "./parties"),
        code(party_code) {

    for (auto& [type, config]: configuration.npcs) {
        npcs.try_emplace(type, NonPlayableCharacter(type, configuration.npcs));
    }

    if (const auto saved = party_store.load()) {
        game_state.restoreState(*saved);
        for (const auto& npc_data: saved->npcs) {
            if (const auto it = npcs.find(npc_data.type); it != npcs.end()) {
                it->second.restoreDailyOffset(npc_data.daily_offset);
            }
        }
        // si la partida guardada ya estaba terminada, el fin ya se anuncio cuando se completo
        finish_announced = game_state.isGameFinished();
    }

    connect(player_name, starter_player_queue, party_name, appearances);
}

void Party::saveState() {
    PartyData data = game_state.data();
    for (const auto& [type, npc]: npcs) {
        data.npcs.push_back({type, static_cast<uint32_t>(npc.getDailyOffset())});
    }
    party_store.save(data);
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

int64_t Party::now() {
    return std::chrono::duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}
std::optional<Crop> Party::makeCropFromSeed(ItemType seed_type) const {
    const auto it = configuration.crops.find(seed_type);
    if (it == configuration.crops.end()) {
        return std::nullopt;
    }
    return Crop(seed_type, configuration.crops, configuration.quality_multipliers);
}

// desmayado, acostado o dormido no se puede jugar: de la cama solo se sale con ok o cancelar
bool Party::canAct(const std::string& username) {
    return game_state.getPlayer(username).getState() == PlayerState::ALIVE;
}

void Party::broadcastDayChanges(const DayChanges& changes) {
    for (const auto& pos: changes.dried) {
        broadcast(std::make_shared<NewTileResponse>(pos, "fertilized_earth"));
    }
    for (const auto& g: changes.grown) {
        broadcast(std::make_shared<CropChangeResponse>(g.pos, g.seed, g.stage));
    }
}

void Party::announceIfFinished() {
    if (finish_announced || !game_state.isGameFinished()) {
        return;
    }
    finish_announced = true;
    broadcast(std::make_shared<FinishGameResponse>());
}

void Party::sendToPlayer(const std::shared_ptr<IParseable>& msg, const std::string& username) {
    auto q = senders.find(username);
    if (q == senders.end()) {
        throw std::invalid_argument("Player not found");
    }
    try {
        if (!q->second->try_push(msg))
            to_kick.insert_or_assign(username, q->second);
    } catch (const ClosedQueue&) {
        to_kick.insert_or_assign(username, q->second);
    }
}

std::vector<map_t> Party::loadMaps(const editor::Catalog& catalog, const std::string& map_id) {
    return JsonParser(catalog).parseWorld("./maps/available/" + map_id + ".json").scenarios;
}


std::shared_ptr<RecvQueue> Party::connect(
        const std::string& username, const std::shared_ptr<SenderQueue>& user_queue,
        const std::string& party_name,
        const std::unordered_map<std::string, CharacterAppearance>& appearances) {
    std::lock_guard<std::mutex> guard(mtx);

    if (closed) {
        return nullptr;
    }

    const auto mine = appearances.find(username);
    for (const auto& [name, queue]: senders) {
        if (name == username) {
            continue;
        }
        if (const auto other = appearances.find(name); other != appearances.end()) {
            user_queue->push(std::make_shared<PartyResponse>(name, party_name, Opcode::NEW_PLAYER,
                                                             other->second, code));
        }
        if (mine != appearances.end()) {
            queue->push(std::make_shared<PartyResponse>(username, party_name, Opcode::NEW_PLAYER,
                                                        mine->second, code));
        }
    }

    const auto [it, inserted] = senders.insert_or_assign(username, user_queue);
    if (inserted) {
        const bool restored = game_state.addPlayer(username);

        if (!restored) {
            game_state.getPlayer(username).fillHotbar(configuration.initial_kit);
        }
    }
    sendMaps(username);
    sendFarmSnapshot(username);
    sendBundleInfo(username);
    return recv_queue;
}

size_t Party::connectedPlayersExcept(const std::string& username) {
    std::lock_guard<std::mutex> guard(mtx);
    if (closed) {
        return 0;
    }
    return senders.size() - (senders.contains(username) ? 1 : 0);
}

void Party::sendBundleInfo(const std::string& username) {
    const auto& map_name = game_state.getPlayer(username).getMap()->getName();
    if (const auto bundle = game_state.bundleInfoFor(map_name)) {
        sendToPlayer(std::make_shared<BundleInfoResponse>(map_name, *bundle), username);
    }
}

void Party::refreshBundleInfo() {
    for (const auto& username: senders | std::views::keys) {
        sendBundleInfo(username);
    }
}

void Party::sendMaps(const std::string& player) {
    auto all_maps = game_state.getAllMaps();
    for (const auto& map: all_maps) {
        auto res = std::make_shared<GetMapResponse>(map);
        sendToPlayer(res, player);
    }
}


void Party::move(const MoveRequest& move_req) {
    const auto& username = move_req.getUsername();
    const position_t direction{move_req.offsetX(), move_req.offsetY()};

    if (!senders.contains(username) || std::abs(direction.x) > 1 || std::abs(direction.y) > 1) {
        return;
    }

    auto& movement = movements[username];
    movement.direction = direction;
    stepMovement(username, movement, now());
}

void Party::stepMovement(const std::string& username, Movement& movement, int64_t current_time) {
    if (movement.direction == position_t{0, 0}) {
        return;
    }
    const auto& player = game_state.getPlayer(username);
    if (player.getState() != PlayerState::ALIVE) {
        movement.direction = {0, 0};
        return;
    }
    if (current_time < movement.next_step_at) {
        return;
    }

    movement.next_step_at = current_time + MOVE_INTERVAL_US;
    const Map* previous_map = player.getMap();
    try {
        game_state.move(MoveRequest(username, movement.direction.x, movement.direction.y));
    } catch (const std::exception& e) {
        movement.direction = {0, 0};
    }
    // cppcheck-suppress knownConditionTrueFalse
    if (player.getMap() != previous_map) {
        const auto& previous_name = previous_map->getName();
        if (CommunityCenter::bundleForRoom(previous_name)) {
            sendToPlayer(std::make_shared<LeaveBundleRoomResponse>(previous_name), username);
        }
        sendBundleInfo(username);
    }
    if (player.getState() != PlayerState::ALIVE) {
        movement.direction = {0, 0};
    }
}

void Party::selectSlot(const SelectSlotRequest& request) {
    if (!canAct(request.getUsername())) {
        return;
    }
    if (request.getSlotIndex() >= INVENTORY_SLOTS) {
        throw std::invalid_argument("slot out of range");
    }
    auto& player = game_state.getPlayer(request.getUsername());
    player.selected_slot = request.getSlotIndex();
}


bool Party::hasConnection(const std::string& username, const std::shared_ptr<SenderQueue>& queue) {
    std::lock_guard<std::mutex> guard(mtx);

    const auto it = senders.find(username);
    return !closed && it != senders.end() && it->second == queue;
}

void Party::removePlayer(const std::string& username) {
    senders.erase(username);
    movements.erase(username);
    game_state.removePlayer(username);
    cancelGiftsOf(username);
}

void Party::quitParty(const QuitPartyRequest& request) {
    const auto it = senders.find(request.username);
    if (it == senders.end()) {
        return;
    }

    const auto user_queue = it->second;
    removePlayer(request.username);

    try {
        user_queue->push(std::make_shared<StatusResponse>(Opcode::QUIT_PARTY, 0,
                                                          "Successfully left the party!"));
    } catch (const ClosedQueue&) {}
}

void Party::sendFarmSnapshot(const std::string& username) {
    for (const auto& [pos, tile]: game_state.getSoilState()) {
        sendToPlayer(std::make_shared<NewTileResponse>(pos, tile), username);
    }
    for (const auto& crop: game_state.getCropsInfo()) {
        sendToPlayer(std::make_shared<CropChangeResponse>(crop.pos, crop.seed, crop.stage),
                     username);
    }
}

void Party::sendMessage(const SendMessageRequest& message) {
    const std::string& sender = message.sender;
    const std::string& receiver = message.receiver;
    const auto res = std::make_shared<ReceiveMessageResponse>(sender, message.content, receiver);

    try {
        // publico -> le llega a todos los conectados
        if (receiver.empty()) {
            for (const auto& p_queue: senders | std::views::values) {
                p_queue->push(res);
            }
            chat_history.logMessage({sender, receiver, message.content});
            return;
        }

        // privado -> solo le llega al destinatario si esta conectado
        const auto sender_it = senders.find(sender);
        const auto receiver_it = senders.find(receiver);

        if (receiver_it == senders.end()) {
            if (sender_it != senders.end())
                sender_it->second->push(std::make_shared<ReceiveMessageResponse>(
                        "", receiver + " is not connected"));
            return;
        }

        receiver_it->second->push(res);

        if (sender_it != senders.end() && receiver != sender)
            sender_it->second->push(res);

        chat_history.logMessage({sender, receiver, message.content});

    } catch (...) {}
}

void Party::kickForFullQueue(const std::string& username) {
    pending_kick_notices.push_back(senders.at(username));
    removePlayer(username);
}

void Party::getChatHistory(const std::string& username) {
    const auto q = senders.find(username);
    if (q == senders.end()) {
        return;
    }

    auto history = chat_history.getHistoryFor(username);
    const auto response = std::make_shared<OpenChatResponse>(username, std::move(history));

    try {
        if (!q->second->try_push(response)) {
            kickForFullQueue(username);
        }
    } catch (const ClosedQueue&) {
        removePlayer(username);
    }
}

void Party::interactWithNPC(const NPCInteractRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    auto npc_it = npcs.find(request.npc);
    if (npc_it == npcs.end()) {
        throw std::invalid_argument("This NPC does not exist");
    }
    std::set commands = npc_it->second.onClick();

    auto it = senders.find(request.username);
    auto res = std::make_shared<NPCInteractResponse>(npc_it->second.getType(), commands);
    try {
        it->second->push(res);
    } catch (const ClosedQueue&) {}
}


void Party::getNPCCatalog(const GetCatalogRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    auto npc_it = npcs.find(request.npc);
    if (npc_it == npcs.end()) {
        throw std::invalid_argument("This NPC does not exist");
    }
    auto npc_catalog = npc_it->second.getCatalog();
    const auto catalog_res =
            std::make_shared<GetCatalogResponse>(npc_it->second.getType(), npc_catalog);
    auto it = senders.find(request.username);
    try {
        it->second->push(catalog_res);
    } catch (const ClosedQueue&) {}
}

void Party::sellItem(const SellItemRequest& request) {
    if (!canAct(request.username)) {
        return;
    }

    try {
        processSell(request);
        sendToPlayer(
                std::make_shared<StatusResponse>(Opcode::SELL_ITEM, 0, "Successful transaction!"),
                request.username);
    } catch (const std::exception& e) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::SELL_ITEM, 1, e.what()),
                     request.username);
    }
}

void Party::buyItem(const BuyItemRequest& request) {
    if (!canAct(request.username)) {
        return;
    }

    try {
        processBuy(request);
        sendToPlayer(
                std::make_shared<StatusResponse>(Opcode::BUY_ITEM, 0, "Successful transaction!"),
                request.username);
    } catch (const std::exception& e) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::BUY_ITEM, 1, e.what()),
                     request.username);
    }
}

void Party::useItem(const UseRequest& request) {
    if (!canAct(request.username)) {
        return;
    }

    const ActionType action =
            game_state.resolveAction(request.username, request.pos, request.button);
    if (action == ActionType::NONE) {
        return;
    }

    try {
        action_parser->dispatch(action, request);
    } catch (const std::invalid_argument&) {
        return;
    }
    broadcast(std::make_shared<ActionResponse>(request.username, action, request.pos));
}

void Party::fertilizeEarth(const std::string& username, const position_t& pos) {
    game_state.fertilize(username, pos);
    broadcast(std::make_shared<NewTileResponse>(pos, "fertilized_earth"));
}

void Party::plantSeed(const std::string& username, const position_t& pos) {
    const ItemType seed = game_state.heldItemType(username);
    const auto crop = makeCropFromSeed(seed);
    if (!crop) {
        throw std::invalid_argument("not a seed");
    }
    game_state.plant(username, pos, *crop);
    broadcast(std::make_shared<CropChangeResponse>(pos, seed, 0));
}

void Party::waterPlant(const std::string& username, const position_t& pos) {
    game_state.water(username, pos);
    broadcast(std::make_shared<NewTileResponse>(pos, "watered_earth"));
}

void Party::harvestCrop(const std::string& username, const position_t& pos) {
    game_state.harvest(username, pos);
    broadcast(std::make_shared<EmptyCropResponse>(pos, "fertilized_earth"));
}

void Party::milkCow(const std::string& username, const position_t& pos) {
    game_state.milkCow(username, pos);
}

void Party::processBuy(const BuyItemRequest& request) {
    auto& npc = npcs.at(request.npc);
    auto& player = game_state.getPlayer(request.username);

    const item_t bought = npc.itemFor(request.item, request.amount);
    const int balance = npc.sellProduct(request.item, player.getGold(), request.amount,
                                        game_state.buyPercent());

    if (bought.category == ItemCategory::Animal) {
        game_state.addAnimals(request.item, request.amount);
    } else {
        player.give(bought);
    }

    player.setGold(static_cast<uint16_t>(balance));
}

void Party::processSell(const SellItemRequest& request) {
    if (request.amount == 0) {
        throw std::invalid_argument("Invalid amount");
    }

    const auto& npc = npcs.at(request.npc);

    if (!npc.buyProduct(request.item)) {
        throw std::invalid_argument("NPC doesn't buy this item");
    }

    const auto& item = npc.getCatalog().at(request.item);

    if (item.category == ItemCategory::Animal) {
        sellAnimal(request);
    } else {
        sellInventoryItem(request);
    }
}

void Party::sellAnimal(const SellItemRequest& request) {
    auto& player = game_state.getPlayer(request.username);
    const auto& npc = npcs.at(request.npc);

    const uint32_t price =
            static_cast<uint32_t>(npc.getCatalog().at(request.item).buy_price.value()) *
            request.amount * game_state.sellPercent() / 100;

    const uint32_t balance = player.getGold() + price;

    if (balance > UINT16_MAX) {
        throw std::overflow_error("Gold limit exceeded");
    }

    game_state.removeAnimals(request.item, request.amount);
    player.setGold(static_cast<uint16_t>(balance));
}

void Party::sellInventoryItem(const SellItemRequest& request) {
    auto& player = game_state.getPlayer(request.username);
    const auto& npc = npcs.at(request.npc);
    const item_t* item = player.getSlot(request.slot);

    if (!item || item->type != request.item || !item->quantity ||
        *item->quantity < request.amount) {
        throw std::invalid_argument("Invalid item or amount");
    }

    const uint32_t unit_price = (item->category == ItemCategory::Crop && item->buy_price) ?
                                        *item->buy_price :
                                        npc.getCatalog().at(request.item).buy_price.value_or(0);
    if (unit_price == 0) {
        throw std::invalid_argument("NPC doesn't pay for this item");
    }

    const uint32_t price = unit_price * request.amount * game_state.sellPercent() / 100;
    const uint32_t balance = player.getGold() + price;
    if (balance > UINT16_MAX) {
        throw std::overflow_error("Gold limit exceeded");
    }

    player.sellFrom(request.slot, request.item, request.amount);
    player.setGold(static_cast<uint16_t>(balance));
}

void Party::modifyGold(const ModifyGoldRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    auto& player = game_state.getPlayer(request.username);
    const int32_t new_gold = static_cast<int32_t>(player.getGold()) + request.additional_gold;
    if (new_gold < 0 || new_gold > UINT16_MAX) {
        sendToPlayer(
                std::make_shared<StatusResponse>(Opcode::MODIFY_GOLD, 1, "Invalid gold amount"),
                request.username);
        return;
    }
    player.setGold(static_cast<uint16_t>(new_gold));
    sendToPlayer(std::make_shared<StatusResponse>(Opcode::MODIFY_GOLD, 0, "Gold updated!"),
                 request.username);
}

void Party::setHP(const SetHPRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    auto& player = game_state.getPlayer(request.username);
    if (request.new_hp < 0) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::SET_HP, 1, "Invalid HP value"),
                     request.username);
        return;
    }
    player.setHP(static_cast<uint16_t>(request.new_hp));
    sendToPlayer(std::make_shared<StatusResponse>(Opcode::SET_HP, 0, "HP updated!"),
                 request.username);
}

void Party::setEnergy(const SetEnergyRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    auto& player = game_state.getPlayer(request.username);
    if (request.new_energy < 0) {
        sendToPlayer(
                std::make_shared<StatusResponse>(Opcode::SET_ENERGY, 1, "Invalid energy value"),
                request.username);
        return;
    }
    player.setEnergy(static_cast<uint16_t>(request.new_energy));
    sendToPlayer(std::make_shared<StatusResponse>(Opcode::SET_ENERGY, 0, "Energy updated!"),
                 request.username);
}

void Party::donate(const DonateRequest& request) {
    if (!canAct(request.username)) {
        return;
    }

    try {
        game_state.donateBundle(request.username, request.bundle);
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::DONATE, 0, "Donation received!"),
                     request.username);
        announceIfFinished();
    } catch (const std::exception& e) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::DONATE, 1, e.what()),
                     request.username);
    }
}

void Party::stop() {
    Thread::stop();
    std::lock_guard<std::mutex> guard(mtx);
    closed = true;
}
void Party::fillBundle(const CompleteBundleRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    game_state.fillBundle(request.bundle_type);
    announceIfFinished();
}

void Party::fillBundles(const CompleteAllBundlesRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    game_state.fillBundles();
    announceIfFinished();
}

void Party::attackEnemy(const std::string& username, const position_t& pos) {
    game_state.attack(username, pos);
}

void Party::mineOre(const std::string& username, const position_t& pos) {
    game_state.mine(username, pos);
}

Party::~Party() = default;

void Party::processPendingKicks() {
    std::erase_if(pending_kick_notices, [](const auto& queue) {
        try {
            return queue->try_push(std::make_shared<KickResponse>());
        } catch (const ClosedQueue&) {
            return true;
        }
    });
}

// todo poner el trycatch
void Party::run() {
    auto t1 = now();
    int64_t tick = 0;
    while (should_keep_running()) {
        {
            std::lock_guard<std::mutex> guard(mtx);

            auto kick = std::move(to_kick);
            to_kick.clear();

            for (const auto& [username, queue]: kick) {
                const auto it = senders.find(username);
                if (it != senders.end() && it->second == queue) {
                    kickForFullQueue(username);
                }
            }

            processPendingKicks();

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

            if (senders.empty() && pending_kick_notices.empty()) {
                closed = true;
                break;
            }

            const auto current_time = now();
            for (auto& [username, movement]: movements) {
                stepMovement(username, movement, current_time);
            }

            for (auto it = senders.begin(); it != senders.end();) {
                const auto current = it++;
                const std::string username = current->first;

                auto player_status = game_state.getPlayer(username).getCurrentStatus();
                const auto current_state = game_state.getGameState(username);
                try {
                    if (!current->second->try_push(current_state) ||
                        !current->second->try_push(player_status)) {
                        to_kick.insert_or_assign(username, current->second);
                    }
                } catch (const ClosedQueue&) {
                    to_kick.insert_or_assign(username, current->second);
                }
            }

            const DayChanges changes = game_state.update();
            broadcastDayChanges(changes);

            if (game_state.consumeBundleChanges()) {
                refreshBundleInfo();
                announceIfFinished();
            }

            if (changes.new_day) {
                for (auto& npc: npcs | std::views::values) {
                    npc.advanceDay();
                }
                saveState();
            }
        }
        sleep_and_calc_next_it(t1, tick);
    }
}

void Party::placeDecoration(const std::string& username, const position_t& pos) {
    game_state.placeDecoration(username, pos);
}

void Party::removeDecoration(const std::string& username, const position_t& pos) {
    game_state.removeDecoration(username, pos);
}

void Party::openChest(const std::string& username, const position_t& pos) {
    const Chest& chest = game_state.openChest(username, pos);

    const auto it = senders.find(username);
    if (it == senders.end())
        return;
    sendToPlayer(std::make_shared<ChestContentResponse>(chest.getItems()), username);
}

void Party::putInChest(const ChestPutRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    try {
        Chest& chest = game_state.getOpenChest(request.username);
        chest.putItem(game_state.getPlayer(request.username), request.slot);
        sendToPlayer(std::make_shared<ChestContentResponse>(chest.getItems()), request.username);
    } catch (const std::exception& e) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::CHEST_PUT, 1, e.what()),
                     request.username);
    }
}

void Party::takeFromChest(const ChestTakeRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    try {
        Chest& chest = game_state.getOpenChest(request.username);
        chest.getItem(game_state.getPlayer(request.username), request.index);
        sendToPlayer(std::make_shared<ChestContentResponse>(chest.getItems()), request.username);
    } catch (const std::exception& e) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::CHEST_TAKE, 1, e.what()),
                     request.username);
    }
}

void Party::closeChest(const ChestCloseRequest& request) {
    if (!canAct(request.username)) {
        return;
    }
    game_state.closeChest(request.username);
}

// se dispara con el click derecho sobre una cama (UseRequest). Si falla, avisa con el
// StatusResponse y tira invalid_argument para que no se haga el broadcast de la accion
void Party::goToBed(const std::string& username) {
    auto& player = game_state.getPlayer(username);
    std::string error;
    if (player.getState() != PlayerState::ALIVE) {
        error = "Cannot go to bed right now";
    } else if (!game_state.isNextToOwnBed(username)) {
        error = "You can only sleep in your own bed";
    }

    if (!error.empty()) {
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::GO_TO_BED, 1, error), username);
        throw std::invalid_argument(error);
    }

    player.setState(PlayerState::IN_BED);
    sendToPlayer(std::make_shared<StatusResponse>(Opcode::GO_TO_BED, 0, ""), username);
}

// click derecho sobre otro jugador con un objeto regalable seleccionado: queda la oferta pendiente
// hasta que el receptor la acepte o la rechace. Se guarda el slot y una copia del item para
// revalidar al aceptar, porque mientras tanto el que regala puede haberlo usado o movido
void Party::offerGift(const std::string& username, const position_t& pos) {
    const auto receiver = game_state.otherPlayerAt(username, pos);
    auto& giver = game_state.getPlayer(username);
    const item_t* held = giver.getSelected();
    if (!receiver || !held || !GameState::isGiftable(*held)) {
        throw std::invalid_argument("nothing to gift");
    }
    if (pending_gifts.contains(*receiver)) {
        const std::string error = *receiver + " already has a pending gift";
        sendToPlayer(std::make_shared<StatusResponse>(Opcode::GIFT, 1, error), username);
        throw std::invalid_argument(error);
    }
    pending_gifts.insert_or_assign(*receiver, GiftOffer{username, giver.selected_slot, *held});
    sendToPlayer(std::make_shared<GiftOfferResponse>(username, *held), *receiver);
    sendToPlayer(std::make_shared<StatusResponse>(Opcode::GIFT, 0, "Gift offered to " + *receiver),
                 username);
}


void Party::answerGift(const GiftAnswerRequest& request) {
    // el que regala puede haberse ido de la partida mientras tanto
    const auto notify = [this](const std::string& username, const uint8_t status,
                               const std::string& message) {
        if (senders.contains(username)) {
            sendToPlayer(std::make_shared<StatusResponse>(Opcode::GIFT, status, message), username);
        }
    };
    const auto& receiver = request.username;
    const auto offer_it = pending_gifts.find(receiver);
    if (offer_it == pending_gifts.end()) {
        notify(receiver, 1, "You have no pending gift");
        return;
    }
    const GiftOffer offer = offer_it->second;
    pending_gifts.erase(offer_it);

    if (!request.accepted) {
        notify(receiver, 0, "Gift rejected");
        notify(offer.from, 0, receiver + " rejected your gift");
        return;
    }

    try {
        if (!senders.contains(offer.from)) {
            throw std::invalid_argument(offer.from + " is no longer in the game");
        }
        game_state.transferGift(offer.from, receiver, offer.slot, offer.item);
    } catch (const std::invalid_argument& e) {
        notify(receiver, 1, e.what());
        notify(offer.from, 1, e.what());
        return;
    }
    notify(receiver, 0, "Gift accepted");
    notify(offer.from, 0, receiver + " accepted your gift");
}

// se llama cuando username ya salio de la partida: se borran las ofertas en las que participaba y
// se avisa al otro jugador con status 1 para que el cliente cierre lo que estuviera mostrando
void Party::cancelGiftsOf(const std::string& username) {
    const auto notify = [this](const std::string& player, const std::string& message) {
        if (senders.contains(player)) {
            sendToPlayer(std::make_shared<StatusResponse>(Opcode::GIFT, 1, message), player);
        }
    };
    // la oferta que tenia como receptor
    if (const auto received = pending_gifts.find(username); received != pending_gifts.end()) {
        notify(received->second.from, username + " left, the gift was cancelled");
        pending_gifts.erase(received);
    }
    // las que habia hecho como emisor (pudo haberle ofrecido algo a varios)
    std::erase_if(pending_gifts, [&](const auto& entry) {
        const auto& [receiver, offer] = entry;
        if (offer.from != username) {
            return false;
        }
        notify(receiver, username + "'s gift was cancelled");
        return true;
    });
}

// boton de cancelar de la pantalla de dormir: se levanta de la cama sin dormir
void Party::leaveBed(const LeaveBedRequest& req) {
    auto& player = game_state.getPlayer(req.username);
    std::shared_ptr<StatusResponse> res;
    if (!player.isInBed()) {
        res = std::make_shared<StatusResponse>(LEAVE_BED, 1, "You are not in bed");
    } else {
        player.setState(PlayerState::ALIVE);
        res = std::make_shared<StatusResponse>(LEAVE_BED, 0, "");
    }
    sendToPlayer(res, req.username);
}

void Party::sleepPlayer(const SleepRequest& req) {
    auto& p = game_state.getPlayer(req.username);
    std::shared_ptr<StatusResponse> res;
    if (!p.isInBed()) {
        res = std::make_shared<StatusResponse>(SLEEP, 1, "Can only sleep in bed");
    } else {
        p.setState(PlayerState::ASLEEP);
        res = std::make_shared<StatusResponse>(SLEEP, 0, "");
    }

    try {
        sendToPlayer(res, req.username);
    } catch (const ClosedQueue&) {}
}
