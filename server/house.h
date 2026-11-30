#ifndef HOUSE_H
#define HOUSE_H

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "decoratable.h"
#include "map.h"

// interior de un edificio. Las casas de la granja son de todos: cualquiera puede decorarlas, y lo
// que tiene dueno es cada mueble (por ejemplo la cama). Los interiores de los NPCs no se decoran
class House: public Decoratable {
private:
    Map map;
    bool decoratable;

protected:
    Map& decoratedMap() override;
    const Map& decoratedMap() const override;

public:
    House(const House&) = delete;
    House& operator=(const House&) = delete;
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
};

#endif
