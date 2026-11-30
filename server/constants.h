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

inline constexpr int64_t SERVER_FPS = 60;
inline constexpr int64_t FRAME_DURATION_US = 1'000'000 / SERVER_FPS;
inline constexpr int64_t PLAYER_STEP_INTERVAL_US = 150'000;

inline constexpr uint8_t BASE_PRICE_PERCENT = 100;
inline constexpr uint8_t MARKET_BONUS_BUY_PERCENT = 50;
inline constexpr uint8_t MARKET_BONUS_SELL_PERCENT = 200;

constexpr char UNEXPECTED_ERROR[] = "Unexpected error\n";
constexpr char ACCEPTOR_SHUTDOWN[] = "Acceptor shutdown\n";
constexpr char SHUTDOWN_ERROR[] = "The socket has already shutdown";
constexpr char CLOSING_CLIENT_ERROR[] = "The client has already closed the socket\n";
constexpr char CLOSING_SOCKET_ERROR[] = "The socket is already closed";

#endif
