#include "community_center.h"

namespace {
/*lamentablemente esto lo tengo que sacar del toml*/
constexpr uint8_t CROPS_REQUIRED = 3;
}  // namespace

CommunityCenter::CommunityCenter():
        crops_bundle{0, 0, 0, 0, false},
        metals_bundle{0, 0, 0, 0, false},
        needed_crops{ItemType::STRAWBERRY, ItemType::SPRING_ONION, ItemType::POTATO,
                     ItemType::PUMPKIN},
        needed_metals{ItemType::COAL, ItemType::LAPIS_LAZULI, ItemType::SILVER, ItemType::GOLD} {}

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

uint8_t CommunityCenter::metalsRequired(const ItemType type) {
    switch (type) {
        case ItemType::COAL:
            return 10;
        case ItemType::LAPIS_LAZULI:
            return 7;
        case ItemType::SILVER:
            return 5;
        case ItemType::GOLD:
            return 3;
        default:
            return 0;
    }
}

void CommunityCenter::donate_metals_bundle(Player& player) {
    if (metals_bundle.completed) {
        return;
    }

    for (const ItemType type: needed_metals) {
        uint8_t* counter = metalCounterFor(type);
        if (counter == nullptr) {
            continue;
        }
        item_t wanted{};
        wanted.type = type;
        wanted.quality = ItemQuality::BASE;
        const auto missing = static_cast<uint8_t>(metalsRequired(type) - *counter);
        *counter += player.take(wanted, missing);
    }

    metals_bundle.completed =
            metals_bundle.coal_amount >= metalsRequired(ItemType::COAL) &&
            metals_bundle.lapis_lazuli_amount >= metalsRequired(ItemType::LAPIS_LAZULI) &&
            metals_bundle.silver_amount >= metalsRequired(ItemType::SILVER) &&
            metals_bundle.gold_amount >= metalsRequired(ItemType::GOLD);
}

uint8_t* CommunityCenter::counterFor(const ItemType type) {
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

void CommunityCenter::donate_crops_bundle(Player& player) {
    if (crops_bundle.completed) {
        return;
    }

    for (const ItemType type: needed_crops) {
        uint8_t* counter = counterFor(type);
        if (counter == nullptr) {
            continue;
        }
        for (const ItemQuality quality: {ItemQuality::INCREDIBLE, ItemQuality::PERFECT}) {
            item_t wanted{};
            wanted.type = type;
            wanted.quality = quality;
            const auto missing = static_cast<uint8_t>(CROPS_REQUIRED - *counter);
            *counter += player.take(wanted, missing);
        }
    }

    crops_bundle.completed = crops_bundle.strawberries_amount >= CROPS_REQUIRED &&
                             crops_bundle.green_onions_amount >= CROPS_REQUIRED &&
                             crops_bundle.potatoes_amount >= CROPS_REQUIRED &&
                             crops_bundle.pumpkins_amount >= CROPS_REQUIRED;
}
