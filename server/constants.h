#ifndef CONSTANTS_H
#define CONSTANTS_H
#include "common/types_temp.h"

const int SHUT_RDWR = 2;
inline constexpr int PLAYER_REACH = 2;

inline constexpr char FARM_MAP_NAME[] = "farm";
inline constexpr char TOWN_MAP_NAME[] = "town";
inline constexpr char COMMUNITY_CENTER_MAP_NAME[] = "community_center";
inline constexpr char DUNGEON_MAP_PREFIX[] = "dungeon";

const char UNEXPECTED_ERROR[] = "Unexpected error\n";
const char ACCEPTOR_SHUTDOWN[] = "Acceptor shutdown\n";
const char SHUTDOWN_ERROR[] = "The socket has already shutdown";
const char CLOSING_CLIENT_ERROR[] = "The client has already closed the socket\n";
const char CLOSING_SOCKET_ERROR[] = "The socket is already closed";

#endif
