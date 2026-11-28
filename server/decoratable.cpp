#include "decoratable.h"

#include <utility>

void Decoratable::placeDecoration(const DecorationConfig& config, const position_t& pos,
                                  const uint32_t id, std::vector<position_t> occupied,
                                  const std::string& owner) {
    const auto others = occupiedByOthers();
    occupied.insert(occupied.end(), others.begin(), others.end());
    decorations.place(decoratedMap(), config, pos, id, occupied, owner);
}

void Decoratable::ensureRemovable(const position_t& pos, const std::string& username) const {
    decorations.ensureRemovable(pos, username);
}

ItemType Decoratable::removeDecoration(const position_t& pos) {
    return decorations.remove(decoratedMap(), pos);
}

bool Decoratable::hasDecoration(const position_t& pos) const { return decorations.hasAt(pos); }

ItemType Decoratable::decorationAt(const position_t& pos) const { return decorations.typeAt(pos); }

bool Decoratable::hasTypeAt(const position_t& pos, ItemType type) const {
    return decorations.hasTypeAt(pos, type);
}

Chest& Decoratable::chestAt(const position_t& pos) { return decorations.chestAt(pos); }

bool Decoratable::isNextToBedOf(const std::string& username, const position_t& pos) const {
    return decorations.isNextToBedOf(username, pos);
}

std::optional<position_t> Decoratable::spotNextToBedOf(const std::string& username) const {
    return decorations.spotNextToBedOf(username, decoratedMap());
}
