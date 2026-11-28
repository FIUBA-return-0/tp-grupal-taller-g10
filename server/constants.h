#ifndef CONSTANTS_H
#define CONSTANTS_H
#include "common/types_temp.h"

const int SHUT_RDWR = 2;
inline constexpr int PLAYER_REACH = 2;
inline constexpr int SENDER_BOUND = 128;
inline constexpr int RECEIVER_BOUND = 256;

const char UNEXPECTED_ERROR[] = "Unexpected error\n";
const char ACCEPTOR_SHUTDOWN[] = "Acceptor shutdown\n";
const char SHUTDOWN_ERROR[] = "The socket has already shutdown";
const char CLOSING_CLIENT_ERROR[] = "The client has already closed the socket\n";
const char CLOSING_SOCKET_ERROR[] = "The socket is already closed";

#endif
