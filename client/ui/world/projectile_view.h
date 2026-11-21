#ifndef PROJECTILE_VIEW_H
#define PROJECTILE_VIEW_H

#include <SDL2pp/SDL2pp.hh>

#include "../../../common/types_temp.h"
#include "../../core/positions.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"

class ProjectileView: public UIComponent, public IUpdatable {
private:
    FlameType flame;
    WorldAssetPosition target_pos;
    WorldAssetPosition current_pos;

public:
    ProjectileView(FlameType flame, WorldAssetPosition pos, int size);

    void setTarget(WorldAssetPosition pos);
    void setScreenPosition(const Camera& camera);

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
