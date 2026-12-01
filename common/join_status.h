#ifndef JOIN_STATUS_H
#define JOIN_STATUS_H

#include <cstdint>

enum class JoinStatus : uint8_t { NOT_FOUND = 0, ALREADY_JOINED = 1, NOT_JOINED = 2, FULL = 3 };

#endif
