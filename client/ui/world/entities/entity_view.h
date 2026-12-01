#ifndef ENTITY_VIEW_H
#define ENTITY_VIEW_H

#include "../../../render/animation.h"
#include "../../../render/frame_animator.h"
#include "../../../state/positions.h"
#include "../../components/ui_component.h"
#include "../../interfaces/i_updatable.h"
#include "../camera.h"

#include "interpolated_position.h"

class EntityView: public UIComponent, public IUpdatable {
protected:
    InterpolatedPosition position;
    FrameAnimator animator;

    EntityView(WorldAssetPosition start, int width, int height);

    virtual void animate(float delta_time, WorldAssetPosition offset) = 0;

    static Facing facingFrom(float dx, float dy);

public:
    void setTarget(WorldAssetPosition pos);

    void snapToTarget();

    void projectOntoScreen(const Camera& camera);

    WorldAssetPosition getCurrentPos() const;

    // Igual para todas, acercarse al objetivo y despues animarse
    // Es final para que ninguna hija se saltee el movimiento.
    void update(float delta_time) final;
};

#endif
