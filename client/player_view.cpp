#include "player_view.h"

PlayerView::PlayerView(uint32_t id): id(id) {
    current_x = current_y = 0;
    target_x = target_y = 0;
}

void PlayerView::updateFromDTO(const PlayerDTO& dto) {
    id++;
    id--;  // hagop cualq boludez para que compile pq no estaba usando el id en ningun lado
    this->target_x = dto.x;
    this->target_y = dto.y;
}

void PlayerView::update(float delta_time) {
    this->current_x += (this->target_x - this->current_x) * 0.2f;
    this->current_y += (this->target_y - this->current_y) * 0.2f;

    animation_timer += delta_time;
    if (animation_timer >= 0.1f) {
        current_frame = (current_frame + 1) % 4;
        animation_timer = 0.0f;
    }
}

void PlayerView::render(SDL2pp::Renderer& renderer) {
    renderer.SetDrawColor(0, 255, 0, 255);
    SDL2pp::Rect rect(static_cast<int>(current_x), static_cast<int>(current_y), 32, 32);
    renderer.FillRect(rect);
}
