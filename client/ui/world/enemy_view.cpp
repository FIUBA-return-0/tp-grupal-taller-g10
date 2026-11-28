#include "enemy_view.h"

#include <cmath>

EnemyView::EnemyView(TextureManager& textures, WorldSounds& sounds, const EnemyModel& enemy,
                     Camera& camera):
        EntityView(camera.fromWorldtoWorldAssetSpritePossition(enemy.position),
                   FRAME_SIZE * camera.getZoom(), FRAME_SIZE * camera.getZoom()),
        texture_manager(textures),
        sounds(sounds),
        type(enemy.type),
        sprite_profile(spriteProfileFor(enemy.type)),
        zoom(camera.getZoom()),
        last_attack_count(enemy.attack_count) {}

const EnemyView::SpriteProfile& EnemyView::spriteProfileFor(EnemyType type) {
    static constexpr SpriteProfile SKELETON = {TextureID::SKELETON_VIEW, {6, 10, 9, 5, 17}};
    static constexpr SpriteProfile ORC = {TextureID::ORC_VIEW, {6, 8, 6, 4, 4}};
    static constexpr SpriteProfile VAMPIRE = {TextureID::VAMPIRE_VIEW, {6, 8, 16, 5, 14}};
    static constexpr SpriteProfile SKULL = {TextureID::SKULL_VIEW, {1, 4, 4, 1, 4}};

    switch (type) {
        case EnemyType::orc:
            return ORC;
        case EnemyType::vampire:
            return VAMPIRE;
        case EnemyType::skull:
            return SKULL;
        case EnemyType::skeleton:
        default:
            return SKELETON;
    }
}

std::optional<float> EnemyView::oneShotDuration(EnemyAction requested_animation) {
    switch (requested_animation) {
        case EnemyAction::ATTACK:
            return ATTACK_DURATION;
        case EnemyAction::HURT:
            return HURT_DURATION;
        case EnemyAction::DEATH:
            return DEATH_DURATION;
        default:
            return std::nullopt;
    }
}

EnemyAction EnemyView::movementLoop(bool is_moving) {
    return is_moving ? EnemyAction::WALK : EnemyAction::IDLE;
}

void EnemyView::syncWith(const EnemyModel& enemy, const Camera& camera) {
    setTarget(camera.fromWorldtoWorldAssetSpritePossition(enemy.position));
    syncHealth(enemy.hp, enemy.max_hp);
    syncAttackCount(enemy.attack_count);
}

void EnemyView::faceHorizontalMovement(float dx) {
    if (std::abs(dx) >= InterpolatedPosition::MOVEMENT_THRESHOLD)
        facing_left = dx < 0;
}

void EnemyView::syncHealth(uint16_t new_hp, uint16_t new_max_hp) {
    const bool lost_health = new_hp > 0 && new_hp < hp;

    if (new_hp == 0 && animation != EnemyAction::DEATH)
        playAnimation(EnemyAction::DEATH);
    else if (new_hp > 0 && animation == EnemyAction::DEATH)
        playAnimation(EnemyAction::IDLE);

    hp = new_hp;
    max_hp = new_max_hp;

    if (lost_health)
        playUnlessDefeated(EnemyAction::HURT);
}

void EnemyView::syncAttackCount(uint32_t attack_count) {
    if (attack_count != last_attack_count && !isDefeated()) {
        sounds.enemyAttacked(type, getCurrentPos());
        playAnimation(EnemyAction::ATTACK);
    }

    last_attack_count = attack_count;
}

bool EnemyView::isDefeated() const { return hp == 0; }

void EnemyView::playUnlessDefeated(EnemyAction one_shot) {
    if (!isDefeated())
        playAnimation(one_shot);
}

int EnemyView::frameCountOf(EnemyAction requested_animation) const {
    return sprite_profile.frames_per_action[static_cast<int>(requested_animation)];
}

float EnemyView::oneShotFrameTime() const {
    return oneShotDuration(animation).value_or(0.0f) / frameCountOf(animation);
}

bool EnemyView::isPlayingOneShot() const { return oneShotDuration(animation).has_value(); }

void EnemyView::playAnimation(EnemyAction requested_animation) {
    animation = requested_animation;
    animator.reset();
}

void EnemyView::animate(float delta_time, WorldAssetPosition offset) {
    faceHorizontalMovement(offset.x);

    const EnemyAction loop = movementLoop(InterpolatedPosition::isMoving(offset));

    // sin ataque/danio/muerte en curso, idle o caminar segun se mueva
    if (!isPlayingOneShot()) {
        if (animation != loop)
            playAnimation(loop);
        animator.advanceLoop(delta_time, LOOP_FRAME_TIME, frameCountOf(animation));
        return;
    }

    const bool finished =
            animator.advanceOnce(delta_time, oneShotFrameTime(), frameCountOf(animation));

    // al morir se queda en el ultimo frame
    if (finished && animation != EnemyAction::DEATH)
        playAnimation(loop);
}

void EnemyView::draw(SDL2pp::Renderer& renderer) {
    drawBody(renderer);
    drawHealthBar(renderer);
}

void EnemyView::drawBody(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(sprite_profile.texture);

    SDL2pp::Rect src(animator.current() * sprite.getFrameW(),
                     static_cast<int>(animation) * sprite.getFrameH(), sprite.getFrameW(),
                     sprite.getFrameH());

    SDL2pp::Rect dst(x - width / 2, y - height + FEET_GAP * zoom, width, height);

    renderer.Copy(sprite.getTexture(), src, dst, 0.0, SDL2pp::NullOpt,
                  facing_left ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void EnemyView::drawHealthBar(SDL2pp::Renderer& renderer) {
    if (max_hp == 0 || isDefeated() || hp >= max_hp)
        return;

    const int bar_x = x - HP_BAR_WIDTH / 2;
    const int bar_y = y - HEAD_HEIGHT * zoom - HP_BAR_HEIGHT - HP_BAR_MARGIN;
    const int filled = HP_BAR_WIDTH * hp / max_hp;

    renderer.SetDrawColor(40, 40, 40, 255);
    renderer.FillRect(SDL2pp::Rect(bar_x, bar_y, HP_BAR_WIDTH, HP_BAR_HEIGHT));

    renderer.SetDrawColor(200, 40, 40, 255);
    renderer.FillRect(SDL2pp::Rect(bar_x, bar_y, filled, HP_BAR_HEIGHT));
}
