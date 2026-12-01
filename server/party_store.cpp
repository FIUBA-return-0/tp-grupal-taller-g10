#include "party_store.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <utility>

#include "server/constants.h"
#include "server/messages.h"
PartyStore::PartyStore(const std::string& code, const std::string& dir):
        TOMLParser(preparePath(code, dir)) {}

std::string PartyStore::preparePath(const std::string& code, const std::string& dir) {
    std::filesystem::create_directories(dir);
    const std::string file = dir + "/" + code + PARTY_FILE_EXTENSION;
    if (!std::filesystem::exists(file)) {
        std::ofstream(file).close();
    }
    return file;
}

toml::table PartyStore::positionToTable(const position_t& pos) {
    return toml::table{{"x", pos.x}, {"y", pos.y}};
}

position_t PartyStore::positionFromTable(const toml::table* t) {
    if (!t) {
        return position_t{0, 0};
    }
    return position_t{(*t)["x"].value_or(0), (*t)["y"].value_or(0)};
}

toml::table PartyStore::itemToTable(const item_t& item) {
    toml::table t{{"type", static_cast<int>(item.type)},
                  {"category", static_cast<int>(item.category)},
                  {"quality", static_cast<int>(item.quality)},
                  {"quantity", static_cast<int>(item.quantity.value_or(0))}};
    if (item.buy_price) {
        t.insert("buy_price", static_cast<int>(*item.buy_price));
    }
    if (item.sell_price) {
        t.insert("sell_price", static_cast<int>(*item.sell_price));
    }
    return t;
}

item_t PartyStore::itemFromTable(const toml::table& t) {
    item_t item{};
    item.type = static_cast<ItemType>(t["type"].value_or(0));
    item.category = static_cast<ItemCategory>(t["category"].value_or(0));
    item.quality = static_cast<ItemQuality>(t["quality"].value_or(0));
    item.quantity = static_cast<decltype(item.quantity)::value_type>(t["quantity"].value_or(0));
    if (const auto v = t["buy_price"].value<int>()) {
        item.buy_price = static_cast<decltype(item.buy_price)::value_type>(*v);
    }
    if (const auto v = t["sell_price"].value<int>()) {
        item.sell_price = static_cast<decltype(item.sell_price)::value_type>(*v);
    }
    return item;
}

toml::table PartyStore::bundlesToTable(const BundlesData& b) {
    return toml::table{
            {"crops", toml::table{{"strawberries", static_cast<int>(b.crops.strawberries_amount)},
                                  {"green_onions", static_cast<int>(b.crops.green_onions_amount)},
                                  {"potatoes", static_cast<int>(b.crops.potatoes_amount)},
                                  {"pumpkins", static_cast<int>(b.crops.pumpkins_amount)},
                                  {"completed", b.crops.completed}}},
            {"metals", toml::table{{"coal", static_cast<int>(b.metals.coal_amount)},
                                   {"lapis_lazuli", static_cast<int>(b.metals.lapis_lazuli_amount)},
                                   {"silver", static_cast<int>(b.metals.silver_amount)},
                                   {"gold", static_cast<int>(b.metals.gold_amount)},
                                   {"completed", b.metals.completed}}},
            {"animal_products",
             toml::table{{"milk", static_cast<int>(b.animal_products.milk_amount)},
                         {"eggs", static_cast<int>(b.animal_products.eggs_amount)},
                         {"completed", b.animal_products.completed}}},
            {"money", toml::table{{"gold", static_cast<int>(b.money.gold_amount)},
                                  {"completed", b.money.completed}}},
            {"enemies",
             toml::table{{"killed_four_orcs_from_same_group",
                          b.enemies.killed_four_orcs_from_same_group},
                         {"killed_vampire_pair", b.enemies.killed_vampire_pair},
                         {"killed_consecutive_skeletons", b.enemies.killed_consecutive_skeletons},
                         {"survived_skull_room", b.enemies.survived_skull_room}}}};
}

BundlesData PartyStore::loadBundles() const {
    const auto num = [&](const std::string& p) { return optionalValue<int>(p).value_or(0); };
    const auto flag = [&](const std::string& p) { return optionalValue<bool>(p).value_or(false); };

    BundlesData b{};
    b.crops.strawberries_amount = static_cast<uint8_t>(num("bundles.crops.strawberries"));
    b.crops.green_onions_amount = static_cast<uint8_t>(num("bundles.crops.green_onions"));
    b.crops.potatoes_amount = static_cast<uint8_t>(num("bundles.crops.potatoes"));
    b.crops.pumpkins_amount = static_cast<uint8_t>(num("bundles.crops.pumpkins"));
    b.crops.completed = flag("bundles.crops.completed");

    b.metals.coal_amount = static_cast<uint8_t>(num("bundles.metals.coal"));
    b.metals.lapis_lazuli_amount = static_cast<uint8_t>(num("bundles.metals.lapis_lazuli"));
    b.metals.silver_amount = static_cast<uint8_t>(num("bundles.metals.silver"));
    b.metals.gold_amount = static_cast<uint8_t>(num("bundles.metals.gold"));
    b.metals.completed = flag("bundles.metals.completed");

    b.animal_products.milk_amount = static_cast<uint8_t>(num("bundles.animal_products.milk"));
    b.animal_products.eggs_amount = static_cast<uint8_t>(num("bundles.animal_products.eggs"));
    b.animal_products.completed = flag("bundles.animal_products.completed");

    b.money.gold_amount = static_cast<uint16_t>(num("bundles.money.gold"));
    b.money.completed = flag("bundles.money.completed");

    b.enemies.killed_four_orcs_from_same_group =
            flag("bundles.enemies.killed_four_orcs_from_same_group");
    b.enemies.killed_vampire_pair = flag("bundles.enemies.killed_vampire_pair");
    b.enemies.killed_consecutive_skeletons = flag("bundles.enemies.killed_consecutive_skeletons");
    b.enemies.survived_skull_room = flag("bundles.enemies.survived_skull_room");
    return b;
}

toml::array PartyStore::decorationsToArray(const std::vector<DecorationData>& decorations) {
    toml::array result;
    std::ranges::for_each(decorations, [&](const DecorationData& d) {
        toml::array chest_items;
        std::ranges::for_each(d.chest_items, [&](const auto& cell) {
            toml::table it = itemToTable(cell.second);
            it.insert("slot", static_cast<int>(cell.first));
            chest_items.push_back(std::move(it));
        });
        toml::table dt{{"type", static_cast<int>(d.type)},
                       {"origin", positionToTable(d.origin)},
                       {"chest_items", std::move(chest_items)}};
        if (d.owner) {
            dt.insert("owner", *d.owner);
        }
        result.push_back(std::move(dt));
    });
    return result;
}

std::vector<DecorationData> PartyStore::decorationsFromArray(const toml::array* array) {
    std::vector<DecorationData> result;
    if (!array) {
        return result;
    }
    for (const auto& node: *array) {
        const auto* dt = node.as_table();
        if (!dt) {
            continue;
        }
        DecorationData d{};
        d.type = static_cast<ItemType>((*dt)["type"].value_or(0));
        d.origin = positionFromTable((*dt)["origin"].as_table());
        d.owner = (*dt)["owner"].value<std::string>();
        if (const auto* items = (*dt)["chest_items"].as_array()) {
            for (const auto& item_node: *items) {
                const auto* it = item_node.as_table();
                const int slot = it ? (*it)["slot"].value_or(-1) : -1;
                if (slot >= 0 && slot <= UINT8_MAX) {
                    d.chest_items.emplace_back(static_cast<uint8_t>(slot), itemFromTable(*it));
                }
            }
        }
        result.push_back(std::move(d));
    }
    return result;
}

namespace {
// un toml::array con el resultado de pasar cada elemento por to_table
template <typename T, typename ToTable>
toml::array toArray(const std::vector<T>& values, ToTable to_table) {
    toml::array result;
    std::ranges::for_each(values, [&](const T& value) { result.push_back(to_table(value)); });
    return result;
}

// llama a visit con cada tabla del array; si la seccion no existe no hace nada
template <typename Visit>
void forEachTable(const toml::array* array, Visit visit) {
    if (!array) {
        return;
    }
    for (const auto& node: *array) {
        if (const auto* table = node.as_table()) {
            visit(*table);
        }
    }
}
}  // namespace

toml::table PartyStore::playerToTable(const PlayerData& p) {
    toml::table pt{{"name", p.name},
                   {"gold", static_cast<int>(p.gold)},
                   {"hp", static_cast<int>(p.hp)},
                   {"energy", static_cast<int>(p.energy)},
                   {"map", p.map_name},
                   {"position", positionToTable(p.position)}};
    toml::array hotbar;
    for (size_t i = 0; i < p.hotbar.size(); ++i) {
        const auto& item = p.hotbar[i];
        if (item.quantity && *item.quantity > 0) {
            toml::table it = itemToTable(item);
            it.insert("slot", static_cast<int>(i));
            hotbar.push_back(std::move(it));
        }
    }
    pt.insert("hotbar", std::move(hotbar));
    return pt;
}

PlayerData PartyStore::playerFromTable(const toml::table& t) {
    PlayerData p{};
    p.name = t["name"].value_or(std::string());
    p.gold = static_cast<uint16_t>(t["gold"].value_or(0));
    p.hp = static_cast<uint16_t>(t["hp"].value_or(0));
    p.energy = static_cast<uint16_t>(t["energy"].value_or(0));
    p.position = positionFromTable(t["position"].as_table());
    p.map_name = t["map"].value_or(p.map_name);

    forEachTable(t["hotbar"].as_array(), [&](const toml::table& it) {
        const int slot = it["slot"].value_or(-1);
        if (slot >= 0 && slot < static_cast<int>(p.hotbar.size())) {
            p.hotbar[static_cast<size_t>(slot)] = itemFromTable(it);
        }
    });
    return p;
}

toml::table PartyStore::cropToTable(const CropData& c) {
    return toml::table{{"position", positionToTable(c.pos)},
                       {"seed", static_cast<int>(c.seed)},
                       {"days_planted", static_cast<int>(c.days_planted)},
                       {"times_watered", static_cast<int>(c.times_watered)},
                       {"care_factor", static_cast<double>(c.care_factor)},
                       {"time_factor", static_cast<double>(c.time_factor)},
                       {"luck_factor", static_cast<double>(c.luck_factor)}};
}

CropData PartyStore::cropFromTable(const toml::table& t) {
    CropData c{};
    c.pos = positionFromTable(t["position"].as_table());
    c.seed = static_cast<ItemType>(t["seed"].value_or(0));
    c.days_planted = static_cast<uint8_t>(t["days_planted"].value_or(0));
    c.times_watered = static_cast<uint8_t>(t["times_watered"].value_or(0));
    c.care_factor = t["care_factor"].value_or(1.0f);
    c.time_factor = t["time_factor"].value_or(1.0f);
    c.luck_factor = t["luck_factor"].value_or(1.0f);
    return c;
}

toml::table PartyStore::animalToTable(const AnimalData& a) {
    return toml::table{{"type", static_cast<int>(a.type)},
                       {"position", positionToTable(a.pos)},
                       {"days_since_produced", static_cast<int>(a.days_since_produced)},
                       {"product_ready", a.product_ready},
                       {"id", static_cast<int>(a.id)}};
}

AnimalData PartyStore::animalFromTable(const toml::table& t) {
    AnimalData a{};
    a.type = static_cast<ItemType>(t["type"].value_or(0));
    a.pos = positionFromTable(t["position"].as_table());
    a.days_since_produced = static_cast<uint8_t>(t["days_since_produced"].value_or(0));
    a.product_ready = t["product_ready"].value_or(false);
    a.id = static_cast<uint16_t>(t["id"].value_or(0));
    return a;
}

toml::table PartyStore::dropToTable(const DropData& d) {
    return toml::table{
            {"map", d.map}, {"position", positionToTable(d.pos)}, {"item", itemToTable(d.item)}};
}

std::optional<DropData> PartyStore::dropFromTable(const toml::table& t) {
    const auto* item = t["item"].as_table();
    if (!item) {
        return std::nullopt;
    }
    DropData d{};
    d.map = t["map"].value_or(std::string());
    d.pos = positionFromTable(t["position"].as_table());
    d.item = itemFromTable(*item);
    if (d.item.quantity.value_or(0) == 0) {
        return std::nullopt;
    }
    return d;
}

toml::table PartyStore::npcToTable(const NPCData& n) {
    return toml::table{{"type", static_cast<int>(n.type)},
                       {"daily_offset", static_cast<int>(n.daily_offset)}};
}

NPCData PartyStore::npcFromTable(const toml::table& t) {
    return {static_cast<NPCType>(t["type"].value_or(0)),
            static_cast<uint32_t>(t["daily_offset"].value_or(0))};
}

toml::table PartyStore::houseToTable(const HouseData& h) {
    return toml::table{{"map", h.map}, {"decorations", decorationsToArray(h.decorations)}};
}

HouseData PartyStore::houseFromTable(const toml::table& t) {
    HouseData h{};
    h.map = t["map"].value_or(std::string());
    h.decorations = decorationsFromArray(t["decorations"].as_array());
    return h;
}

void PartyStore::save(const PartyData& data) {
    toml::table root;
    root.insert("day", static_cast<int>(data.day));
    root.insert("market_bonus_active", data.market_bonus_active);
    root.insert("market_bonus_pending", data.market_bonus_pending);
    root.insert("bundles", bundlesToTable(data.bundles));
    root.insert("players", toArray(data.players, playerToTable));
    root.insert("crops", toArray(data.farm.crops, cropToTable));
    root.insert("animals", toArray(data.farm.animals, animalToTable));
    root.insert("fertilized", toArray(data.farm.fertilized, positionToTable));
    root.insert("drops", toArray(data.drops, dropToTable));
    root.insert("npcs", toArray(data.npcs, npcToTable));
    root.insert("farm_decorations", decorationsToArray(data.farm.decorations));
    root.insert("houses", toArray(data.houses, houseToTable));

    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        throw std::runtime_error(COULD_NOT_WRITE + path);
    }
    out << root;
    tbl = std::move(root);
}

std::optional<PartyData> PartyStore::load() const {
    if (!optionalValue<int>("day")) {
        return std::nullopt;
    }

    PartyData data;
    data.day = static_cast<uint16_t>(optionalValue<int>("day").value_or(1));
    data.market_bonus_active = optionalValue<bool>("market_bonus_active").value_or(false);
    data.market_bonus_pending = optionalValue<bool>("market_bonus_pending").value_or(false);
    data.bundles = loadBundles();

    forEachTable(tbl["players"].as_array(),
                 [&](const toml::table& t) { data.players.push_back(playerFromTable(t)); });
    forEachTable(tbl["crops"].as_array(),
                 [&](const toml::table& t) { data.farm.crops.push_back(cropFromTable(t)); });
    forEachTable(tbl["animals"].as_array(),
                 [&](const toml::table& t) { data.farm.animals.push_back(animalFromTable(t)); });
    forEachTable(tbl["fertilized"].as_array(), [&](const toml::table& t) {
        data.farm.fertilized.push_back(positionFromTable(&t));
    });
    forEachTable(tbl["drops"].as_array(), [&](const toml::table& t) {
        if (auto drop = dropFromTable(t)) {
            data.drops.push_back(std::move(*drop));
        }
    });
    forEachTable(tbl["npcs"].as_array(),
                 [&](const toml::table& t) { data.npcs.push_back(npcFromTable(t)); });
    data.farm.decorations = decorationsFromArray(tbl["farm_decorations"].as_array());
    forEachTable(tbl["houses"].as_array(),
                 [&](const toml::table& t) { data.houses.push_back(houseFromTable(t)); });

    return data;
}
