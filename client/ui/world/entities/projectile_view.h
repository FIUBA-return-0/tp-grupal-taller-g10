#ifndef PROJECTILE_VIEW_H
#define PROJECTILE_VIEW_H

#include <SDL2pp/SDL2pp.hh>

#include "../../../../common/types_temp.h"
#include "../../../resources/graphics/texture_id.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/positions.h"
#include "../../components/ui_component.h"
#include "../../interfaces/i_updatable.h"
#include "../camera.h"

#include "interpolated_position.h"

class ProjectileView: public UIComponent, public IUpdatable {
private:
    static constexpr float HALF_TILE_ASSET_PX = 8.0f;
    static constexpr float FLAME_SCALE = 0.6f;

    TextureManager& texture_manager;
    FlameType flame;
    InterpolatedPosition position;
    bool facing_left = false;

    static WorldAssetPosition centerOfTile(const projectile_t& projectile, const Camera& camera);

    void faceHorizontalMovement(float dx);

public:
    ProjectileView(TextureManager& textures, const projectile_t& projectile, Camera& camera);

    void syncWith(const projectile_t& projectile, const Camera& camera);
    void projectOntoScreen(const Camera& camera);

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
