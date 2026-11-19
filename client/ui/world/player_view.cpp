#include "player_view.h"

#include <cmath>
#include <utility>

PlayerView::PlayerView(TextureManager& textures, SoundManager& sounds, const ItemMap& item_map,
                       WorldAssetPosition pos, int width, int height, std::string username,
                       CharacterAppearance appearance):
        UIComponent(0, 0, width, height),
        texture_manager(textures),
        sound_manager(sounds),
        tool_view(textures, item_map),
        username(std::move(username)),
        appearance(appearance),
        target_pos(pos),
        current_pos(pos) {}

void PlayerView::setTarget(WorldAssetPosition n_pos) { this->target_pos = n_pos; }

void PlayerView::setScreenPosition(const Camera& camera) {
    auto screen_pos = camera.fromWorldAssetToScreenPosition(this->current_pos);
    this->setPosition(screen_pos.x, screen_pos.y);
}

WorldAssetPosition PlayerView::getCurrentPos() const { return this->current_pos; }

void PlayerView::setEquippedTool(std::optional<ItemType> tool) { this->equipped_tool = tool; }

void PlayerView::updatePosition(float delta_time, float dx, float dy) {
    const float t = 1.0f - std::exp(-C_TO_T_SPEED * delta_time);
    this->current_pos.x += dx * t;
    this->current_pos.y += dy * t;

    if (std::abs(target_pos.x - current_pos.x) < 0.5f)
        current_pos.x = target_pos.x;
    if (std::abs(target_pos.y - current_pos.y) < 0.5f)
        current_pos.y = target_pos.y;
}

Facing PlayerView::directionFrom(float dx, float dy) {
    if (std::abs(dx) >= std::abs(dy))
        return dx > 0 ? Facing::RIGHT : Facing::LEFT;
    return dy > 0 ? Facing::DOWN : Facing::UP;
}

void PlayerView::updateFacing(float dx, float dy) {
    const Facing new_facing = directionFrom(dx, dy);

    if (new_facing != facing) {
        facing = new_facing;
        resetAnimation();
    }
}

void PlayerView::faceTowards(int dx, int dy) {
    // mantiene la direccion que tenia
    if (dx == 0 && dy == 0)
        return;

    // esta en medio de una accion no giramos para no cortar la animacion
    if (current_action != PlayerAction::WALK)
        return;

    updateFacing(static_cast<float>(dx), static_cast<float>(dy));
}

void PlayerView::setAppearance(const CharacterAppearance& appearance) {
    this->appearance = appearance;
}

void PlayerView::resetAnimation() {
    current_frame = 0;
    animation_timer = 0.0f;
}

int PlayerView::elapsedFrames(float delta_time, float frame_time) {
    animation_timer += delta_time;

    int frames = 0;
    while (animation_timer >= frame_time) {
        animation_timer -= frame_time;
        frames++;
    }
    return frames;
}

void PlayerView::updateWalkAnimation(float delta_time, float dx, float dy) {
    this->is_moving = (std::abs(dx) >= 0.5f || std::abs(dy) >= 0.5f);

    if (is_moving) {
        updateFacing(dx, dy);
        advanceWalkFrame(delta_time);
    } else {
        resetAnimation();
    }
}

void PlayerView::advanceWalkFrame(float delta_time) {
    const int frames = elapsedFrames(delta_time, WALK_FRAME_TIME);
    current_frame = (current_frame + frames) % FRAMES_PER_DIRECTION;
}

void PlayerView::startAction(PlayerAction action) {
    // desmayado no puede iniciar nada hasta que se levante (getUp)
    if (current_action == PlayerAction::FAINT)
        return;

    // si la accion es de recibir danio o desmayarse puede interrumpir la accion actual
    const bool interrupts = (action == PlayerAction::HURT || action == PlayerAction::FAINT);
    if (current_action != PlayerAction::WALK && !interrupts)
        return;

    current_action = action;
    resetAnimation();
}

void PlayerView::updateActionAnimation(float delta_time) {
    const int frames = elapsedFrames(delta_time, ACTION_FRAME_TIME);

    for (int i = 0; i < frames; i++) {
        if (current_frame < FRAMES_PER_DIRECTION - 1) {
            current_frame++;
        } else if (current_action != PlayerAction::FAINT) {
            finishAction();
            return;
        }
        // cuando se desmaya, se queda en el ultimo frame
    }
}

void PlayerView::finishAction() {
    current_action = PlayerAction::WALK;
    resetAnimation();
}

void PlayerView::getUp() {
    if (current_action == PlayerAction::FAINT)
        finishAction();
}

void PlayerView::mine() { startAction(PlayerAction::MINE); }
void PlayerView::water() {
    sound_manager.play(SoundID::WATER_CROP);
    startAction(PlayerAction::WATER);
}
void PlayerView::shovel() {
    sound_manager.play(SoundID::SHOVEL_DIRT);
    startAction(PlayerAction::SHOVEL);
}
void PlayerView::attack() { startAction(PlayerAction::ATTACK); }
void PlayerView::takeDamage() { startAction(PlayerAction::HURT); }
void PlayerView::faint() { startAction(PlayerAction::FAINT); }

void PlayerView::drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, uint8_t variant) {
    // en el caso de que no tenga sombrero, etc
    if (variant == CharacterAppearance::NONE)
        return;

    Sprite& sprite = texture_manager.get(texture_id);

    /*
     * Ejemplo 'picando mirando a la derecha' (MINE = 1 y RIGHT = 2):
     * - el bloque del pico arranca en la columna 16 (1*16)
     * - dentro del bloque, el bloque de la derecha arranca 8 cols despues (2*4)
     * - la animacion de la derecha tiene 4 frames: 24, 25, 26 y 27
     */
    const int column = static_cast<int>(current_action) * COLUMNS_PER_ACTION +
                       static_cast<int>(facing) * FRAMES_PER_DIRECTION + current_frame;

    SDL2pp::Rect src(column * sprite.getFrameW(), variant * sprite.getFrameH(), sprite.getFrameW(),
                     sprite.getFrameH());
    SDL2pp::Rect dst(x - width / 2, y - height, width, height);

    renderer.Copy(sprite.getTexture(), src, dst);
}

std::optional<ItemType> PlayerView::currentTool() const {
    switch (current_action) {
        case PlayerAction::WALK:
            if (is_moving)
                return std::nullopt;  // el personaje no lleva nada mientras camina
            return equipped_tool;     // cuando se queda quieto se queda con esa herramienta
        case PlayerAction::MINE:
            return ItemType::PICKAXE;
        case PlayerAction::WATER:
            return ItemType::WATERING_CAN;
        case PlayerAction::SHOVEL:
            return ItemType::SHOVEL;
        case PlayerAction::ATTACK:
            return ItemType::SWORD;
        default:
            return std::nullopt;  // cuando esta siendo herido o desmayado no lleva nada
    }
}

void PlayerView::drawTool(SDL2pp::Renderer& renderer) {
    const std::optional<ItemType> tool = currentTool();
    if (!tool)
        return;

    const float scale =
            static_cast<float>(height) / texture_manager.get(TextureID::PLAYER_ACTIONS).getFrameH();

    if (current_action == PlayerAction::WALK)
        tool_view.drawHeld(renderer, tool.value(), facing, x, y, scale);
    else
        tool_view.draw(renderer, tool.value(), facing, current_frame, x, y, scale);
}

void PlayerView::update(float delta_time) {
    const float dx = this->target_pos.x - this->current_pos.x;
    const float dy = this->target_pos.y - this->current_pos.y;

    updatePosition(delta_time, dx, dy);

    if (current_action != PlayerAction::WALK)
        updateActionAnimation(delta_time);
    else
        updateWalkAnimation(delta_time, dx, dy);
}

void PlayerView::draw(SDL2pp::Renderer& renderer) {
    const bool tool_behind = (facing == Facing::UP);

    if (tool_behind)
        drawTool(renderer);

    drawLayer(renderer, TextureID::PLAYER_ACTIONS, 0);
    drawLayer(renderer, TextureID::PANTS, appearance.pants);
    drawLayer(renderer, TextureID::SHIRTS, appearance.shirt);
    drawLayer(renderer, TextureID::HAIRS, appearance.hair);
    drawLayer(renderer, TextureID::EXTRAS, appearance.extra);

    if (!tool_behind)
        drawTool(renderer);
}

const std::string& PlayerView::getUsername() const { return this->username; }
