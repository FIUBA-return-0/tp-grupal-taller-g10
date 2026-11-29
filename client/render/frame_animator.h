#ifndef FRAME_ANIMATOR_H
#define FRAME_ANIMATOR_H

#include <cstdint>

class FrameAnimator {
private:
    uint8_t frame = 0;
    float timer = 0.0f;  // tiempo acumulado desde el ultimo cambio de frame

public:
    void advanceLoop(float delta_time, float frame_time, int frame_count);
    bool advanceOnce(float delta_time, float frame_time, int frame_count);

    void reset();
    uint8_t current() const;
};

#endif
