#ifndef DAY_CYCLE_LAYER_H
#define DAY_CYCLE_LAYER_H

#include <cstdint>

#include "../../constants.h"
#include "../../interfaces/i_renderable.h"
#include "../../interfaces/i_updatable.h"
#include "common/types_temp.h"

struct InterpolableColor {
    float r, g, b, a;
};

class DayCycleLayer: public IRenderable, public IUpdatable {
private:
    InterpolableColor current_color;
    InterpolableColor target_color;

    InterpolableColor colorFor(DayPhase phase);

public:
    DayCycleLayer();

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;

    void setPhase(DayPhase phase);
    void snapTo(DayPhase phase);
};

#endif
