#ifndef DECORATABLE_H
#define DECORATABLE_H

#include <optional>
#include <string>
#include <vector>

#include "../common/configuration_structs.h"
#include "../common/types_temp.h"

#include "chest.h"
#include "decorations.h"
#include "map.h"

// un lugar donde se pueden poner muebles: la granja y las cabañas. Tiene los muebles colocados y
// toda la logica para ponerlos, sacarlos y consultarlos; cada lugar solo dice sobre que mapa se
// colocan y que otras celdas tienen ocupadas
class Decoratable {
protected:
    Decorations decorations;

    virtual Map& decoratedMap() = 0;
    [[nodiscard]] virtual const Map& decoratedMap() const = 0;
    // celdas que ademas de los jugadores no se pueden tapar con un mueble (en la granja, los
    // cultivos y los animales)
    [[nodiscard]] virtual std::vector<position_t> occupiedByOthers() const { return {}; }

public:
    Decoratable() = default;
    Decoratable(const Decoratable&) = delete;
    Decoratable& operator=(const Decoratable&) = delete;
    void placeDecoration(const DecorationConfig& config, const position_t& pos, uint32_t id,
                         std::vector<position_t> occupied, const std::string& owner);
    void ensureRemovable(const position_t& pos, const std::string& username) const;
    ItemType removeDecoration(const position_t& pos);
    [[nodiscard]] bool hasDecoration(const position_t& pos) const;
    [[nodiscard]] ItemType decorationAt(const position_t& pos) const;
    [[nodiscard]] bool hasTypeAt(const position_t& pos, ItemType type) const;
    Chest& chestAt(const position_t& pos);
    [[nodiscard]] bool isNextToBedOf(const std::string& username, const position_t& pos) const;
    [[nodiscard]] std::optional<position_t> spotNextToBedOf(const std::string& username) const;

    virtual ~Decoratable() = default;
};

#endif
