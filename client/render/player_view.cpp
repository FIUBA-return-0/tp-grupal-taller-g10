#include "player_view.h"

PlayerView::PlayerView(TextureManager& texture_manager, std::string username, TextureID texture_id,
                       const PlayerDTO& dto, int width, int height):
        UIComponent(dto.x, dto.y, width, height),
        texture_manager(texture_manager),
        username(username),
        texture_id(texture_id) {
    target_x = current_x = dto.x;
    target_y = current_y = dto.y;
}

void PlayerView::updateFromDTO(const PlayerDTO& dto) {
    if (this->username != dto.username)
        return;

    this->target_x = dto.x;
    this->target_y = dto.y;
    this->x = current_x;
    this->y = current_y;
}

void PlayerView::update(float delta_time) {
    const float dx = (this->target_x - this->current_x);
    const float dy = (this->target_y - this->current_y);

    TextureID new_sprite = TextureID::PLAYER_STATIC;

    // en caso de que queden pixeles por recorrer en el eje x o y.
    if (std::abs(dx) >= 0.5f || std::abs(dy) >= 0.5f) {
        if (std::abs(dx) >= std::abs(dy)) {
            new_sprite = dx > 0 ? TextureID::PLAYER_RIGHT : TextureID::PLAYER_LEFT;
        } else {
            new_sprite = dy > 0 ? TextureID::PLAYER_DOWN : TextureID::PLAYER_UP;
        }
    }

    // en caso de que cambio la direccion con respecto al ult frame
    if (this->texture_id != new_sprite) {
        this->texture_id = new_sprite;
        this->current_frame = 0;
        this->animation_timer = 0.0f;
    }

    this->current_x += (this->target_x - this->current_x) * 0.2f;
    this->current_y += (this->target_y - this->current_y) * 0.2f;

    animation_timer += delta_time;
    if (animation_timer >= 0.1f) {
        const Sprite& sprite = texture_manager.get(this->texture_id);
        current_frame = (current_frame + 1) % sprite.getFrameCount();
        animation_timer = 0.0f;
    }
}

void PlayerView::draw(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(this->texture_id);
    SDL2pp::Texture& tex = sprite.getTexture();

    SDL2pp::Rect src(current_frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    SDL2pp::Rect dst(std::lround(current_x) - width / 2, std::lround(current_y) - height, width,
                     height);

    renderer.Copy(tex, src, dst);
}

const std::string& PlayerView::getUsername() const { return this->username; }
