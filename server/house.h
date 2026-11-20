#ifndef HOUSE_H
#define HOUSE_H

#include <memory>
#include <string>
#include <utility>

#include "map.h"

class House {
private:
    Map map;
    std::unique_ptr<std::string> owner;

public:
    House(const map_t& map_data, const editor::Catalog& catalog);

    bool hasOwner() const;
    bool isOwner(const std::string& username) const;
    void assignOwner(const std::string& username);

    const std::unique_ptr<std::string>& getOwner() const;

    Map* getMap();
    const map_t& getMapInfo() const;
    void getState(FullState& state);

    position_t move(Player& player, int16_t dx, int16_t dy);
    void dropItem(const position_t& pos, const dropped_item_t& item);
};

#endif
