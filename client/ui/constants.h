#ifndef UI_CONSTANTS_H
#define UI_CONSTANTS_H

#include <string>
#include <unordered_set>

#include <SDL2pp/SDL2pp.hh>

namespace UIConstants {
constexpr int SCREEN_WIDTH = 1920;
constexpr int SCREEN_HEIGHT = 1080;

constexpr int TILE_WIDTH = 16;
constexpr int TILE_HEIGHT = 16;

constexpr int BUTTON_WIDTH = 173;
constexpr int BUTTON_HEIGHT = 135;

inline const std::unordered_set<std::string> POI_IDS = {"community_center", "house_pierre",
                                                        "house_marnie",     "house_robin",
                                                        "house_clint",      "dungeon_entrance"};

const char default_port[] = "25565";
}  // namespace UIConstants

namespace UIColors {
inline const SDL2pp::Color WHITE(255, 255, 255, 255);
inline const SDL2pp::Color BLACK(0, 0, 0, 255);
inline const SDL2pp::Color BROWN_TEXT(80, 40, 10, 255);

inline const SDL2pp::Color MENU_BACKDROP(26, 13, 5, 153);
inline const SDL2pp::Color MENU_BACKDROP_DARK(26, 13, 5, 200);
inline const SDL2pp::Color NOTICE_BACKDROP(25, 25, 25, 200);
}  // namespace UIColors

#endif
