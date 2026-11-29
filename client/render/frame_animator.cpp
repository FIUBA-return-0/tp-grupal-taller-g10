#include "frame_animator.h"

void FrameAnimator::advanceLoop(float delta_time, float frame_time, int frame_count) {
    timer += delta_time;

    while (timer >= frame_time) {
        timer -= frame_time;
        frame = (frame + 1) % frame_count;
    }
}

bool FrameAnimator::advanceOnce(float delta_time, float frame_time, int frame_count) {
    timer += delta_time;

    while (timer >= frame_time) {
        timer -= frame_time;

        if (frame < frame_count - 1)
            frame++;
        else
            return true;  // ya estaba en el ultimo frame
    }
    return false;
}

void FrameAnimator::reset() {
    frame = 0;
    timer = 0.0f;
}

uint8_t FrameAnimator::current() const { return frame; }
