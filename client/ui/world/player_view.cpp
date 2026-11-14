#include "player_view.h"

namespace {
constexpr float C_TO_T_SPEED = 15;
constexpr float ANIM_FRAME_T = 0.1f;
}  // namespace

PlayerView::PlayerView(TextureManager& textures, WorldAssetPosition pos, int width, int height,
                       std::string username, CharacterAppearance appearance):
        UIComponent(0, 0, width, height),
        texture_manager(textures),
        username(username),
        appearance(appearance),
        target_pos(pos),
        current_pos(pos) {}

void PlayerView::setTarget(WorldAssetPosition n_pos) { this->target_pos = n_pos; }

void PlayerView::setScreenPosition(const Camera& camera) {
    auto screen_pos = camera.fromWorldAssetToScreenPosition(this->current_pos);
    this->setPosition(screen_pos.x, screen_pos.y);
}

void PlayerView::updateFacing(float dx, float dy) {
    TextureID new_facing;
    if (std::abs(dx) >= std::abs(dy))
        new_facing = dx > 0 ? TextureID::PLAYER_RIGHT : TextureID::PLAYER_LEFT;
    else
        new_facing = dy > 0 ? TextureID::PLAYER_DOWN : TextureID::PLAYER_UP;

    if (new_facing != facing) {
        facing = new_facing;
        current_frame = 0;
        animation_timer = 0.0f;
    }
}

void PlayerView::updateAnimation(float delta_time) {
    animation_timer += delta_time;

    const int frames = texture_manager.get(facing).getFrameCount();
    while (animation_timer >= ANIM_FRAME_T) {
        animation_timer -= ANIM_FRAME_T;
        current_frame = (current_frame + 1) % frames;
    }
}

void PlayerView::update(float delta_time) {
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

void PlayerView::draw(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(this->facing);
    SDL2pp::Texture& tex = sprite.getTexture();

    SDL2pp::Rect src(current_frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());

    SDL2pp::Rect dst(this->x - this->width / 2, this->y - this->height, this->width, this->height);

    renderer.Copy(tex, src, dst);

    drawLayer(renderer, TextureID::PANTS, appearance.pants);
    drawLayer(renderer, TextureID::SHIRTS, appearance.shirt);
    drawLayer(renderer, TextureID::HAIRS, appearance.hair);
    drawLayer(renderer, TextureID::EXTRAS, appearance.extra);
}

const std::string& PlayerView::getUsername() const { return this->username; }

WorldAssetPosition PlayerView::getCurrentPos() const { return this->current_pos; }

void PlayerView::drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, uint8_t variant) {
    if (variant == CharacterAppearance::NONE)
        return;

    int direction;
    if (facing == TextureID::PLAYER_UP)
        direction = 0;
    else if (facing == TextureID::PLAYER_LEFT)
        direction = 1;
    else if (facing == TextureID::PLAYER_RIGHT)
        direction = 2;
    else
        direction = 3;

    Sprite& sprite = texture_manager.get(texture_id);
    const int column = direction * sprite.getFrameCount() + current_frame;

    SDL2pp::Rect src(column * sprite.getFrameW(), variant * sprite.getFrameH(), sprite.getFrameW(),
                     sprite.getFrameH());

    SDL2pp::Rect dst(x - width / 2, y - height, width, height);

    renderer.Copy(sprite.getTexture(), src, dst);
}
