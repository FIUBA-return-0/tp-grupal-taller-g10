#include "player_view.h"

PlayerView::PlayerView(std::string username, SpriteType sprite_type, const PlayerDTO& dto):
        username(username), sprite_type(sprite_type) {
    target_x = current_x = dto.x;
    target_y = current_y = dto.y;
}

void PlayerView::updateFromDTO(const PlayerDTO& dto) {
    this->target_x = dto.x;
    this->target_y = dto.y;
}

void PlayerView::update(float delta_time, TextureManager& sprites) {
    const float dx = (this->target_x - this->current_x);
    const float dy = (this->target_y - this->current_y);

    SpriteType new_sprite = SpriteType::PLAYER_INMOBILE;

    // en caso de que queden pixeles por recorrer en el eje x o y.
    if (std::abs(dx) >= 0.5f || std::abs(dy) >= 0.5f) {
        if (std::abs(dx) >= std::abs(dy)) {
            new_sprite = dx > 0 ? SpriteType::PLAYER_RIGHT : SpriteType::PLAYER_LEFT;
        } else {
            new_sprite = dy > 0 ? SpriteType::PLAYER_DOWN : SpriteType::PLAYER_UP;
        }
    }

    // en caso de que cambio la direccion con respecto al ult frame
    if (this->sprite_type != new_sprite) {
        this->sprite_type = new_sprite;
        this->current_frame = 0;
        this->animation_timer = 0.0f;
    }

    this->current_x += (this->target_x - this->current_x) * 0.2f;
    this->current_y += (this->target_y - this->current_y) * 0.2f;

    animation_timer += delta_time;
    if (animation_timer >= 0.1f) {
        const Sprite& sprite = sprites.get(this->sprite_type);
        current_frame = (current_frame + 1) % sprite.getFrameCount();
        animation_timer = 0.0f;
    }
}

void PlayerView::render(SDL2pp::Renderer& renderer, TextureManager& sprites) {
    Sprite& sprite = sprites.get(this->sprite_type);
    SDL2pp::Texture& tex = sprite.getTexture();

    SDL2pp::Rect src(current_frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    SDL2pp::Rect dst(std::lround(current_x), std::lround(current_y), sprite.getFrameW(),
                     sprite.getFrameH());

    renderer.Copy(tex, src, dst);
}

const std::string& PlayerView::getUsername() const { return this->username; }
