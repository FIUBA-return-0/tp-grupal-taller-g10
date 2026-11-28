#ifndef ENEMY_VIEW_H
#define ENEMY_VIEW_H

#include <array>
#include <cstdint>
#include <optional>

#include "../../../common/enemy_type.h"
#include "../../core/models/enemy_model.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"

#include "entity_view.h"
#include "world_sounds.h"

class EnemyView: public EntityView {
private:
    struct SpriteProfile {
        TextureID texture;
        std::array<int, 5> frames_per_action;  // IDLE, WALK, ATTACK, HURT, DEATH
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

    uint16_t hp = 0;
    uint16_t max_hp = 0;
    uint32_t last_attack_count = 0;

    static const SpriteProfile& spriteProfileFor(EnemyType type);
    static std::optional<float> oneShotDuration(EnemyAction animation);
    static EnemyAction movementLoop(bool is_moving);

    void syncHealth(uint16_t hp, uint16_t max_hp);
    void syncAttackCount(uint32_t attack_count);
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

    // Toma lo ultimo que mando el servidor: posicion, vida y ataques
    void syncWith(const EnemyModel& enemy, const Camera& camera);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
