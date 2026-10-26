#include "npc_attributes.h"

#include <optional>
#include <stdexcept>

// valores hardcodeados, los precios de los productos salen del `.toml`

NPCAttributes attributesOf(NPCType t) {
    switch (t) {
        case NPCType::Marnie: {
            Catalog c;
            c.add({Category::Animal, "chicken", 800, 400});
            c.add({Category::Animal, "cow", 1500, 750});
            return {"Marnie",
                    c,
                    {"consultar-catalogo", "comprar <producto> <cantidad>",
                     "vender <producto> <cantidad>"}};
        }
        case NPCType::Pierre: {
            Catalog c;
            c.add({Category::Seed, "strawberry seeds", 10, std::nullopt});
            c.add({Category::Seed, "green onion seeds", 25, std::nullopt});
            c.add({Category::Seed, "potato seeds", 15, std::nullopt});
            c.add({Category::Seed, "pumpkin seeds", 20, std::nullopt});
            c.add({Category::Crop, "strawberry", std::nullopt, 40});
            c.add({Category::Crop, "green onion", std::nullopt, 60});
            c.add({Category::Crop, "potato", std::nullopt, 50});
            c.add({Category::Crop, "pumpkin", std::nullopt, 55});
            c.add({Category::AnimalProducts, "eggs", std::nullopt, 40});
            c.add({Category::AnimalProducts, "milk", std::nullopt, 35});
            return {"Pierre",
                    c,
                    {"consultar-catalogo", "comprar <producto> <cantidad>",
                     "vender <producto> <cantidad>"}};
        }
        case NPCType::Clint: {
            Catalog c;
            c.add({Category::Mineral, "coal", std::nullopt, 25});
            c.add({Category::Mineral, "lapislazuli", std::nullopt, 125});
            c.add({Category::Mineral, "silver", std::nullopt, 250});
            c.add({Category::Mineral, "gold", std::nullopt, 750});
            return {"Clint", c, {"consultar-catalogo", "vender <producto> <cantidad>"}};
        }
        case NPCType::Robin: {
            Catalog c;
            c.add({Category::Decoration, "green sofa", 300, std::nullopt});
            c.add({Category::Decoration, "tiny lamp", 100, std::nullopt});
            c.add({Category::Decoration, "wooden table", 225, std::nullopt});
            c.add({Category::Decoration, "chest", 70, std::nullopt});
            c.add({Category::Decoration, "white cushions", 60, std::nullopt});
            c.add({Category::Decoration, "brown curtains", 180, std::nullopt});
            c.add({Category::Decoration, "wooden wardrobe", 270, std::nullopt});
            return {"Robin", c, {"consultar-catalogo", "comprar <producto> <cantidad>"}};
        }
    }
    throw std::logic_error("NPCType inválido");
}
