#include "market.h"

#include <ranges>
#include <stdexcept>

#include "common/responses/get_catalog_response.h"
#include "common/responses/npc_interact_response.h"
#include "common/responses/status_response.h"
#include "server/constants.h"
#include "server/messages.h"

Market::Market(GameState& game_state, const std::map<NPCType, NPCConfig>& configuration):
        game_state(game_state) {
    for (const auto& type: configuration | std::views::keys) {
        npcs.try_emplace(type, type, configuration);
    }
}

void Market::restore(const std::vector<NPCData>& data) {
    for (const auto& npc_data: data) {
        if (const auto it = npcs.find(npc_data.type); it != npcs.end()) {
            it->second.restoreDailyOffset(npc_data.daily_offset);
        }
    }
}

std::vector<NPCData> Market::getData() const {
    std::vector<NPCData> result;
    result.reserve(npcs.size());
    for (const auto& [type, npc]: npcs) {
        result.push_back({type, static_cast<uint32_t>(npc.getDailyOffset())});
    }
    return result;
}

void Market::advanceDay() {
    for (auto& npc: npcs | std::views::values) {
        npc.advanceDay();
    }
}

const NonPlayableCharacter& Market::findNPC(NPCType type) const {
    const auto it = npcs.find(type);
    if (it == npcs.end()) {
        throw std::invalid_argument(NPC_NOT_FOUND);
    }
    return it->second;
}

std::shared_ptr<IParseable> Market::interact(NPCType type) const {
    const auto& npc = findNPC(type);
    return std::make_shared<NPCInteractResponse>(npc.getType(), npc.onClick());
}

std::shared_ptr<IParseable> Market::getCatalog(NPCType type) const {
    const auto& npc = findNPC(type);
    return std::make_shared<GetCatalogResponse>(npc.getType(), npc.getCatalog());
}

template <typename Request>
std::shared_ptr<IParseable> Market::itemTransaction(const Request& request, Opcode opcode) {
    try {
        process(request);
        return std::make_shared<StatusResponse>(opcode, STATUS_OK, TRANSACTION_SUCCESSFUL);
    } catch (const std::exception& e) {
        return std::make_shared<StatusResponse>(opcode, STATUS_ERROR, e.what());
    }
}

std::shared_ptr<IParseable> Market::itemTransaction(const BuyItemRequest& request) {
    return itemTransaction(request, Opcode::BUY_ITEM);
}

std::shared_ptr<IParseable> Market::itemTransaction(const SellItemRequest& request) {
    return itemTransaction(request, Opcode::SELL_ITEM);
}

void Market::process(const BuyItemRequest& request) const {
    auto& npc = npcs.at(request.npc);
    auto& player = game_state.getPlayer(request.username);

    const item_t bought = npc.itemFor(request.item, request.amount);
    const int balance = npc.sellProduct(request.item, player.getGold(), request.amount,
                                        game_state.days().buyPercent());

    if (bought.category == ItemCategory::Animal) {
        game_state.addAnimals(request.item, request.amount);
    } else {
        player.give(bought);
    }

    player.setGold(static_cast<uint16_t>(balance));
}

void Market::process(const SellItemRequest& request) const {
    if (request.amount == 0) {
        throw std::invalid_argument(INVALID_AMOUNT);
    }

    const auto& npc = npcs.at(request.npc);

    if (!npc.buyProduct(request.item)) {
        throw std::invalid_argument(NPC_DOES_NOT_BUY_ITEM);
    }

    const auto& item = npc.getCatalog().at(request.item);

    if (item.category == ItemCategory::Animal) {
        sellAnimal(request);
    } else {
        sellInventoryItem(request);
    }
}

void Market::sellAnimal(const SellItemRequest& request) const {
    auto& player = game_state.getPlayer(request.username);
    const auto& npc = npcs.at(request.npc);

    const uint32_t price =
            static_cast<uint32_t>(npc.getCatalog().at(request.item).buy_price.value()) *
            request.amount * game_state.days().sellPercent() / PERCENT_SCALE;

    const uint32_t balance = player.getGold() + price;

    if (balance > UINT16_MAX) {
        throw std::overflow_error(GOLD_LIMIT_EXCEEDED);
    }

    game_state.removeAnimals(request.item, request.amount);
    player.setGold(static_cast<uint16_t>(balance));
}

void Market::sellInventoryItem(const SellItemRequest& request) const {
    auto& player = game_state.getPlayer(request.username);
    const auto& npc = npcs.at(request.npc);
    const item_t* item = player.getSlot(request.slot);

    if (!item || item->type != request.item || !item->quantity ||
        *item->quantity < request.amount) {
        throw std::invalid_argument(INVALID_ITEM_OR_AMOUNT);
    }

    const uint32_t unit_price = (item->category == ItemCategory::Crop && item->buy_price) ?
                                        *item->buy_price :
                                        npc.getCatalog().at(request.item).buy_price.value_or(0);
    if (unit_price == 0) {
        throw std::invalid_argument(NPC_DOES_NOT_PAY_ITEM);
    }

    const uint32_t price =
            unit_price * request.amount * game_state.days().sellPercent() / PERCENT_SCALE;
    const uint32_t balance = player.getGold() + price;
    if (balance > UINT16_MAX) {
        throw std::overflow_error(GOLD_LIMIT_EXCEEDED);
    }

    player.sellFrom(request.slot, request.item, request.amount);
    player.setGold(static_cast<uint16_t>(balance));
}
