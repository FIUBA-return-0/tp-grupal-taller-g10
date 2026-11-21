#ifndef PROJECTILE_VIEW_H
#define PROJECTILE_VIEW_H

#include <SDL2pp/SDL2pp.hh>

#include "../../../common/types_temp.h"
#include "../../core/positions.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"
#include "interpolated_position.h"

class ProjectileView: public UIComponent, public IUpdatable {
private:
    static constexpr int SIZE = 24;
    static constexpr float HALF_TILE_ASSET_PX = 8.0f;

    FlameType flame;
    InterpolatedPosition position;

    static WorldAssetPosition centerOfTile(const projectile_t& projectile, const Camera& camera);
    static SDL2pp::Color colorOf(FlameType flame);

public:
    ProjectileView(const projectile_t& projectile, const Camera& camera);

    // Toma la ultima posicion que mando el servidor
    void syncWith(const projectile_t& projectile, const Camera& camera);
    void projectOntoScreen(const Camera& camera);

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
