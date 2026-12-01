#ifndef TEXTURE_CATALOG_H
#define TEXTURE_CATALOG_H

#include <cstdint>

#include "texture_id.h"

// frame_w / frame_h = 0 ->  imagen suelta
// frame_w / frame_h > 0 -> spritesheet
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

        // items
        {TextureID::CROP_ITEMS, "assets/items/crops.png", 16, 16, 6},
        {TextureID::MINERALS, "assets/items/minerals.png", 16, 16, 4},
        {TextureID::TOOLS, "assets/items/tools.png", 18, 18, 4},
        {TextureID::ANIMALS, "assets/items/animals.png", 52, 52, 2},
        {TextureID::FURNITURE, "assets/items/furniture.png", 96, 96, 12},
        {TextureID::EGG, "assets/items/egg.png", 10, 11, 1},
        {TextureID::MILK, "assets/items/milk.png", 10, 12, 1},

        // world
        {TextureID::TILES, "assets/world/tiles.png", 16, 16, 3},
        {TextureID::OBJECTS, "assets/world/objects.png"},
        {TextureID::ORES, "assets/world/ores.png", 32, 32, 3},

        {TextureID::STRAWBERRY_VIEW, "assets/world/crops_growth/strawberry.png", 16, 32, 5},
        {TextureID::SPRING_ONION_VIEW, "assets/world/crops_growth/spring_onion.png", 16, 32, 5},
        {TextureID::POTATO_VIEW, "assets/world/crops_growth/potato.png", 16, 32, 6},
        {TextureID::PUMPKIN_VIEW, "assets/world/crops_growth/pumpkin.png", 16, 32, 6},

        {TextureID::COW_VIEW, "assets/world/animals/cow.png", 32, 32, 4},
        {TextureID::CHICKEN_VIEW, "assets/world/animals/chicken.png", 32, 32, 4},

        // monsters
        {TextureID::SKELETON_VIEW, "assets/characters/enemies/skeleton.png", 48, 48, 17},
        {TextureID::ORC_VIEW, "assets/characters/enemies/orc.png", 48, 48, 8},
        {TextureID::VAMPIRE_VIEW, "assets/characters/enemies/vampire.png", 48, 48, 16},
        {TextureID::SKULL_VIEW, "assets/characters/enemies/skull.png", 48, 48, 4},
        {TextureID::FLAMES, "assets/characters/enemies/flames.png", 16, 16, 1},

        // characters
        {TextureID::PLAYER_ACTIONS, "assets/characters/player/player_actions.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},

        {TextureID::HAIRS, "assets/characters/customization/hairs.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::SHIRTS, "assets/characters/customization/shirts.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::PANTS, "assets/characters/customization/pants.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},
        {TextureID::EXTRAS, "assets/characters/customization/extras.png",
         TextureConstants::PLAYER_FRAME_W, TextureConstants::PLAYER_FRAME_H,
         TextureConstants::PLAYER_FRAMES},

        {TextureID::NPCS, "assets/characters/npcs/npcs.png", 64, 128, 4},
        {TextureID::NPC_PORTRAITS, "assets/characters/npcs/portraits.png", 128, 128, 4},

        // ui
        {TextureID::MAIN_MENU_BACKGROUND, "assets/ui/backgrounds/main_menu_background.png"},
        {TextureID::CONNECTION_SCREEN_BACKGROUND,
         "assets/ui/backgrounds/connection_screen_background.png"},
        {TextureID::CUSTOMIZATION_SCREEN_BACKGROUND,
         "assets/ui/backgrounds/customization_screen_background.png"},
        {TextureID::PLAYER_CUSTOMIZATION_BACKGROUND,
         "assets/ui/backgrounds/player_customization_background.png"},
        {TextureID::CLOUD_SCREEN_BACKGROUND, "assets/ui/backgrounds/cloud_screen_background.png"},
        {TextureID::HOTBAR_BACKGROUND, "assets/ui/backgrounds/hotbar_background.png"},
        {TextureID::CHEST_BACKGROUND, "assets/ui/backgrounds/chest_background.png"},
        {TextureID::CHAT_BACKGROUND, "assets/ui/backgrounds/chat_background.png"},
        {TextureID::CHAT_IB_BACKGROUND, "assets/ui/backgrounds/chat_input_background.png"},
        {TextureID::SHOP_BACKGROUND, "assets/ui/backgrounds/shop_menu_background.png"},
        {TextureID::PAPER_BACKGROUND, "assets/ui/backgrounds/paper_background.png"},
        {TextureID::MAP_SELECTOR_BACKGROUND, "assets/ui/backgrounds/map_selector_background.png"},
        {TextureID::GAME_OVER_BACKGROUND, "assets/ui/backgrounds/game_over_background.png"},
        {TextureID::MINIMAP_BACKGROUND, "assets/ui/backgrounds/minimap_background.png"},
        {TextureID::INPUT_BOX, "assets/ui/backgrounds/input_box.png"},

        {TextureID::LOGO_BIG, "assets/ui/logos/logo_big.png"},
        {TextureID::COIN, "assets/ui/icons/coin.png"},
        {TextureID::ICON_ALERT, "assets/ui/icons/icon_alert.png"},
        {TextureID::ICON_CHAT, "assets/ui/icons/icon_chat.png"},
        {TextureID::TICK_BOX_PENCIL_FALSE, "assets/ui/icons/tickbox_pencil_false.png"},
        {TextureID::TICK_BOX_PENCIL_TRUE, "assets/ui/icons/tickbox_pencil_true.png"},
        {TextureID::TICK_BOX_UI_FALSE, "assets/ui/icons/tickbox_ui_false.png"},
        {TextureID::TICK_BOX_UI_TRUE, "assets/ui/icons/tickbox_ui_true.png"},

        {TextureID::BUTTON_CONNECT, "assets/ui/buttons/button_connect.png"},
        {TextureID::BUTTON_NEW, "assets/ui/buttons/button_new.png"},
        {TextureID::BUTTON_JOIN, "assets/ui/buttons/button_join.png"},
        {TextureID::BUTTON_EXIT, "assets/ui/buttons/button_exit.png"},
        {TextureID::BUTTON_LEFT, "assets/ui/buttons/button_left.png"},
        {TextureID::BUTTON_RIGHT, "assets/ui/buttons/button_right.png"},
        {TextureID::BUTTON_OK, "assets/ui/buttons/button_ok.png"},
        {TextureID::BUTTON_BACK, "assets/ui/buttons/button_back.png"},
        {TextureID::BUTTON_CONFIRM, "assets/ui/buttons/confirm.png"},
        {TextureID::BUTTON_CANCEL, "assets/ui/buttons/cancel.png"},
        {TextureID::BUTTON_REPAIR, "assets/ui/buttons/button_repair.png"},
        {TextureID::BUTTON_DONATE, "assets/ui/buttons/button_donate.png"},
        {TextureID::BUTTON_SELECT_MAP, "assets/ui/buttons/select_map.png"},
        {TextureID::BUTTON_KEEP_PLAYING, "assets/ui/buttons/keep_playing_button.png"},
        {TextureID::BUTTON_RETURN_MAIN_MENU, "assets/ui/buttons/return_to_main_menu_button.png"},

        // pause menu
        {TextureID::PAUSE_MENU_EXIT, "assets/ui/buttons/pause_menu_exit.png"},
        {TextureID::PAUSE_MENU_SETTINGS, "assets/ui/buttons/pause_menu_settings.png"},
        {TextureID::PAUSE_MENU_RESUME, "assets/ui/buttons/pause_menu_resume.png"},

        {TextureID::HEALTH_BAR, "assets/ui/bars/health_bar.png"},
        {TextureID::ENERGY_BAR, "assets/ui/bars/energy_bar.png"},
        {TextureID::CLOCK, "assets/ui/bars/clock.png"},
        {TextureID::CLOCK_HAND, "assets/ui/bars/clock_hand.png"},

        // font digits
        {TextureID::SLOT_DIGITS, "assets/fonts/slot_digits.png", 5, 7, 10},
        {TextureID::GOLD_DIGITS, "assets/fonts/gold_digits.png", 5, 7, 10}};

#endif
