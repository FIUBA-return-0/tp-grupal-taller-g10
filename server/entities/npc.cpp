#include "npc.h"

#include <algorithm>
#include <map>
#include <stdexcept>

NonPlayableCharacter::NonPlayableCharacter(NPCType type, const std::map<NPCType, NPCConfig>& npcs):
        type(type), attributes(NPCAttributes::attributesOf(type, npcs)) {}

NPCType NonPlayableCharacter::getType() const { return type; }

const std::string& NonPlayableCharacter::getName() const { return attributes.name; }

const std::unordered_map<ItemType, item_t>& NonPlayableCharacter::getCatalog() const {
    return attributes.catalog.getItems();
}

int NonPlayableCharacter::sellProduct(const ItemType& product, uint16_t balance,
                                      uint8_t ammount) const {
    std::string sell_command = "vender";
    if (!hasCommand(sell_command)) {
        throw std::runtime_error("no existe el comando para vender en este NPC");
    }
    if (!attributes.catalog.sells(product)) {
        throw std::runtime_error(attributes.name + " no vende el producto enviado");
    }

    int price = attributes.catalog.sellPriceOf(product) * ammount;
    if (balance < price) {
        throw std::runtime_error("saldo insuficiente para el producto (precio " +
                                 std::to_string(price) + ", saldo " + std::to_string(balance) +
                                 ")");
    }
    return balance - price;
}

bool NonPlayableCharacter::buyProduct(const ItemType& product) const {
    std::string buy_command = "comprar";
    if (!hasCommand(buy_command)) {
        return false;
    }
    return attributes.catalog.buys(product);
}

std::set<std::string> NonPlayableCharacter::onClick() const { return attributes.commands; }

bool NonPlayableCharacter::hasCommand(const std::string& command) const {
    const std::string prefix = command + " ";
    return std::ranges::any_of(attributes.commands, [&](const std::string& c) {
        return c == command || c.starts_with(prefix);
    });
}

item_t NonPlayableCharacter::itemFor(const ItemType type, const uint16_t amount) const {
    if (amount == 0) {
        throw std::invalid_argument("amount must be greater than 0");
    }
    const auto items = getCatalog();
    const auto it = items.find(type);
    if (it == items.end()) {
        throw std::invalid_argument(attributes.name + " no vende ese producto");
    }
    item_t result = it->second;
    result.quantity = amount;
    result.buy_price = std::nullopt;
    result.sell_price = std::nullopt;
    return result;
}
