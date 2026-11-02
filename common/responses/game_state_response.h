#ifndef GAME_STATE_RESPONSE_H
#define GAME_STATE_RESPONSE_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"

class GameStateResponse: public IParseable {
public:
    std::unordered_map<std::string, position_t> players;
    const daytime_t time;

    GameStateResponse(const std::unordered_map<std::string, position_t>& players,
                      daytime_t daytime);
    std::vector<char> parse() override;
    static std::shared_ptr<GameStateResponse> fromProtocol(Protocol& protocol);
    ~GameStateResponse() override = default;
};

#endif
