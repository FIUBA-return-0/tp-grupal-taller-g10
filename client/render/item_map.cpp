#include "item_map.h"

ItemMap::ItemMap():
        textures({{ItemType::COW, TextureID::COW},
                  {ItemType::CHICKEN, TextureID::CHICKEN},
                  {ItemType::PICKAXE, TextureID::PICKAXE},
                  {ItemType::WATERING_CAN, TextureID::WATERING_CAN},
                  {ItemType::SHOVEL, TextureID::SHOVEL},
                  {ItemType::SWORD, TextureID::SWORD},
                  {ItemType::COAL, TextureID::COAL},
                  {ItemType::LAPIS_LAZULI, TextureID::LAPIS_LAZULI},
                  {ItemType::SILVER, TextureID::SILVER},
                  {ItemType::GOLD, TextureID::GOLD},
                  {ItemType::STRAWBERRY_SEEDS, TextureID::STRAWBERRY_SEEDS},
                  {ItemType::SPRING_ONION_SEEDS, TextureID::SPRING_ONION_SEEDS},
                  {ItemType::POTATO_SEEDS, TextureID::POTATO_SEEDS},
                  {ItemType::PUMPKIN_SEEDS, TextureID::PUMPKIN_SEEDS},
                  {ItemType::STRAWBERRY, TextureID::STRAWBERRY_NORMAL},
                  {ItemType::SPRING_ONION, TextureID::SPRING_ONION_NORMAL},
                  {ItemType::POTATO, TextureID::POTATO_NORMAL},
                  {ItemType::PUMPKIN, TextureID::PUMPKIN_NORMAL},
                  {ItemType::MILK, TextureID::MILK},
                  {ItemType::EGG, TextureID::EGG},
                  {ItemType::BED, TextureID::BED},
                  {ItemType::CHEST, TextureID::CHEST},
                  {ItemType::CHAIR, TextureID::CHAIR},
                  {ItemType::TABLE, TextureID::TABLE}}),

        names({{ItemType::NONE, "No product"},

               {ItemType::COW, "Cow"},
               {ItemType::CHICKEN, "Chicken"},

               {ItemType::PICKAXE, "Pickaxe"},
               {ItemType::SHOVEL, "Shovel"},
               {ItemType::SWORD, "Sword"},
               {ItemType::WATERING_CAN, "Watering Can"},

               {ItemType::COAL, "Coal"},
               {ItemType::LAPIS_LAZULI, "Lapis Lazuli"},
               {ItemType::SILVER, "Silver"},
               {ItemType::GOLD, "Gold"},

               {ItemType::STRAWBERRY_SEEDS, "Strawberry Seeds"},
               {ItemType::SPRING_ONION_SEEDS, "Spring Onion Seeds"},
               {ItemType::POTATO_SEEDS, "Potato Seeds"},
               {ItemType::PUMPKIN_SEEDS, "Pumpkin Seeds"},

               {ItemType::STRAWBERRY, "Strawberry"},
               {ItemType::SPRING_ONION, "Spring Onion"},
               {ItemType::POTATO, "Potato"},
               {ItemType::PUMPKIN, "Pumpkin"},

               {ItemType::MILK, "Milk"},
               {ItemType::EGG, "Egg"},

               {ItemType::CHEST, "Chest"},
               {ItemType::BED, "Bed"},
               {ItemType::TABLE, "Table"},
               {ItemType::CHAIR, "Chair"}}) {}

std::optional<TextureID> ItemMap::getTexture(ItemType type) const {
    if (type == ItemType::NONE) {
        return std::nullopt;
    }

    auto it = textures.find(type);
    if (it == textures.end()) {
        return std::nullopt;
    }

    return it->second;
}

const std::string& ItemMap::getName(ItemType type) const {
    static const std::string unknown_item = "Unknown item";
    auto it = names.find(type);
    return it != names.end() ? it->second : unknown_item;
}
