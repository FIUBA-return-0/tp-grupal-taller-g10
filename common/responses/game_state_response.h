
#ifndef GAME_STATE_RESPONSE_H
#define GAME_STATE_RESPONSE_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "client/network/response_visitor.h"
#include "common/configuration_structs.h"
#include "common/opcodes.h"
#include "common/parseable.h"
#include "common/protocol.h"
#include "common/types_temp.h"
#include "common/utils/buffer_constructor.h"

#include "response.h"

class GameStateResponse: public IResponse, public IParseable {
public:
    std::unordered_map<std::string, position_t> players;
    const daytime_t time;
    const std::vector<std::shared_ptr<enemy_t>> enemies;
    const std::vector<animal_t> animals;
    const std::vector<std::pair<position_t, dropped_item_t>> drops;

    std::vector<char> parse() override;

    GameStateResponse(const std::unordered_map<std::string, position_t>& players, daytime_t daytime,
                      const std::vector<std::shared_ptr<enemy_t>>& enemies,
                      const std::vector<animal_t>& animals,
                      const std::vector<std::pair<position_t, dropped_item_t>>& drops);
    static std::shared_ptr<GameStateResponse> fromProtocol(Protocol& protocol);

    void accept(ResponseVisitor& visitor) const override;

    ~GameStateResponse() override = default;
};

#endif
