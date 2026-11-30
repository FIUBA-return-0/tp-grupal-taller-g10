#ifndef ENEMY_VIEW_H
#define ENEMY_VIEW_H

#include <array>
#include <cstdint>
#include <optional>

#include "../../../../common/enemy_type.h"
#include "../../../resources/graphics/texture_id.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/models/enemy_model.h"
#include "../world_sounds.h"

#include "entity_view.h"

class EnemyView: public EntityView {
private:
    static constexpr std::size_t ACTION_COUNT = 5;

    struct SpriteProfile {
        TextureID texture;
        std::array<int, ACTION_COUNT> frames_per_action;  // IDLE, WALK, ATTACK, HURT, DEATH
    };

    static constexpr float LOOP_FRAME_TIME = 0.1f;
    static constexpr float ATTACK_DURATION = 0.6f;
    static constexpr float HURT_DURATION = 0.3f;
    static constexpr float DEATH_DURATION = 1.2f;

    static constexpr int FRAME_SIZE = 48;
    static constexpr int FEET_GAP = 8;
    static constexpr int HEAD_HEIGHT = 20;
    static constexpr int HP_BAR_WIDTH = 40;
    static constexpr int HP_BAR_HEIGHT = 6;
    static constexpr int HP_BAR_MARGIN = 4;

    TextureManager& texture_manager;
    WorldSounds& sounds;
    EnemyType type;
    const SpriteProfile& sprite_profile;
    int zoom;

    bool facing_left = false;

    EnemyAction animation = EnemyAction::IDLE;

    uint16_t hp;
    uint16_t max_hp;

    static const SpriteProfile& spriteProfileFor(EnemyType type);
    static std::optional<float> oneShotDuration(EnemyAction animation);
    static EnemyAction movementLoop(bool is_moving);

    void faceHorizontalMovement(float dx);

    int frameCountOf(EnemyAction requested_animation) const;
    float oneShotFrameTime() const;
    bool isPlayingOneShot() const;
    bool isDefeated() const;
    void playUnlessDefeated(EnemyAction one_shot);
    void playAnimation(EnemyAction requested_animation);

    void animate(float delta_time, WorldAssetPosition offset) override;

    void drawBody(SDL2pp::Renderer& renderer);
    void drawHealthBar(SDL2pp::Renderer& renderer);

public:
    EnemyView(TextureManager& textures, WorldSounds& sounds, const EnemyModel& enemy,
              Camera& camera);

    void syncWith(const EnemyModel& enemy, const Camera& camera);

    void playAttack();
    void playHurt();
    void playDeath();
    void revive();

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
