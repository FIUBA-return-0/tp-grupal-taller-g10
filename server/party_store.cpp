#include "party_store.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <utility>
PartyStore::PartyStore(const std::string& code, const std::string& dir):
        TOMLParser(preparePath(code, dir)) {}

std::string PartyStore::preparePath(const std::string& code, const std::string& dir) {
    std::filesystem::create_directories(dir);
    const std::string file = dir + "/" + code + ".toml";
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

toml::table PartyStore::itemToTable(const uint8_t slot, const item_t& item) {
    toml::table t{{"slot", int(slot)},
                  {"type", int(item.type)},
                  {"category", int(item.category)},
                  {"quality", int(item.quality)},
                  {"quantity", int(*item.quantity)}};
    if (item.buy_price) {
        t.insert("buy_price", int(*item.buy_price));
    }
    if (item.sell_price) {
        t.insert("sell_price", int(*item.sell_price));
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
            {"crops", toml::table{{"strawberries", int(b.crops.strawberries_amount)},
                                  {"green_onions", int(b.crops.green_onions_amount)},
                                  {"potatoes", int(b.crops.potatoes_amount)},
                                  {"pumpkins", int(b.crops.pumpkins_amount)},
                                  {"completed", b.crops.completed}}},
            {"metals", toml::table{{"coal", int(b.metals.coal_amount)},
                                   {"lapis_lazuli", int(b.metals.lapis_lazuli_amount)},
                                   {"silver", int(b.metals.silver_amount)},
                                   {"gold", int(b.metals.gold_amount)},
                                   {"completed", b.metals.completed}}},
            {"animal_products", toml::table{{"milk", int(b.animal_products.milk_amount)},
                                            {"eggs", int(b.animal_products.eggs_amount)},
                                            {"completed", b.animal_products.completed}}},
            {"money",
             toml::table{{"gold", int(b.money.gold_amount)}, {"completed", b.money.completed}}},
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
    b.crops.strawberries_amount = num("bundles.crops.strawberries");
    b.crops.green_onions_amount = num("bundles.crops.green_onions");
    b.crops.potatoes_amount = num("bundles.crops.potatoes");
    b.crops.pumpkins_amount = num("bundles.crops.pumpkins");
    b.crops.completed = flag("bundles.crops.completed");

    b.metals.coal_amount = num("bundles.metals.coal");
    b.metals.lapis_lazuli_amount = num("bundles.metals.lapis_lazuli");
    b.metals.silver_amount = num("bundles.metals.silver");
    b.metals.gold_amount = num("bundles.metals.gold");
    b.metals.completed = flag("bundles.metals.completed");

    b.animal_products.milk_amount = num("bundles.animal_products.milk");
    b.animal_products.eggs_amount = num("bundles.animal_products.eggs");
    b.animal_products.completed = flag("bundles.animal_products.completed");

    b.money.gold_amount = num("bundles.money.gold");
    b.money.completed = flag("bundles.money.completed");

    b.enemies.killed_four_orcs_from_same_group =
            flag("bundles.enemies.killed_four_orcs_from_same_group");
    b.enemies.killed_vampire_pair = flag("bundles.enemies.killed_vampire_pair");
    b.enemies.killed_consecutive_skeletons = flag("bundles.enemies.killed_consecutive_skeletons");
    b.enemies.survived_skull_room = flag("budnles.enemies.survived_skull_room");
    return b;
}

PlayerData PartyStore::loadPlayer(const toml::table& t) const {
    PlayerData p{};
    p.name = t["name"].value_or(std::string());
    p.gold = t["gold"].value_or(0);
    p.hp = t["hp"].value_or(0);
    p.energy = t["energy"].value_or(0);
    p.last_day = t["last_day"].value_or(0);
    p.position = positionFromTable(t["position"].as_table());
    p.map_name = t["map"].value_or(p.map_name);

    if (const auto* hotbar = t["hotbar"].as_array()) {
        for (const auto& node: *hotbar) {
            const auto* it = node.as_table();
            if (!it) {
                continue;
            }
            const int slot = (*it)["slot"].value_or(-1);
            if (slot >= 0 && slot < static_cast<int>(p.hotbar.size())) {
                p.hotbar[slot] = itemFromTable(*it);
            }
        }
    }
    return p;
}

void PartyStore::save(const PartyData& data) {
    toml::table root;
    root.insert("day", int(data.day));
    root.insert("market_bonus_active", data.market_bonus_active);
    root.insert("market_bonus_pending", data.market_bonus_pending);
    root.insert("bundles", bundlesToTable(data.bundles));

    toml::array players;
    for (const auto& p: data.players) {
        toml::table pt{{"name", p.name},
                       {"gold", int(p.gold)},
                       {"hp", int(p.hp)},
                       {"energy", int(p.energy)},
                       {"last_day", int(p.last_day)},
                       {"map", p.map_name},
                       {"position", positionToTable(p.position)}};
        toml::array hotbar;
        for (size_t i = 0; i < p.hotbar.size(); ++i) {
            const auto& item = p.hotbar[i];
            if (item.quantity && *item.quantity > 0) {
                hotbar.push_back(itemToTable(static_cast<uint8_t>(i), item));
            }
        }
        pt.insert("hotbar", std::move(hotbar));
        players.push_back(std::move(pt));
    }
    root.insert("players", std::move(players));

    toml::array crops;
    std::ranges::for_each(data.crops, [&](const CropData& c) {
        crops.push_back(toml::table{{"position", positionToTable(c.pos)},
                                    {"seed", int(c.seed)},
                                    {"days_planted", int(c.days_planted)},
                                    {"times_watered", int(c.times_watered)},
                                    {"care_factor", double(c.care_factor)},
                                    {"luck_factor", double(c.luck_factor)}});
    });
    root.insert("crops", std::move(crops));

    toml::array animals;
    std::ranges::for_each(data.animals, [&](const AnimalData& a) {
        animals.push_back(toml::table{{"type", int(a.type)},
                                      {"position", positionToTable(a.pos)},
                                      {"days_since_produced", int(a.days_since_produced)},
                                      {"product_ready", a.product_ready},
                                      {"id", int(a.id)}});
    });
    root.insert("animals", std::move(animals));

    toml::array fertilized;
    std::ranges::for_each(data.fertilized, [&](const position_t& pos) {
        fertilized.push_back(positionToTable(pos));
    });
    root.insert("fertilized", std::move(fertilized));

    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        throw std::runtime_error("could not write " + path);
    }
    out << root;
    tbl = std::move(root);
}

std::optional<PartyData> PartyStore::load() const {
    if (!optionalValue<int>("day")) {
        return std::nullopt;
    }

    PartyData data;
    data.day = optionalValue<int>("day").value_or(1);
    data.market_bonus_active = optionalValue<bool>("market_bonus_active").value_or(false);
    data.market_bonus_pending = optionalValue<bool>("market_bonus_pending").value_or(false);
    data.bundles = loadBundles();

    if (const auto* players = tbl["players"].as_array()) {
        for (const auto& node: *players) {
            if (const auto* pt = node.as_table()) {
                data.players.push_back(loadPlayer(*pt));
            }
        }
    }

    if (const auto* crops = tbl["crops"].as_array()) {
        for (const auto& node: *crops) {
            const auto* ct = node.as_table();
            if (!ct) {
                continue;
            }
            CropData c{};
            c.pos = positionFromTable((*ct)["position"].as_table());
            c.seed = static_cast<ItemType>((*ct)["seed"].value_or(0));
            c.days_planted = (*ct)["days_planted"].value_or(0);
            c.times_watered = (*ct)["times_watered"].value_or(0);
            c.care_factor = (*ct)["care_factor"].value_or(1.0f);
            c.luck_factor = (*ct)["luck_factor"].value_or(1.0f);
            data.crops.push_back(c);
        }
    }

    if (const auto* animals = tbl["animals"].as_array()) {
        for (const auto& node: *animals) {
            const auto* at = node.as_table();
            if (!at) {
                continue;
            }
            AnimalData a{};
            a.type = static_cast<ItemType>((*at)["type"].value_or(0));
            a.pos = positionFromTable((*at)["position"].as_table());
            a.days_since_produced = (*at)["days_since_produced"].value_or(0);
            a.product_ready = (*at)["product_ready"].value_or(false);
            a.id = static_cast<uint16_t>((*at)["id"].value_or(0));
            data.animals.push_back(a);
        }
    }

    if (const auto* fertilized = tbl["fertilized"].as_array()) {
        for (const auto& node: *fertilized) {
            if (const auto* pt = node.as_table()) {
                data.fertilized.push_back(positionFromTable(pt));
            }
        }
    }

    return data;
}
