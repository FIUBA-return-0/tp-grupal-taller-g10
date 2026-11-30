#include "decorations.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <stdexcept>

#include "server/messages.h"

#include "constants.h"

bool PlacedDecoration::covers(const position_t& pos) const {
    return pos.x >= origin.x && pos.x < origin.x + config.width && pos.y >= origin.y &&
           pos.y < origin.y + config.height;
}

std::vector<PlacedDecoration>::const_iterator Decorations::findAt(const position_t& pos) const {
    return std::ranges::find_if(placed, [&](const auto& deco) { return deco.covers(pos); });
}

void Decorations::place(Map& map, const DecorationConfig& config, const position_t& origin,
                        const uint32_t id, const std::vector<position_t>& occupied,
                        const std::optional<std::string>& owner) {
    for (int dx = 0; dx < config.width; ++dx) {
        for (int dy = 0; dy < config.height; ++dy) {
            const position_t cell{origin.x + dx, origin.y + dy};
            // can_move descarta paredes, objetos del mapa y muebles solidos
            if (!map.can_move(cell))
                throw std::invalid_argument(NO_SPACE_FOR_DECORATION);
            // los muebles no solidos (alfombras) no bloquean el mapa, se chequean aparte
            if (hasAt(cell))
                throw std::invalid_argument(DECORATION_ALREADY_THERE);
            if (std::ranges::find(occupied, cell) != occupied.end())
                throw std::invalid_argument(SOMETHING_IN_THE_WAY);
        }
    }

    if (config.solid)
        map.block(origin, config.width, config.height);
    placed.push_back({id, config, origin, owner});
    if (config.type == ItemType::CHEST)
        chests.emplace(id, Chest());
}

ItemType Decorations::remove(Map& map, const position_t& pos) {
    const auto it = findAt(pos);
    if (it == placed.end())
        throw std::invalid_argument(NO_DECORATION_THERE);

    if (it->config.type == ItemType::CHEST) {
        if (!chests.at(it->id).isEmpty())
            throw std::invalid_argument(CHEST_NOT_EMPTY);
        chests.erase(it->id);
    }

    if (it->config.solid)
        map.unblock(it->origin, it->config.width, it->config.height);
    const ItemType type = it->config.type;
    placed.erase(it);
    return type;
}

void Decorations::ensureRemovable(const position_t& pos, const std::string& username) const {
    const auto it = findAt(pos);
    if (it == placed.end())
        throw std::invalid_argument(NO_DECORATION_THERE);
    if (it->owner && *it->owner != username)
        throw std::invalid_argument(DECORATION_OF_ANOTHER_PLAYER);
    if (it->config.type == ItemType::CHEST && !chests.at(it->id).isEmpty())
        throw std::invalid_argument(CHEST_NOT_EMPTY);
}

bool Decorations::isNextToBedOf(const std::string& username, const position_t& pos) const {
    return std::ranges::any_of(placed, [&](const PlacedDecoration& deco) {
        if (deco.config.type != ItemType::BED || deco.owner != username)
            return false;
        const int last_x = deco.origin.x + deco.config.width - 1;
        const int last_y = deco.origin.y + deco.config.height - 1;
        const int dx = std::max({deco.origin.x - pos.x, 0, pos.x - last_x});
        const int dy = std::max({deco.origin.y - pos.y, 0, pos.y - last_y});
        return dx <= PLAYER_REACH && dy <= PLAYER_REACH;
    });
}

bool Decorations::hasAt(const position_t& pos) const { return findAt(pos) != placed.end(); }

ItemType Decorations::typeAt(const position_t& pos) const {
    const auto it = findAt(pos);
    if (it == placed.end())
        throw std::invalid_argument(NO_DECORATION_THERE);
    return it->config.type;
}

void Decorations::getState(FullState& full_state) const {
    for (const auto& deco: placed) {
        full_state.decorations.push_back(decoration_t{deco.id, deco.config.type, deco.origin,
                                                      deco.config.width, deco.config.height});
    }
}

bool Decorations::hasTypeAt(const position_t& pos, ItemType type) const {
    const auto it = findAt(pos);
    return it != placed.end() && it->config.type == type;
}

Chest& Decorations::chestAt(const position_t& pos) {
    const auto it = findAt(pos);
    if (it == placed.end() || it->config.type != ItemType::CHEST)
        throw std::invalid_argument(NO_CHEST_THERE);
    return chests.at(it->id);
}

std::vector<DecorationData> Decorations::data() const {
    std::vector<DecorationData> result;
    result.reserve(placed.size());
    std::ranges::transform(placed, std::back_inserter(result), [this](const PlacedDecoration& d) {
        DecorationData saved{d.config.type, d.origin, d.owner, {}};
        if (const auto chest = chests.find(d.id); chest != chests.end()) {
            const auto& items = chest->second.getItems();
            for (uint8_t i = 0; i < items.size(); ++i) {
                if (items[i].quantity.value_or(0) > 0) {
                    saved.chest_items.emplace_back(i, items[i]);
                }
            }
        }
        return saved;
    });
    return result;
}

void Decorations::restore(Map& map, const std::map<ItemType, DecorationConfig>& configs,
                          const std::vector<DecorationData>& saved, IdGenerator& ids) {
    for (const auto& deco: saved) {
        const auto cfg = configs.find(deco.type);
        if (cfg == configs.end()) {
            std::cerr << DECORATION_DISCARDED_TYPE << int(deco.type) << DECORATION_WITHOUT_CONFIG
                      << std::endl;
            continue;
        }
        const uint32_t id = ids.next();
        try {
            place(map, cfg->second, deco.origin, id, {}, deco.owner);
        } catch (const std::invalid_argument& e) {
            std::cerr << DECORATION_DISCARDED_AT << deco.origin.x << ", " << deco.origin.y
                      << "): " << e.what() << std::endl;
            continue;
        }
        if (const auto chest = chests.find(id); chest != chests.end()) {
            for (const auto& [index, item]: deco.chest_items) {
                chest->second.restoreItem(index, item);
            }
        }
    }
}

std::optional<position_t> Decorations::spotNextToBedOf(const std::string& username,
                                                       const Map& map) const {
    const auto bed = std::ranges::find_if(placed, [&](const PlacedDecoration& deco) {
        return deco.config.type == ItemType::BED && deco.owner == username;
    });
    if (bed == placed.end())
        return std::nullopt;

    for (int y = bed->origin.y - 1; y <= bed->origin.y + bed->config.height; ++y) {
        for (int x = bed->origin.x - 1; x <= bed->origin.x + bed->config.width; ++x) {
            const position_t cell{x, y};
            if (!bed->covers(cell) && map.can_move(cell))
                return cell;
        }
    }
    return std::nullopt;
}
