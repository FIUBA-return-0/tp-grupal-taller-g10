#ifndef TEXTURE_CATALOG_H
#define TEXTURE_CATALOG_H

#include <cstdint>

#include "texture_id.h"

struct TextureDef {
    TextureID id;
    const char* path;
    int frame_w = 0, frame_h = 0, frames = 1;
};

namespace TextureConstants {
constexpr uint16_t PLAYER_FRAME_W = 64;
constexpr uint16_t PLAYER_FRAME_H = 128;
constexpr uint16_t PLAYER_FRAMES = 4;
}  // namespace TextureConstants

inline constexpr TextureDef TEXTURE_CATALOG[] = {
        {TextureID::MISSING_TEXTURE, "assets/ui/missing_texture.png"},
        {TextureID::MAP_MOCK, "assets/maps/map_mock.png", 64, 128, 4},

        // tiles
        {TextureID::GRASS, "assets/tiles/grass.png"},
        {TextureID::FERTILIZED_DIRT, "assets/tiles/fertilized_dirt.png"},
        {TextureID::WATERED_DIRT, "assets/tiles/watered_dirt.png"},

        // jugador
        {TextureID::PLAYER_ACTIONS, "assets/player/sprites/player_actions.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::PLAYER_DOWN, "assets/player/sprites/player_down.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::PLAYER_UP, "assets/player/sprites/player_up.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::PLAYER_LEFT, "assets/player/sprites/player_left.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::PLAYER_RIGHT, "assets/player/sprites/player_right.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},

        // personalizacion jugador
        {TextureID::HAIRS, "assets/player/customization/hairs.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::SHIRTS, "assets/player/customization/shirts.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::PANTS, "assets/player/customization/pants.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::EXTRAS, "assets/player/customization/extras.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},

        // NPCs sprites
        {TextureID::NPC_PIERRE, "assets/npcs/sprites/npc_pierre.png"},
        {TextureID::NPC_CLINT, "assets/npcs/sprites/npc_clint.png"},
        {TextureID::NPC_MARNIE, "assets/npcs/sprites/npc_marnie.png"},
        {TextureID::NPC_ROBIN, "assets/npcs/sprites/npc_robin.png"},

        // NPCs retratos
        {TextureID::PICTURE_PIERRE, "assets/npcs/portraits/picture_pierre.png"},
        {TextureID::PICTURE_MARNIE, "assets/npcs/portraits/picture_marnie.png"},
        {TextureID::PICTURE_CLINT, "assets/npcs/portraits/picture_clint.png"},
        {TextureID::PICTURE_ROBIN, "assets/npcs/portraits/picture_robin.png"},

        // fondos
        {TextureID::MAIN_MENU_BACKGROUND, "assets/ui/backgrounds/main_menu_background.png"},
        {TextureID::CONNECTION_SCREEN_BACKGROUND,
         "assets/ui/backgrounds/connection_screen_background.png"},
        {TextureID::CUSTOMIZATION_SCREEN_BACKGROUND,
         "assets/ui/backgrounds/customization_screen_background.png"},
        {TextureID::PLAYER_CUSTOMIZATION_BACKGROUND,
         "assets/ui/backgrounds/player_customization_background.png"},
        {TextureID::CLOUD_SCREEN_BACKGROUND, "assets/ui/backgrounds/cloud_screen_background.png"},
        {TextureID::HOTBAR_BACKGROUND, "assets/ui/backgrounds/hotbar_background.png"},
        {TextureID::CHAT_BACKGROUND, "assets/ui/backgrounds/chat_background.png"},
        {TextureID::CHAT_IB_BACKGROUND, "assets/ui/backgrounds/chat_input_background.png"},
        {TextureID::SHOP_BACKGROUND, "assets/ui/backgrounds/shop_menu_background.png"},
        {TextureID::INPUT_BOX, "assets/ui/backgrounds/input_box.png"},

        // logos e iconos
        {TextureID::LOGO_BIG, "assets/ui/logos/logo_big.png"},
        {TextureID::COIN, "assets/ui/icons/coin.png"},

        // botones
        {TextureID::BUTTON_CONNECT, "assets/ui/buttons/button_connect.png"},
        {TextureID::BUTTON_NEW, "assets/ui/buttons/button_new.png"},
        {TextureID::BUTTON_LOAD, "assets/ui/buttons/button_load.png"},
        {TextureID::BUTTON_COOP, "assets/ui/buttons/button_coop.png"},
        {TextureID::BUTTON_EXIT, "assets/ui/buttons/button_exit.png"},
        {TextureID::BUTTON_LEFT, "assets/ui/buttons/button_left.png"},
        {TextureID::BUTTON_RIGHT, "assets/ui/buttons/button_right.png"},
        {TextureID::BUTTON_OK, "assets/ui/buttons/button_ok.png"},
        {TextureID::BUTTON_BACK, "assets/ui/buttons/button_back.png"},
        {TextureID::BUTTON_CONFIRM, "assets/ui/buttons/confirm.png"},
        {TextureID::BUTTON_CANCEL, "assets/ui/buttons/cancel.png"},

        // barras
        {TextureID::HEALTH_BAR, "assets/ui/bars/health_bar.png"},
        {TextureID::ENERGY_BAR, "assets/ui/bars/energy_bar.png"},
        {TextureID::CLOCK, "assets/ui/bars/clock.png"},
        {TextureID::CLOCK_HAND, "assets/ui/bars/clock_hand.png"},

        // herramientas
        {TextureID::PICKAXE, "assets/items/tools/pickaxe.png"},
        {TextureID::SHOVEL, "assets/items/tools/shovel.png"},
        {TextureID::SWORD, "assets/items/tools/sword.png"},

        // semillas
        {TextureID::STRAWBERRY_SEEDS, "assets/items/seeds/strawberry_seeds.png"},
        {TextureID::SPRING_ONION_SEEDS, "assets/items/seeds/spring_onion_seeds.png"},
        {TextureID::POTATO_SEEDS, "assets/items/seeds/potato_seeds.png"},
        {TextureID::PUMPKIN_SEEDS, "assets/items/seeds/pumpkin_seeds.png"},

        // plantas
        {TextureID::STRAWBERRY_VIEW, "assets/crops/strawberry.png", 16, 16, 3},
        {TextureID::SPRING_ONION_VIEW, "assets/crops/spring_onion.png", 16, 16, 3},
        {TextureID::POTATO_VIEW, "assets/crops/potato.png", 16, 16, 3},
        {TextureID::PUMPKIN_VIEW, "assets/crops/pumpkin.png", 16, 16, 3},

        // animales item
        {TextureID::COW, "assets/items/animals/cow.png"},
        {TextureID::CHICKEN, "assets/items/animals/chicken.png"},

        // animales view
        {TextureID::COW_VIEW, "assets/animals/cow.png", 32, 32, 4},
        {TextureID::CHICKEN_VIEW, "assets/animals/chicken.png", 16, 16, 4},

        // muebles
        {TextureID::CHEST, "assets/items/furniture/chest.png"},
        {TextureID::CHAIR, "assets/items/furniture/chair.png"},
        {TextureID::TABLE, "assets/items/furniture/table.png"}};

#endif
