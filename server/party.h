#ifndef PARTY_H
#define PARTY_H
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../common/character_appearance.h"
#include "../common/libs/queue.h"
#include "../common/libs/thread.h"
#include "common/configuration_structs.h"
#include "common/npc_type.h"
#include "common/queues_types.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/chest_close_request.h"
#include "common/requests/chest_put_request.h"
#include "common/requests/chest_take_request.h"
#include "common/requests/complete_all_bundles_request.h"
#include "common/requests/complete_bundle_request.h"
#include "common/requests/donate_request.h"
#include "common/requests/get_catalog_request.h"
#include "common/requests/gift_answer_request.h"
#include "common/requests/leave_bed_request.h"
#include "common/requests/modify_gold_request.h"
#include "common/requests/move_request.h"
#include "common/requests/npc_interact_request.h"
#include "common/requests/quit_party_request.h"
#include "common/requests/request.h"
#include "common/requests/select_slot_request.h"
#include "common/requests/sell_item_request.h"
#include "common/requests/send_message_request.h"
#include "common/requests/set_energy_request.h"
#include "common/requests/set_hp_request.h"
#include "common/responses/action_response.h"
#include "common/types_temp.h"
#include "entities/npc/npc.h"
#include "farm/crop.h"

#include "action_parser.h"
#include "chatlog.h"
#include "game_state.h"
#include "map.h"
#include "party_store.h"

class PartyVisitor;
class ActionParser;

class Party: public Thread {
private:
    std::unique_ptr<PartyVisitor> party_visitor;
    std::unique_ptr<ActionParser> action_parser;
    std::unordered_map<std::string, std::shared_ptr<SenderQueue>> senders;
    std::shared_ptr<RecvQueue> recv_queue;
    std::vector<std::shared_ptr<SenderQueue>> pending_kick_notices;
    std::unordered_map<std::string, std::shared_ptr<SenderQueue>> to_kick;
    void kickForFullQueue(const std::string& username);
    // bool is_collective(uint8_t opcode);
    GameConfig configuration;
    editor::Catalog catalog;
    GameState game_state;
    std::unordered_map<std::string, Movement> movements;
    void stepMovement(const std::string& username, Movement& movement, int64_t current_time);
    PartyStore party_store;
    std::string code;
    void saveState();
    std::unordered_map<NPCType, NonPlayableCharacter> npcs;

    // regalo ofrecido que espera que el receptor lo acepte o lo rechace
    struct GiftOffer {
        std::string from;
        uint8_t slot;
        item_t item;
    };
    // receptor -> oferta. Cada jugador puede tener una sola oferta pendiente a la vez
    std::unordered_map<std::string, GiftOffer> pending_gifts;

    Chatlog chat_history;
    void sleep_and_calc_next_it(int64_t& t1, int64_t& tick);
    int64_t now();
    std::mutex mtx;
    bool closed = false;

    std::optional<Crop> makeCropFromSeed(ItemType seed_type) const;
    bool canAct(const std::string& username);
    void broadcastDayChanges(const DayChanges& changes);
    // avisa a todos una sola vez, cuando se completa el ultimo set
    void announceIfFinished();
    bool finish_announced = false;

    void sendToPlayer(const std::shared_ptr<IParseable>& msg, const std::string& username);
    static std::vector<map_t> loadMaps(const editor::Catalog& catalog, const std::string& map_id);

public:
    Party(std::shared_ptr<RecvQueue> recv_queue, std::shared_ptr<SenderQueue> starter_player_queue,
          const std::string& player_name, const std::string& party_code,
          const std::string& party_name,
          const std::unordered_map<std::string, CharacterAppearance>& appearances,
          const std::string& map_id);

    std::shared_ptr<RecvQueue> connect(
            const std::string& username, const std::shared_ptr<SenderQueue>& user_queue,
            const std::string& party_name,
            const std::unordered_map<std::string, CharacterAppearance>& appearances);
    // cuantos jugadores estan conectados ahora, sin contar a username (por si se reconecta)
    size_t connectedPlayersExcept(const std::string& username);
    void sendMaps(const std::string& player);
    // si el jugador esta en una habitacion del community center le manda el progreso de su bundle
    void sendBundleInfo(const std::string& username);
    // reenvia el progreso a todos los que esten en una habitacion (despues de donar o de un cheat)
    void refreshBundleInfo();
    void move(const MoveRequest& move_req);
    void selectSlot(const SelectSlotRequest& request);
    bool hasConnection(const std::string& username, const std::shared_ptr<SenderQueue>& queue);
    void removePlayer(const std::string& username);
    void quitParty(const QuitPartyRequest& request);
    void sendFarmSnapshot(const std::string& username);
    void sendMessage(const SendMessageRequest& message);
    void getChatHistory(const std::string& username);
    void interactWithNPC(const NPCInteractRequest& request);
    void getNPCCatalog(const GetCatalogRequest& request);
    void sellItem(const SellItemRequest& request);
    void buyItem(const BuyItemRequest& request);
    void useItem(const UseRequest& request);
    void fertilizeEarth(const std::string& username, const position_t& pos);
    void plantSeed(const std::string& username, const position_t& pos);
    void waterPlant(const std::string& username, const position_t& pos);
    void harvestCrop(const std::string& username, const position_t& pos);
    void milkCow(const std::string& username, const position_t& pos);
    void processBuy(const BuyItemRequest& request);
    void processSell(const SellItemRequest& request);
    void sellAnimal(const SellItemRequest& request);
    void sellInventoryItem(const SellItemRequest& request);
    void modifyGold(const ModifyGoldRequest& request);
    void setHP(const SetHPRequest& request);
    void setEnergy(const SetEnergyRequest& request);
    void donate(const DonateRequest& request);
    void fillBundle(const CompleteBundleRequest& request);
    void fillBundles(const CompleteAllBundlesRequest& request);
    void attackEnemy(const std::string& username, const position_t& pos);
    void mineOre(const std::string& username, const position_t& pos);
    void placeDecoration(const std::string& username, const position_t& pos);
    void removeDecoration(const std::string& username, const position_t& pos);
    void openChest(const std::string& username, const position_t& pos);
    void putInChest(const ChestPutRequest& request);
    void takeFromChest(const ChestTakeRequest& request);
    void closeChest(const ChestCloseRequest& request);

    void stop() override;
    ~Party() override;
    void processPendingKicks();
    void run() override;
    void goToBed(const std::string& username);
    void offerGift(const std::string& username, const position_t& pos);
    void answerGift(const GiftAnswerRequest& request);
    void cancelGiftsOf(const std::string& username);
    void sleepPlayer(const SleepRequest& req);
    void leaveBed(const LeaveBedRequest& req);

    Party(const Party&) = delete;
    Party& operator=(const Party&) = delete;

    Party(Party&& other) = delete;
    Party& operator=(Party&& other) = delete;


    template <typename Response>
    void broadcast(const std::shared_ptr<Response>& res) {
        for (auto& [username, sender_queue]: senders) {
            sendToPlayer(res, username);
        }
    }
};

#endif
