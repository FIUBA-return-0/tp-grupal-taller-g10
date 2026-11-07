#include "player_view.h"

PlayerView::PlayerView(TextureManager& manager, const PlayerDTO& player, int width, int height):
        UIComponent(player.x, player.y, width, height),
        texture_manager(manager),
        player(player),
        current_x(player.x),
        current_y(player.y) {}

void PlayerView::update(float delta_time) {
    const float dx = (this->player.x - this->current_x);
    const float dy = (this->player.y - this->current_y);

    // por defecto sigue mirando hacia la ultima direccion en la que se movio.
    TextureID new_facing = this->facing;
    bool is_moving = false;

    // en caso de que queden pixeles por recorrer en el eje x o y.
    if (std::abs(dx) >= 0.5f || std::abs(dy) >= 0.5f) {
        is_moving = true;
        if (std::abs(dx) >= std::abs(dy)) {
            new_facing = dx > 0 ? TextureID::PLAYER_RIGHT : TextureID::PLAYER_LEFT;
        } else {
            new_facing = dy > 0 ? TextureID::PLAYER_DOWN : TextureID::PLAYER_UP;
        }
    }

    // en caso de que cambio la direccion con respecto al ult frame
    if (this->facing != new_facing) {
        this->facing = new_facing;
        this->current_frame = 0;
        this->animation_timer = 0.0f;
    }

    this->current_x += dx * 0.2f;
    this->current_y += dy * 0.2f;

    this->x = std::lround(this->current_x);
    this->y = std::lround(this->current_y);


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
    SDL2pp::Rect dst(std::lround(current_x) - width / 2, std::lround(current_y) - height, width,
                     height);

    renderer.Copy(tex, src, dst);
}

const std::string& PlayerView::getUsername() const { return this->player.username; }
