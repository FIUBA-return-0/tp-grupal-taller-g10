#include "day_cycle_layer.h"

namespace {
constexpr float FADE_SPEED = 0.5f;
}

DayCycleLayer::DayCycleLayer():
        current_color({0.0f, 0.0f, 0.0f, 0.0f}), target_color({0.0f, 0.0f, 0.0f, 0.0f}) {}

InterpolableColor DayCycleLayer::colorFor(DayPhase phase) {
    switch (phase) {
        case DayPhase::DAY:
            return {255.0f, 140.0f, 60.0f, 0.0f};
        case DayPhase::EVENING:
            return {255.0f, 140.0f, 60.0f, 70.0f};
        case DayPhase::NIGHT:
            return {10.0f, 15.0f, 60.0f, 140.0f};
    }
    return {0.0f, 0.0f, 0.0f, 0.0f};
}

void DayCycleLayer::update(float delta_time) {
    const float t = 1.0f - std::exp(-FADE_SPEED * delta_time);

    this->current_color.r += (this->target_color.r - this->current_color.r) * t;
    this->current_color.g += (this->target_color.g - this->current_color.g) * t;
    this->current_color.b += (this->target_color.b - this->current_color.b) * t;
    this->current_color.a += (this->target_color.a - this->current_color.a) * t;
}

void DayCycleLayer::draw(SDL2pp::Renderer& renderer) {
    renderer.SetDrawColor(static_cast<uint8_t>(std::lround(this->current_color.r)),
                          static_cast<uint8_t>(std::lround(this->current_color.g)),
                          static_cast<uint8_t>(std::lround(this->current_color.b)),
                          static_cast<uint8_t>(std::lround(this->current_color.a)));
    renderer.FillRect(SDL2pp::Rect(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT));
}

void DayCycleLayer::setPhase(DayPhase phase) { this->target_color = colorFor(phase); }

void DayCycleLayer::snapTo(DayPhase phase) {
    this->target_color = this->current_color = colorFor(phase);
}
