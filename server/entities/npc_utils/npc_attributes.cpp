#include "npc_attributes.h"

#include <optional>
#include <stdexcept>

#include "../../utils/configuration.h"

NPCAttributes::NPCAttributes(std::string name, Catalog catalog,
                             const std::set<std::string>& commands):
        name(name), catalog(catalog), commands(commands) {}

NPCAttributes NPCAttributes::attributesOf(NPCType t, const std::map<NPCType, NPCConfig>& npcs) {
    const NPCConfig& cfg = npcs.at(t);

    Catalog c;
    for (const auto& item: cfg.items) {
        c.add(item);
    }
    return {cfg.name, c, cfg.commands};
}
