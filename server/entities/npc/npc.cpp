
#include "npc.h"

#include <algorithm>
#include <stdexcept>

#include "server/constants.h"
#include "server/messages.h"

NonPlayableCharacter::NonPlayableCharacter(const NPCType type,
                                           const std::map<NPCType, NPCConfig>& npcs):
        type(type), attributes(NPCAttributes::attributesOf(type, npcs)), daily_offset(0) {

    updateCatalog();
}

NPCType NonPlayableCharacter::getType() const { return type; }

const std::string& NonPlayableCharacter::getName() const { return attributes.name; }

const std::unordered_map<ItemType, item_t>& NonPlayableCharacter::getCatalog() const {
    return active_catalog.getItems();
}

int NonPlayableCharacter::sellProduct(const ItemType& product, const uint16_t balance,
                                      const uint8_t amount, const uint8_t price_percent) const {

    if (!hasCommand(NPC_SELL_COMMAND)) {
        throw std::runtime_error(attributes.name + DOES_NOT_SELL_ITEMS);
    }

    if (amount == 0) {
        throw std::invalid_argument(QUANTITY_MUST_BE_POSITIVE);
    }

    if (!active_catalog.sells(product)) {
        throw std::runtime_error(attributes.name + DOES_NOT_SELL_THIS_ITEM);
    }

    int price = attributes.catalog.sellPriceOf(product) * amount * price_percent / PERCENT_SCALE;

    if (balance < price) {
        throw std::runtime_error(NOT_ENOUGH_MONEY);
    }

    return balance - price;
}

bool NonPlayableCharacter::buyProduct(const ItemType& product) const {

    if (!hasCommand(NPC_BUY_COMMAND)) {
        return false;
    }

    return active_catalog.buys(product);
}

item_t NonPlayableCharacter::itemFor(const ItemType type, const uint16_t amount) const {

    if (amount == 0) {
        throw std::invalid_argument(QUANTITY_MUST_BE_POSITIVE);
    }

    if (!active_catalog.sells(type)) {
        throw std::invalid_argument(attributes.name + DOES_NOT_SELL_THIS_ITEM);
    }

    const auto& items = getCatalog();
    const auto it = items.find(type);

    item_t result = it->second;

    result.quantity = amount;
    result.buy_price = std::nullopt;
    result.sell_price = std::nullopt;

    return result;
}

const std::set<std::string>& NonPlayableCharacter::onClick() const { return attributes.commands; }

bool NonPlayableCharacter::hasCommand(const std::string& command) const {

    const std::string prefix = command + " ";

    return std::ranges::any_of(attributes.commands, [&](const std::string& configured) {
        return configured == command || configured.starts_with(prefix);
    });
}

void NonPlayableCharacter::advanceDay() {
    if (attributes.daily_items == 0 || attributes.products.empty()) {
        return;
    }

    daily_offset = (daily_offset + 1) % attributes.products.size();

    updateCatalog();
}

std::size_t NonPlayableCharacter::getDailyOffset() const { return daily_offset; }

void NonPlayableCharacter::restoreDailyOffset(const std::size_t offset) {
    if (attributes.products.empty()) {
        return;
    }
    daily_offset = offset % attributes.products.size();
    updateCatalog();
}

void NonPlayableCharacter::updateCatalog() {
    active_catalog.clear();

    const auto& products = attributes.products;
    const std::size_t total = products.size();

    if (total == 0) {
        return;
    }

    if (attributes.daily_items == 0 || attributes.daily_items >= total) {

        for (const auto& item: products) {
            active_catalog.add(item);
        }

        return;
    }

    for (std::size_t i = 0; i < attributes.daily_items; ++i) {

        const std::size_t index = (daily_offset + i) % total;

        active_catalog.add(products[index]);
    }
}
