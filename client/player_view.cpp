#include "player_view.h"

PlayerView::PlayerView(uint32_t id, SpriteType sprite_type, const PlayerDTO& dto):
        id(id), sprite_type(sprite_type) {
    target_x = current_x = dto.x;
    target_y = current_y = dto.y;
}

void PlayerView::updateFromDTO(const PlayerDTO& dto) {
    id++;
    id--;  // hagop cualq boludez para que compile pq no estaba usando el id en ningun lado
    this->target_x = dto.x;
    this->target_y = dto.y;
}

void PlayerView::update(float delta_time, SpriteCache& sprites) {
    this->current_x += (this->target_x - this->current_x) * 0.2f;
    this->current_y += (this->target_y - this->current_y) * 0.2f;

    animation_timer += delta_time;
    if (animation_timer >= 0.1f) {
        const Sprite& sprite = sprites.get(this->sprite_type);
        current_frame = (current_frame + 1) % sprite.getFrameCount();
        animation_timer = 0.0f;
    }
}

void PlayerView::render(SDL2pp::Renderer& renderer, SpriteCache& sprites) {
    Sprite& sprite = sprites.get(this->sprite_type);
    SDL2pp::Texture& tex = sprite.getTexture();

    SDL2pp::Rect src(current_frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    SDL2pp::Rect dst(std::lround(current_x), std::lround(current_y), sprite.getFrameW(),
                     sprite.getFrameH());

    renderer.Copy(tex, src, dst);
}
