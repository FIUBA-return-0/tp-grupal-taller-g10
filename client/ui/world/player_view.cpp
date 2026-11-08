#include "player_view.h"

PlayerView::PlayerView(TextureManager& manager, const PlayerDTO& player, int width, int height):
        UIComponent(player.x, player.y, width, height),
        texture_manager(manager),
        username(player.username),
        target_pos({0, 0}),
        current_pos({0, 0}) {}

void PlayerView::setPosition(int nx, int ny) {
    target_pos = {static_cast<int16_t>(nx), static_cast<int16_t>(ny)};
}

void PlayerView::update(float delta_time) {
    const float dx = (this->target_pos.x - this->current_pos.x);
    const float dy = (this->target_pos.y - this->current_pos.y);

    // por defecto sigue mirando hacia la ultima direccion en la que se movio.
    TextureID new_facing = this->facing;
    bool is_moving = false;

    // en caso de que queden pixeles por recorrer en el eje x o y.
    if (std::abs(dx) >= 3 || std::abs(dy) >= 3) {
        is_moving = true;
        if (std::abs(dx) >= std::abs(dy)) {
            new_facing = dx > 3 ? TextureID::PLAYER_RIGHT : TextureID::PLAYER_LEFT;
        } else {
            new_facing = dy > 3 ? TextureID::PLAYER_DOWN : TextureID::PLAYER_UP;
        }
    }

    // en caso de que cambio la direccion con respecto al ult frame
    if (this->facing != new_facing) {
        this->facing = new_facing;
        this->current_frame = 0;
        this->animation_timer = 0.0f;
    }

    this->current_pos.x += dx * 0.5f;
    this->current_pos.y += dy * 0.5f;

    this->x = std::lround(this->current_pos.x);
    this->y = std::lround(this->current_pos.y);

    // el personaje esta quieto, se muestra el frame 0 de la ultima direccion
    if (!is_moving) {
        this->current_frame = 0;
        this->animation_timer = 0.0f;
        return;
    }

    this->animation_timer += delta_time;
    if (animation_timer >= 0.1f) {
        const Sprite& sprite = texture_manager.get(this->facing);
        current_frame = (current_frame + 1) % sprite.getFrameCount();
        animation_timer = 0.0f;
    }
}

void PlayerView::draw(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(this->facing);
    SDL2pp::Texture& tex = sprite.getTexture();

    SDL2pp::Rect src(current_frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    SDL2pp::Rect dst(std::lround(current_pos.x) - width / 2, std::lround(current_pos.y) - height,
                     width, height);

    renderer.Copy(tex, src, dst);
}

const std::string& PlayerView::getUsername() const { return this->username; }
