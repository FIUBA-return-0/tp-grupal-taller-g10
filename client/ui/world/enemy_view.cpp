#include "enemy_view.h"

#include <cmath>

namespace {
constexpr float C_TO_T_SPEED = 15;
constexpr float ANIM_FRAME_T = 0.1f;
// Mismo orden que Facing: arriba, izquierda, derecha, abajo.
constexpr TextureID FACING_TEXTURES[] = {TextureID::PLAYER_UP, TextureID::PLAYER_LEFT,
                                         TextureID::PLAYER_RIGHT, TextureID::PLAYER_DOWN};
}  // namespace

EnemyView::EnemyView(TextureManager& textures, WorldAssetPosition pos, int width, int height):
        UIComponent(0, 0, width, height),
        texture_manager(textures),
        target_pos(pos),
        current_pos(pos) {}

void EnemyView::setScreenPosition(const Camera& camera) {
    auto screen_pos = camera.fromWorldAssetToScreenPosition(this->current_pos);
    this->setPosition(screen_pos.x, screen_pos.y);
}

void EnemyView::setTarget(WorldAssetPosition n_pos) { this->target_pos = n_pos; }

void EnemyView::updateFacing(float dx, float dy) {
    Facing new_facing;
    if (std::abs(dx) >= std::abs(dy))
        new_facing = dx > 0 ? Facing::RIGHT : Facing::LEFT;
    else
        new_facing = dy > 0 ? Facing::DOWN : Facing::UP;

    if (new_facing != facing) {
        facing = new_facing;
        current_frame = 0;
        animation_timer = 0.0f;
    }
}

void EnemyView::updateAnimation(float delta_time) {
    animation_timer += delta_time;

    const int frames =
            texture_manager.get(FACING_TEXTURES[static_cast<int>(facing)]).getFrameCount();
    while (animation_timer >= ANIM_FRAME_T) {
        animation_timer -= ANIM_FRAME_T;
        current_frame = (current_frame + 1) % frames;
    }
}

void EnemyView::update(float delta_time) {
    const float dx = (this->target_pos.x - this->current_pos.x);
    const float dy = (this->target_pos.y - this->current_pos.y);

    const float t = 1.0f - std::exp(-C_TO_T_SPEED * delta_time);
    this->current_pos.x += dx * t;
    this->current_pos.y += dy * t;

    if (std::abs(target_pos.x - current_pos.x) < 0.5f)
        current_pos.x = target_pos.x;
    if (std::abs(target_pos.y - current_pos.y) < 0.5f)
        current_pos.y = target_pos.y;

    if (std::abs(dx) >= 0.5f || std::abs(dy) >= 0.5f) {
        updateFacing(dx, dy);
        updateAnimation(delta_time);
    } else {
        this->current_frame = 0;
        this->animation_timer = 0.0f;
    }
}

void EnemyView::draw(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(FACING_TEXTURES[static_cast<int>(facing)]);
    SDL2pp::Texture& tex = sprite.getTexture();

    SDL2pp::Rect src(current_frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());

    SDL2pp::Rect dst(this->x - this->width / 2, this->y - this->height, this->width, this->height);

    renderer.Copy(tex, src, dst);
}

WorldAssetPosition EnemyView::getCurrentPos() const { return this->current_pos; }
