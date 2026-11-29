#include "item_map.h"

ItemMap::ItemMap():
        sheet_items({// verduras: fila -> cultivo, col 0 -> semilla, col 1 a 5 -> calidades
                     {ItemType::STRAWBERRY_SEEDS, {TextureID::CROP_ITEMS, 0, 0}},
                     {ItemType::SPRING_ONION_SEEDS, {TextureID::CROP_ITEMS, 0, 1}},
                     {ItemType::POTATO_SEEDS, {TextureID::CROP_ITEMS, 0, 2}},
                     {ItemType::PUMPKIN_SEEDS, {TextureID::CROP_ITEMS, 0, 3}},
                     {ItemType::STRAWBERRY, {TextureID::CROP_ITEMS, 1, 0, true}},
                     {ItemType::SPRING_ONION, {TextureID::CROP_ITEMS, 1, 1, true}},
                     {ItemType::POTATO, {TextureID::CROP_ITEMS, 1, 2, true}},
                     {ItemType::PUMPKIN, {TextureID::CROP_ITEMS, 1, 3, true}},

                     // minerales
                     {ItemType::COAL, {TextureID::MINERALS, 0, 0}},
                     {ItemType::LAPIS_LAZULI, {TextureID::MINERALS, 1, 0}},
                     {ItemType::SILVER, {TextureID::MINERALS, 2, 0}},
                     {ItemType::GOLD, {TextureID::MINERALS, 3, 0}},

                     // items
                     {ItemType::PICKAXE, {TextureID::TOOLS, 0, 0}},
                     {ItemType::WATERING_CAN, {TextureID::TOOLS, 1, 0}},
                     {ItemType::SHOVEL, {TextureID::TOOLS, 2, 0}},
                     {ItemType::SWORD, {TextureID::TOOLS, 3, 0}},

                     // animales
                     {ItemType::COW, {TextureID::ANIMALS, 0, 0}},
                     {ItemType::CHICKEN, {TextureID::ANIMALS, 1, 0}},

                     // muebles
                     {ItemType::CHEST, {TextureID::FURNITURE, 0, 0}},
                     {ItemType::BED, {TextureID::FURNITURE, 1, 0}},
                     {ItemType::CHAIR, {TextureID::FURNITURE, 2, 0}},
                     {ItemType::TABLE, {TextureID::FURNITURE, 3, 0}},
                     {ItemType::RUG, {TextureID::FURNITURE, 4, 0}},
                     {ItemType::PLANT, {TextureID::FURNITURE, 5, 0}},
                     {ItemType::TV, {TextureID::FURNITURE, 6, 0}},
                     {ItemType::BOOKSHELF, {TextureID::FURNITURE, 7, 0}},
                     {ItemType::POOL_TABLE, {TextureID::FURNITURE, 8, 0}},
                     {ItemType::STATUE, {TextureID::FURNITURE, 9, 0}},
                     {ItemType::TEDDY_BEAR, {TextureID::FURNITURE, 10, 0}},
                     {ItemType::TELESCOPE, {TextureID::FURNITURE, 11, 0}}}),

        // Todo despues pasan todos a uno solo
        solid_items({{ItemType::MILK, TextureID::MILK}, {ItemType::EGG, TextureID::EGG}}),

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
               {ItemType::CHAIR, "Chair"},
               {ItemType::RUG, "Rug"},
               {ItemType::PLANT, "Plant"},
               {ItemType::TV, "TV"},
               {ItemType::BOOKSHELF, "Bookshelf"},
               {ItemType::POOL_TABLE, "Pool Table"},
               {ItemType::STATUE, "Statue"},
               {ItemType::TEDDY_BEAR, "Teddy Bear"},
               {ItemType::TELESCOPE, "Telescope"}}) {}

std::optional<SpriteRef> ItemMap::getSprite(ItemType type, ItemQuality quality) const {
    const auto sheet_it = sheet_items.find(type);
    if (sheet_it != sheet_items.end()) {
        const SheetCell& cell = sheet_it->second;

        int col = cell.col;
        if (cell.by_quality) {
            col += static_cast<int>(quality);
        }
        return SpriteRef::sheet(cell.sheet, col, cell.row);
    }

    const auto solid_it = solid_items.find(type);
    if (solid_it != solid_items.end()) {
        return SpriteRef::solid(solid_it->second);
    }

    return std::nullopt;  // ItemType::NONE
}

const std::string& ItemMap::getName(ItemType type) const {
    static const std::string unknown_item = "Unknown item";
    auto it = names.find(type);
    return it != names.end() ? it->second : unknown_item;
}
