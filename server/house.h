#ifndef HOUSE_H
#define HOUSE_H

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "decorations.h"
#include "map.h"

// interior de un edificio. Las casas de la granja son de todos: cualquiera puede decorarlas, y lo
// que tiene dueno es cada mueble (por ejemplo la cama). Los interiores de los NPCs no se decoran
class House {
private:
    Map map;
    Decorations decorations;
    bool decoratable;

public:
    House(const map_t& map_data, const editor::Catalog& catalog, bool decoratable);

    bool isDecoratable() const;

    Map* getMap();
    const Map* getMap() const;
    const map_t& getMapInfo() const;
    void getState(FullState& state);

    position_t move(Player& player, int16_t dx, int16_t dy);
    void dropItem(const position_t& pos, const dropped_item_t& item);

    HouseData data() const;
    void restore(const std::map<ItemType, DecorationConfig>& configs, const HouseData& saved,
                 IdGenerator& ids);

    void placeDecoration(const DecorationConfig& config, const position_t& pos, uint32_t id,
                         const std::vector<position_t>& occupied, const std::string& owner);
    void ensureRemovable(const position_t& pos, const std::string& username) const;
    bool isNextToBedOf(const std::string& username, const position_t& pos) const;
    // primera celda libre al lado de la cama de username en esta casa, si tiene una
    std::optional<position_t> spotNextToBedOf(const std::string& username) const;
    ItemType removeDecoration(const position_t& pos);
    bool hasDecoration(const position_t& pos) const;
    ItemType decorationAt(const position_t& pos) const;
    bool hasChest(const position_t& pos) const;
    Chest& chestAt(const position_t& pos);
};

#endif
