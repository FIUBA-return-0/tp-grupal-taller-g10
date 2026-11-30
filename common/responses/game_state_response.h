
#ifndef GAME_STATE_RESPONSE_H
#define GAME_STATE_RESPONSE_H
#include <memory>
#include <string>
#include <tuple>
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
    std::unordered_map<std::string, std::tuple<position_t, PlayerState>> visible_players;
    const std::vector<std::tuple<std::string, std::string, position_t>> players;
    const daytime_t time;
    const std::vector<std::shared_ptr<enemy_t>> enemies;
    const std::vector<animal_t> animals;
    const FarmAnimalCounts farm_animals;
    const std::vector<std::pair<position_t, dropped_item_t>> drops;
    const std::vector<projectile_t> projectiles;
    const std::vector<decoration_t> decorations;
    const std::vector<mineral_t> minerals;
    const std::vector<npc_t> npcs;
    const DayPhase dayphase;
    const std::string map_name;

    std::vector<char> parse() override;

    explicit GameStateResponse(const FullState& full_state);
    static std::shared_ptr<GameStateResponse> fromProtocol(Protocol& protocol);

    void accept(ResponseVisitor& visitor) const override;

    ~GameStateResponse() override = default;
};

#endif
