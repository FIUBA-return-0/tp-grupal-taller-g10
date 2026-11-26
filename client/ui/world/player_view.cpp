#include "player_view.h"

#include <cmath>
#include <utility>

PlayerView::PlayerView(TextureManager& textures, TextManager& texts, SoundManager& sounds,
                       const ItemMap& item_map, WorldAssetPosition pos, int width, int height,
                       std::string username, CharacterAppearance appearance):
        UIComponent(0, 0, width, height),
        texture_manager(textures),
        text_manager(texts),
        sound_manager(sounds),
        tool_view(textures, item_map),
        username(std::move(username)),
        appearance(appearance),
        position(pos, true) {}

void PlayerView::setTarget(WorldAssetPosition n_pos) { this->position.setTarget(n_pos); }

void PlayerView::setScreenPosition(const Camera& camera) {
    const ScreenPosition screen_pos = this->position.onScreen(camera);
    this->setPosition(screen_pos.x, screen_pos.y);
}

WorldAssetPosition PlayerView::getCurrentPos() const { return this->position.get(); }

void PlayerView::setEquippedTool(std::optional<ItemType> tool) { this->equipped_tool = tool; }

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

void PlayerView::updateWalkAnimation(float delta_time, WorldAssetPosition offset) {
    this->is_moving = InterpolatedPosition::isMoving(offset);

    if (is_moving) {
        updateFacing(offset.x, offset.y);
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

void PlayerView::playServerAction(ActionType action, int dx, int dy) {
    faceTowards(dx, dy);

    switch (action) {
        case ActionType::FERTILIZE:
            sound_manager.play(SoundID::SHOVEL_DIRT);
            startAction(PlayerAction::SHOVEL);
            break;
        case ActionType::WATER:
            sound_manager.play(SoundID::WATER_CROP);
            startAction(PlayerAction::WATER);
            break;
        case ActionType::ATTACK:
            startAction(PlayerAction::ATTACK);
            break;
        case ActionType::MINE:
            startAction(PlayerAction::MINE);
            break;
        default:
            break;  // TODO resto de animaciones
    }
}

void PlayerView::syncOwnStatus(const OwnPlayerModel& status) {
    const bool was_fainted = last_state == PlayerState::FAINTED;
    const bool is_fainted = status.state == PlayerState::FAINTED;

    if (!was_fainted && is_fainted)
        startAction(PlayerAction::FAINT);
    else if (was_fainted && !is_fainted)
        getUp();
    else if (!is_fainted && status.health < last_health)
        startAction(PlayerAction::HURT);

    last_health = status.health;
    last_state = status.state;
}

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
    const WorldAssetPosition offset = this->position.offsetToTarget();

    this->position.approach(delta_time);

    if (current_action != PlayerAction::WALK)
        updateActionAnimation(delta_time);
    else
        updateWalkAnimation(delta_time, offset);
}

void PlayerView::drawNameTag(SDL2pp::Renderer& renderer) {
    SDL2pp::Texture& text = text_manager.getText(renderer, FontID::SLOT,
                                                 SDL2pp::Color(255, 255, 255, 255), username);

    const int text_w = text.GetWidth();
    const int text_h = text.GetHeight();

    const int box_w = text_w + 2 * NAME_TAG_PADDING;
    const int box_h = text_h;
    const int box_x = x - box_w / 2;
    const int box_y = y - height - box_h - NAME_TAG_GAP;

    renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderer.SetDrawColor(0, 0, 0, NAME_TAG_ALPHA);
    renderer.FillRect(SDL2pp::Rect(box_x, box_y, box_w, box_h));

    renderer.Copy(text, SDL2pp::NullOpt,
                  SDL2pp::Rect(box_x + NAME_TAG_PADDING, box_y, text_w, text_h));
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

    drawNameTag(renderer);
}

const std::string& PlayerView::getUsername() const { return this->username; }
