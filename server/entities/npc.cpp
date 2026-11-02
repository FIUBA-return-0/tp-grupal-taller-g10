#include "npc.h"

#include <map>
#include <stdexcept>

NonPlayableCharacter::NonPlayableCharacter(NPCType type, const std::map<NPCType, NPCConfig>& npcs):
        type(type), attributes(attributesOf(type, npcs)) {}

NPCType NonPlayableCharacter::getType() const { return type; }

const std::string& NonPlayableCharacter::getName() const { return attributes.name; }

const Catalog& NonPlayableCharacter::getCatalog() const { return attributes.catalog; }

int NonPlayableCharacter::sellProduct(const std::string& product, int balance,
                                      size_t ammount) const {
    std::string sell_command = "vender";
    if (!hasCommand(sell_command)) {
        throw std::runtime_error("no existe el comando para vender en este NPC");
    }
    if (!attributes.catalog.sells(product)) {
        throw std::runtime_error(attributes.name + " no vende: " + product);
    }

    int price = attributes.catalog.sellPriceOf(product) * ammount;
    if (balance < price) {
        throw std::runtime_error("saldo insuficiente para " + product + " (precio " +
                                 std::to_string(price) + ", saldo " + std::to_string(balance) +
                                 ")");
    }
    return balance - price;
}

bool NonPlayableCharacter::buyProduct(const std::string& product) const {
    std::string buy_command = "comprar";
    if (!hasCommand(buy_command)) {
        return false;
    }
    return attributes.catalog.buys(product);
}

std::string NonPlayableCharacter::onClick() const {
    std::string res = "¡Hola, soy " + getName() + "!\nMis comandos son:\n";
    for (const auto& command: attributes.commands) {
        res += command + '\n';
    }
    return res;
}

bool NonPlayableCharacter::hasCommand(std::string& command) const {
    auto it = attributes.commands.find(command);
    if (it == attributes.commands.end()) {
        return false;
    }
    return true;
}
