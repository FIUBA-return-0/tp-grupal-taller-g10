#ifndef MARKET_H
#define MARKET_H

#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

#include "common/opcodes.h"
#include "common/requests/buy_item_request.h"
#include "common/requests/sell_item_request.h"
#include "entities/npc/npc.h"

#include "game_state.h"
#include "persistence_structs.h"

class Market {
public:
    Market(const Market&) = delete;
    Market& operator=(const Market&) = delete;
    Market(GameState& game_state, const std::map<NPCType, NPCConfig>& configuration);

    void restore(const std::vector<NPCData>& data);
    [[nodiscard]] std::vector<NPCData> getData() const;
    void advanceDay();

    [[nodiscard]] std::shared_ptr<IParseable> interact(NPCType type) const;
    [[nodiscard]] std::shared_ptr<IParseable> getCatalog(NPCType type) const;
    std::shared_ptr<IParseable> itemTransaction(const BuyItemRequest& request);
    std::shared_ptr<IParseable> itemTransaction(const SellItemRequest& request);

private:
    GameState& game_state;
    std::unordered_map<NPCType, NonPlayableCharacter> npcs;

    [[nodiscard]] const NonPlayableCharacter& findNPC(NPCType type) const;

    template <typename Request>
    std::shared_ptr<IParseable> itemTransaction(const Request& request, Opcode opcode);

    void process(const BuyItemRequest& request) const;
    void process(const SellItemRequest& request) const;
    void sellAnimal(const SellItemRequest& request) const;
    void sellInventoryItem(const SellItemRequest& request) const;
};

#endif
