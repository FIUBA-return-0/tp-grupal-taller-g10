#include "item_texture_map.h"

ItemTextureMap::ItemTextureMap():
        textures({{ItemType::PICKAXE, TextureID::PICKAXE},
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
                  {ItemType::STRAWBERRY, TextureID::STRAWBERRY},
                  {ItemType::SPRING_ONION, TextureID::SPRING_ONION},
                  {ItemType::POTATO, TextureID::POTATO},
                  {ItemType::PUMPKIN, TextureID::PUMPKIN},
                  {ItemType::MILK, TextureID::MILK},
                  {ItemType::EGG, TextureID::EGG},
                  {ItemType::CHEST, TextureID::CHEST}}) {}

std::optional<TextureID> ItemTextureMap::get(ItemType type) const {
    if (type == ItemType::NONE) {
        return std::nullopt;
    }

    auto it = textures.find(type);
    if (it == textures.end()) {
        return std::nullopt;
    }

    return it->second;
    // return it == textures.end() ? std::nullopt : it->second;
}
