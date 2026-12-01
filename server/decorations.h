#ifndef DECORATIONS_H
#define DECORATIONS_H

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "../common/configuration_structs.h"
#include "../common/types_temp.h"
#include "utils/id_generator.h"

#include "chest.h"
#include "persistence_structs.h"

struct PlacedDecoration {
    uint32_t id;
    DecorationConfig config;
    position_t origin;
    std::optional<std::string> owner;

    [[nodiscard]] bool covers(const position_t& pos) const;
};

class Decorations {
    std::vector<PlacedDecoration> placed;
    std::unordered_map<uint32_t, Chest> chests;

    [[nodiscard]] std::vector<PlacedDecoration>::const_iterator findAt(const position_t& pos) const;

public:
    void place(Map& map, const DecorationConfig& config, const position_t& origin, uint32_t id,
               const std::vector<position_t>& occupied,
               const std::optional<std::string>& owner = std::nullopt);
    void ensureRemovable(const position_t& pos, const std::string& username) const;
    ItemType remove(Map& map, const position_t& pos);

    [[nodiscard]] bool hasAt(const position_t& pos) const;
    [[nodiscard]] bool isNextToBedOf(const std::string& username, const position_t& pos) const;

    [[nodiscard]] std::optional<position_t> spotNextToBedOf(const std::string& username,
                                                            const Map& map) const;
    [[nodiscard]] ItemType typeAt(const position_t& pos) const;
    Chest& chestAt(const position_t& pos);
    void getState(FullState& full_state) const;
    [[nodiscard]] bool hasTypeAt(const position_t& pos, ItemType type) const;

    [[nodiscard]] std::vector<DecorationData> data() const;
    // vuelve a colocar los muebles guardados con ids nuevos; los que ya no entran se descartan
    void restore(Map& map, const std::map<ItemType, DecorationConfig>& configs,
                 const std::vector<DecorationData>& saved, IdGenerator& ids);
};

#endif
