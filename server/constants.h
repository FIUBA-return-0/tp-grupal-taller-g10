#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <cstdint>

#include "common/types_temp.h"

constexpr int SHUT_RDWR = 2;
inline constexpr int PLAYER_REACH = 2;
inline constexpr int SENDER_BOUND = 128;
inline constexpr int RECEIVER_BOUND = 256;

inline constexpr char FARM_MAP_NAME[] = "farm";
inline constexpr char TOWN_MAP_NAME[] = "town";
inline constexpr char COMMUNITY_CENTER_MAP_NAME[] = "community_center";
inline constexpr char DUNGEON_MAP_PREFIX[] = "dungeon";

inline constexpr char FERTILIZED_EARTH_TILE[] = "fertilized_earth";
inline constexpr char WATERED_EARTH_TILE[] = "watered_earth";

inline constexpr char AVAILABLE_MAPS_DIR[] = "./maps/available";
inline constexpr char PARTIES_DIR[] = "./parties";
inline constexpr char CONFIG_FILE[] = "config.toml";
inline constexpr char PERSISTENCE_FILE[] = "persistence.toml";
inline constexpr char MAP_FILE_EXTENSION[] = ".json";
inline constexpr char PARTY_FILE_EXTENSION[] = ".toml";
inline constexpr char PARTY_CODE_PREFIX[] = "P";

inline constexpr char QUIT_COMMAND[] = "q";

inline constexpr char NPC_SELL_COMMAND[] = "comprar";
inline constexpr char NPC_BUY_COMMAND[] = "vender";

inline constexpr int64_t SERVER_FPS = 60;
inline constexpr int64_t FRAME_DURATION_US = 1'000'000 / SERVER_FPS;
inline constexpr int64_t PLAYER_STEP_INTERVAL_US = 150'000;

inline constexpr int PERCENT_SCALE = 100;

inline constexpr uint8_t STATUS_OK = 0;
inline constexpr uint8_t STATUS_ERROR = 1;

inline constexpr uint8_t CROP_STAGE_SEED = 0;
inline constexpr uint8_t CROP_STAGE_GROWING = 1;
inline constexpr uint8_t CROP_STAGE_READY = 2;

inline constexpr uint8_t BASE_PRICE_PERCENT = 100;
inline constexpr uint8_t MARKET_BONUS_BUY_PERCENT = 50;
inline constexpr uint8_t MARKET_BONUS_SELL_PERCENT = 200;

#endif
