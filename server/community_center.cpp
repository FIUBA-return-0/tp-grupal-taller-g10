#include "community_center.h"

#include <algorithm>
#include <array>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <utility>

#include "server/messages.h"

namespace {
constexpr uint8_t COAL_REQUIRED = 10;
constexpr uint8_t LAPIS_LAZULI_REQUIRED = 7;
constexpr uint8_t SILVER_REQUIRED = 5;
constexpr uint8_t GOLD_REQUIRED = 3;
constexpr uint8_t MILK_REQUIRED = 5;
constexpr uint8_t EGGS_REQUIRED = 10;
constexpr uint8_t ORCS_PER_GROUP_REQUIRED = 4;
constexpr uint8_t COWS_REWARD = 1;
constexpr uint8_t CHICKENS_REWARD = 2;
constexpr uint8_t CROPS_REQUIRED = 3;
constexpr uint16_t MONEY_REQUIRED = 10000;
constexpr uint8_t SEEDS_PER_CROP = 5;
constexpr uint16_t METALS_GOLD_REWARD = 500;
constexpr uint8_t ENEMY_STATS_BONUS_PERCENT = 25;
constexpr std::array<BundleType, 5> ALL_BUNDLES{BundleType::CROPS, BundleType::METALS,
                                                BundleType::ANIMAL_PRODUCTS, BundleType::MONEY,
                                                BundleType::ENEMY};

// TODO(habitaciones): reemplazar por los nombres reales de los mapas de cada habitacion cuando
// existan. Mientras tanto ningun mapa se llama asi y nunca se manda el BundleInfoResponse
const std::array<std::pair<BundleType, std::string>, ALL_BUNDLES.size()> BUNDLE_ROOMS{{
        {BundleType::CROPS, "farm_bundle"},
        {BundleType::METALS, "mine_bundle"},
        {BundleType::ANIMAL_PRODUCTS, "animals_bundle"},
        {BundleType::MONEY, "gold_bundle"},
        {BundleType::ENEMY, "enemy_bundle"},
}};
}  // namespace

CommunityCenter::CommunityCenter(const std::map<ItemType, CropConfig>& crops, const map_t& map,
                                 const editor::Catalog& catalog):
        crops_bundle{0, 0, 0, 0, false},
        metals_bundle{0, 0, 0, 0, false},
        animal_products_bundle{0, 0, false},
        money_bundle{0, false},
        needed_crops{ItemType::STRAWBERRY, ItemType::SPRING_ONION, ItemType::POTATO,
                     ItemType::PUMPKIN},
        needed_metals{ItemType::COAL, ItemType::LAPIS_LAZULI, ItemType::SILVER, ItemType::GOLD},
        needed_animal_products{ItemType::MILK, ItemType::EGG},
        map(map, catalog) {
    seed_reward.reserve(crops.size());
    std::transform(crops.begin(), crops.end(), std::back_inserter(seed_reward),
                   [](const auto& entry) {
                       item_t seed{};
                       seed.type = entry.first;
                       seed.category = ItemCategory::Seed;
                       seed.quality = ItemQuality::BASE;
                       seed.quantity = SEEDS_PER_CROP;
                       seed.buy_price = 0;
                       seed.sell_price = entry.second.seed_price;
                       return seed;
                   });
}

void CommunityCenter::donateItem(Player& player, const ItemType type,
                                 const std::initializer_list<ItemQuality> qualities,
                                 uint8_t& counter, const uint8_t required) {
    for (const ItemQuality quality: qualities) {
        if (counter >= required) {
            return;
        }
        item_t wanted{};
        wanted.type = type;
        wanted.quality = quality;
        counter += player.take(wanted, static_cast<uint8_t>(required - counter));
    }
}

uint8_t* CommunityCenter::cropCounterFor(const ItemType type) {
    switch (type) {
        case ItemType::STRAWBERRY:
            return &crops_bundle.strawberries_amount;
        case ItemType::SPRING_ONION:
            return &crops_bundle.green_onions_amount;
        case ItemType::POTATO:
            return &crops_bundle.potatoes_amount;
        case ItemType::PUMPKIN:
            return &crops_bundle.pumpkins_amount;
        default:
            return nullptr;
    }
}

uint8_t* CommunityCenter::metalCounterFor(const ItemType type) {
    switch (type) {
        case ItemType::COAL:
            return &metals_bundle.coal_amount;
        case ItemType::LAPIS_LAZULI:
            return &metals_bundle.lapis_lazuli_amount;
        case ItemType::SILVER:
            return &metals_bundle.silver_amount;
        case ItemType::GOLD:
            return &metals_bundle.gold_amount;
        default:
            return nullptr;
    }
}

uint8_t* CommunityCenter::animalProductCounterFor(const ItemType type) {
    switch (type) {
        case ItemType::MILK:
            return &animal_products_bundle.milk_amount;
        case ItemType::EGG:
            return &animal_products_bundle.eggs_amount;
        default:
            return nullptr;
    }
}

uint8_t CommunityCenter::metalsRequired(const ItemType type) {
    switch (type) {
        case ItemType::COAL:
            return COAL_REQUIRED;
        case ItemType::LAPIS_LAZULI:
            return LAPIS_LAZULI_REQUIRED;
        case ItemType::SILVER:
            return SILVER_REQUIRED;
        case ItemType::GOLD:
            return GOLD_REQUIRED;
        default:
            return 0;
    }
}

uint8_t CommunityCenter::animalProductsRequired(const ItemType type) {
    switch (type) {
        case ItemType::MILK:
            return MILK_REQUIRED;
        case ItemType::EGG:
            return EGGS_REQUIRED;
        default:
            return 0;
    }
}


bool CommunityCenter::donate_crops_bundle(Player& player) {
    if (crops_bundle.completed) {
        return false;
    }

    for (const ItemType type: needed_crops) {
        if (uint8_t* counter = cropCounterFor(type)) {
            donateItem(player, type, {ItemQuality::INCREDIBLE, ItemQuality::PERFECT}, *counter,
                       CROPS_REQUIRED);
        }
    }

    crops_bundle.completed = crops_bundle.strawberries_amount >= CROPS_REQUIRED &&
                             crops_bundle.green_onions_amount >= CROPS_REQUIRED &&
                             crops_bundle.potatoes_amount >= CROPS_REQUIRED &&
                             crops_bundle.pumpkins_amount >= CROPS_REQUIRED;
    return crops_bundle.completed;
}

bool CommunityCenter::donate_metals_bundle(Player& player) {
    if (metals_bundle.completed) {
        return false;
    }

    for (const ItemType type: needed_metals) {
        if (uint8_t* counter = metalCounterFor(type)) {
            donateItem(player, type, {ItemQuality::BASE}, *counter, metalsRequired(type));
        }
    }

    metals_bundle.completed =
            metals_bundle.coal_amount >= metalsRequired(ItemType::COAL) &&
            metals_bundle.lapis_lazuli_amount >= metalsRequired(ItemType::LAPIS_LAZULI) &&
            metals_bundle.silver_amount >= metalsRequired(ItemType::SILVER) &&
            metals_bundle.gold_amount >= metalsRequired(ItemType::GOLD);
    return metals_bundle.completed;
}

bool CommunityCenter::donate_animal_products_bundle(Player& player) {
    if (animal_products_bundle.completed) {
        return false;
    }

    for (const ItemType type: needed_animal_products) {
        if (uint8_t* counter = animalProductCounterFor(type)) {
            donateItem(player, type, {ItemQuality::BASE}, *counter, animalProductsRequired(type));
        }
    }

    animal_products_bundle.completed =
            animal_products_bundle.milk_amount >= animalProductsRequired(ItemType::MILK) &&
            animal_products_bundle.eggs_amount >= animalProductsRequired(ItemType::EGG);
    return animal_products_bundle.completed;
}

bool CommunityCenter::donate_money_bundle(Player& player) {
    if (money_bundle.completed) {
        return false;
    }

    const auto missing = static_cast<uint16_t>(MONEY_REQUIRED - money_bundle.gold_amount);
    money_bundle.gold_amount += player.takeGold(missing);
    money_bundle.completed = money_bundle.gold_amount >= MONEY_REQUIRED;
    return money_bundle.completed;
}

bool CommunityCenter::isCompleted(const BundleType bundle) const {
    switch (bundle) {
        case BundleType::CROPS:
            return crops_bundle.completed;
        case BundleType::METALS:
            return metals_bundle.completed;
        case BundleType::ANIMAL_PRODUCTS:
            return animal_products_bundle.completed;
        case BundleType::MONEY:
            return money_bundle.completed;
        case BundleType::ENEMY:
            return enemy_bundle.killed_consecutive_skeletons && enemy_bundle.killed_vampire_pair &&
                   enemy_bundle.killed_four_orcs_from_same_group &&
                   enemy_bundle.survived_skull_room;
    }
    return false;
}

bool CommunityCenter::allCompleted() const {
    return std::ranges::all_of(ALL_BUNDLES,
                               [this](const BundleType bundle) { return isCompleted(bundle); });
}

bool CommunityCenter::consumeChanges() { return std::exchange(changed, false); }

Reward CommunityCenter::collect_crops_bundle() const {
    Reward reward;
    reward.items = seed_reward;
    return reward;
}
void CommunityCenter::logOrcKill(const uint32_t& group) {
    if (enemy_bundle.killed_four_orcs_from_same_group)
        return;

    enemy_bundle.orc_kills_by_group[group] += 1;
    if (enemy_bundle.orc_kills_by_group[group] == ORCS_PER_GROUP_REQUIRED) {
        enemy_bundle.killed_four_orcs_from_same_group = true;
        changed = true;
    }
}
void CommunityCenter::killedVampirePair() {
    changed = changed || !enemy_bundle.killed_vampire_pair;
    enemy_bundle.killed_vampire_pair = true;
}
void CommunityCenter::logSkeletonKill(int level) {
    if (enemy_bundle.killed_consecutive_skeletons) {
        return;
    }
    auto& set = enemy_bundle.skeleton_floors;
    set.emplace(level);

    enemy_bundle.killed_consecutive_skeletons =
            std::ranges::any_of(set.begin(), set.end(), [set](const auto& floor) {
                return set.contains(floor - 1) && set.contains(floor + 1);
            });
    changed = changed || enemy_bundle.killed_consecutive_skeletons;
}
void CommunityCenter::completeSkull() {
    changed = changed || !enemy_bundle.survived_skull_room;
    enemy_bundle.survived_skull_room = true;
}

Reward CommunityCenter::collect_metals_bundle() {
    Reward reward;
    reward.gold = METALS_GOLD_REWARD;
    return reward;
}

Reward CommunityCenter::collect_animal_products_bundle() {
    Reward reward;
    reward.animals = {{ItemType::COW, COWS_REWARD}, {ItemType::CHICKEN, CHICKENS_REWARD}};
    return reward;
}

Reward CommunityCenter::collect_money_bundle() {
    Reward reward;
    reward.market_bonus = true;
    return reward;
}

Reward CommunityCenter::collect_enemy_bundle() {
    Reward reward;
    reward.stats_bonus_percent = ENEMY_STATS_BONUS_PERCENT;
    return reward;
}

uint32_t CommunityCenter::donatedAmount(const BundleType bundle) const {
    const auto items = info(bundle).items;
    return std::accumulate(items.begin(), items.end(), uint32_t{0},
                           [](uint32_t total, const BundleItemProgress& progress) {
                               return total + progress.current;
                           });
}

bool CommunityCenter::donate(Player& player, const BundleType bundle) {
    if (isCompleted(bundle)) {
        throw std::invalid_argument(BUNDLE_ALREADY_COMPLETED);
    }
    if (bundle == BundleType::ENEMY) {
        throw std::invalid_argument(COMBAT_BUNDLE_NOT_DONATABLE);
    }
    const uint32_t before = donatedAmount(bundle);
    bool completed = false;
    switch (bundle) {
        case BundleType::CROPS:
            completed = donate_crops_bundle(player);
            break;
        case BundleType::METALS:
            completed = donate_metals_bundle(player);
            break;
        case BundleType::ANIMAL_PRODUCTS:
            completed = donate_animal_products_bundle(player);
            break;
        case BundleType::MONEY:
            completed = donate_money_bundle(player);
            break;
        case BundleType::ENEMY:
            break;
    }
    if (donatedAmount(bundle) == before) {
        throw std::invalid_argument(NOTHING_TO_DONATE);
    }
    changed = true;
    return completed;
}

Reward CommunityCenter::collect(const BundleType bundle) const {
    switch (bundle) {
        case BundleType::CROPS:
            return collect_crops_bundle();
        case BundleType::METALS:
            return collect_metals_bundle();
        case BundleType::ANIMAL_PRODUCTS:
            return collect_animal_products_bundle();
        case BundleType::MONEY:
            return collect_money_bundle();
        case BundleType::ENEMY:
            return collect_enemy_bundle();
    }
    return {};
}

const std::string& CommunityCenter::roomFor(const BundleType bundle) {
    const auto it =
            std::ranges::find(BUNDLE_ROOMS, bundle, &std::pair<BundleType, std::string>::first);
    if (it == BUNDLE_ROOMS.end()) {
        throw std::invalid_argument(BUNDLE_WITHOUT_ROOM);
    }
    return it->second;
}

std::optional<BundleType> CommunityCenter::bundleForRoom(const std::string& map_name) {
    const auto it =
            std::ranges::find(BUNDLE_ROOMS, map_name, &std::pair<BundleType, std::string>::second);
    if (it == BUNDLE_ROOMS.end()) {
        return std::nullopt;
    }
    return it->first;
}

BundleInfo CommunityCenter::info(const BundleType bundle) const {
    BundleInfo result{bundle, {}, {}, isCompleted(bundle)};
    auto& items = result.items;
    switch (bundle) {
        case BundleType::CROPS:
            items = {{ItemType::STRAWBERRY, CROPS_REQUIRED, crops_bundle.strawberries_amount},
                     {ItemType::SPRING_ONION, CROPS_REQUIRED, crops_bundle.green_onions_amount},
                     {ItemType::POTATO, CROPS_REQUIRED, crops_bundle.potatoes_amount},
                     {ItemType::PUMPKIN, CROPS_REQUIRED, crops_bundle.pumpkins_amount}};
            break;
        case BundleType::METALS:
            items = {{ItemType::COAL, metalsRequired(ItemType::COAL), metals_bundle.coal_amount},
                     {ItemType::LAPIS_LAZULI, metalsRequired(ItemType::LAPIS_LAZULI),
                      metals_bundle.lapis_lazuli_amount},
                     {ItemType::SILVER, metalsRequired(ItemType::SILVER),
                      metals_bundle.silver_amount},
                     {ItemType::GOLD, metalsRequired(ItemType::GOLD), metals_bundle.gold_amount}};
            break;
        case BundleType::ANIMAL_PRODUCTS:
            items = {{ItemType::MILK, animalProductsRequired(ItemType::MILK),
                      animal_products_bundle.milk_amount},
                     {ItemType::EGG, animalProductsRequired(ItemType::EGG),
                      animal_products_bundle.eggs_amount}};
            break;
        case BundleType::MONEY:
            // el de dinero no pide items: va con NONE y los montos son oro
            items = {{ItemType::NONE, MONEY_REQUIRED, money_bundle.gold_amount}};
            break;
        case BundleType::ENEMY:
            result.goals = {
                    {BundleGoalType::CONSECUTIVE_SKELETONS,
                     enemy_bundle.killed_consecutive_skeletons},
                    {BundleGoalType::VAMPIRE_PAIR, enemy_bundle.killed_vampire_pair},
                    {BundleGoalType::ORC_GROUP, enemy_bundle.killed_four_orcs_from_same_group},
                    {BundleGoalType::SKULL_NO_DAMAGE, enemy_bundle.survived_skull_room}};
            break;
    }
    return result;
}

BundlesData CommunityCenter::data() const {
    return {crops_bundle, metals_bundle, animal_products_bundle, money_bundle, enemy_bundle};
}

void CommunityCenter::restore(const BundlesData& saved_data) {
    crops_bundle = saved_data.crops;
    metals_bundle = saved_data.metals;
    animal_products_bundle = saved_data.animal_products;
    money_bundle = saved_data.money;
    enemy_bundle = saved_data.enemies;
}

bool CommunityCenter::fill(const BundleType bundle) {
    if (isCompleted(bundle)) {
        return false;
    }
    switch (bundle) {
        case BundleType::CROPS:
            crops_bundle = {CROPS_REQUIRED, CROPS_REQUIRED, CROPS_REQUIRED, CROPS_REQUIRED, true};
            break;
        case BundleType::METALS:
            metals_bundle = {metalsRequired(ItemType::COAL), metalsRequired(ItemType::LAPIS_LAZULI),
                             metalsRequired(ItemType::SILVER), metalsRequired(ItemType::GOLD),
                             true};
            break;
        case BundleType::ANIMAL_PRODUCTS:
            animal_products_bundle = {animalProductsRequired(ItemType::MILK),
                                      animalProductsRequired(ItemType::EGG), true};
            break;
        case BundleType::MONEY:
            money_bundle = {MONEY_REQUIRED, true};
            break;
        case BundleType::ENEMY:
            enemy_bundle.killed_consecutive_skeletons = true;
            enemy_bundle.killed_vampire_pair = true;
            enemy_bundle.killed_four_orcs_from_same_group = true;
            enemy_bundle.survived_skull_room = true;
            break;
    }
    changed = true;
    return true;
}
const map_t& CommunityCenter::getMapInfo() const { return map.getMapInfo(); }

void CommunityCenter::getState(FullState& full_state) const { map.getState(full_state); }

position_t CommunityCenter::move(Player& player, int16_t offset_x, int16_t offset_y) {
    return map.move_player(player, offset_x, offset_y);
}

std::vector<Reward> CommunityCenter::fillAllBundles() {
    std::vector<Reward> rewards;
    for (const auto bundle: ALL_BUNDLES) {
        if (fill(bundle)) {
            rewards.push_back(collect(bundle));
        }
    }
    return rewards;
}

Map* CommunityCenter::getMap() { return &map; }

const Map* CommunityCenter::getMap() const { return &map; }
