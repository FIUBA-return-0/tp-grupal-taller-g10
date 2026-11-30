#ifndef UI_CONSTANTS_H
#define UI_CONSTANTS_H

#include <string>
#include <unordered_set>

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
}  // namespace UIConstants

#endif
