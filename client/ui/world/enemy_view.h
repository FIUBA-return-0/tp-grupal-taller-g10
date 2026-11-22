#ifndef ENEMY_VIEW_H
#define ENEMY_VIEW_H

#include <array>
#include <cstdint>
#include <optional>

#include "../../../common/enemy_type.h"
#include "../../core/models/enemy_model.h"
#include "../../core/positions.h"
#include "../../render/animation.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"
#include "interpolated_position.h"

class EnemyView: public UIComponent, public IUpdatable {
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
    const SpriteProfile& sprite_profile;
    int zoom;

    InterpolatedPosition position;
    bool facing_left = false;

    EnemyAction animation = EnemyAction::IDLE;
    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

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
    float secondsPerFrame() const;
    bool isPlayingOneShot() const;
    bool isDefeated() const;
    void playUnlessDefeated(EnemyAction one_shot);
    void playAnimation(EnemyAction requested_animation);
    void advanceAnimation(float delta_time, bool is_moving);

    void drawBody(SDL2pp::Renderer& renderer);
    void drawHealthBar(SDL2pp::Renderer& renderer);

public:
    EnemyView(TextureManager& textures, const EnemyModel& enemy, Camera& camera);

    // Toma lo ultimo que mando el servidor: posicion, vida y ataques
    void syncWith(const EnemyModel& enemy, const Camera& camera);
    void projectOntoScreen(const Camera& camera);

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
