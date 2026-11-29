#include "tool_view.h"

ToolView::ToolView(TextureManager& textures, const ItemMap& item_map):
        texture_manager(textures), item_map(item_map) {}

ToolView::ToolData ToolView::getToolData(ItemType tool) const {
    switch (tool) {
        case ItemType::PICKAXE:
        case ItemType::SHOVEL:
            return {0.19f, 0.81f};
        case ItemType::SWORD:
            return {0.22f, 0.75f};
        case ItemType::WATERING_CAN:
            return {0.11f, 0.59f};
        default:
            return {0.19f, 0.81f};
    }
}

ToolView::Swing ToolView::getSwing(ItemType tool, Facing direction) const {
    switch (tool) {
        case ItemType::PICKAXE:
        case ItemType::SHOVEL:
            if (direction == Facing::UP)
                return {{50, 62, -20}, {48, 72, 40}};
            if (direction == Facing::DOWN)
                return {{22, 40, -45}, {30, 84, 135}};
            return {{10, 44, -75}, {50, 70, 70}};  // derecha

        case ItemType::SWORD:
            if (direction == Facing::UP)
                return {{14, 60, -60}, {50, 64, 40}};
            if (direction == Facing::DOWN)
                return {{46, 50, -30}, {24, 80, 150}};
            return {{10, 50, -80}, {54, 72, 80}};  // derecha

        case ItemType::WATERING_CAN:
            if (direction == Facing::UP)
                return {{52, 80, 0}, {52, 80, 20}};
            if (direction == Facing::DOWN)
                return {{16, 84, 0}, {16, 84, 20}};
            return {{50, 84, 0}, {50, 84, 25}};  // derecha

        // izq espeja derecha
        default:
            return {{50, 70, 0}, {50, 70, 0}};
    }
}

ToolView::HeldPose ToolView::getHeldPose(ItemType tool, Facing direction) const {
    if (tool == ItemType::WATERING_CAN) {
        if (direction == Facing::UP)
            return {{52, 88, 0}, Hand::RIGHT};
        if (direction == Facing::DOWN)
            return {{52, 91, 0}, Hand::LEFT};  // de frente, la izquierda queda a la derecha
        return {{46, 88, 0}, Hand::LEFT};      // derecha
    }

    if (direction == Facing::UP)
        return {{52, 88, 0}, Hand::RIGHT};
    if (direction == Facing::DOWN)
        return {{12, 91, -90}, Hand::RIGHT};
    return {{46, 88, 0}, Hand::LEFT};  // derecha
}

/*
 * Puntos de anclaje de la caminata cuanto se corre cada mano respecto del frame 0 en cada frame del
 * paso. Medido sobre player_actions.png, los brazos se balancean, por eso cada frame tiene su
 * propio desplazamiento.
 */
ToolView::Offset ToolView::walkOffset(Hand hand, Facing direction, int walk_frame) {
    static constexpr WalkOffsets RIGHT_HAND_UP = {{{0, 0}, {0, 2}, {0, 0}, {-6, -2}}};
    static constexpr WalkOffsets RIGHT_HAND_SIDE = {{{0, 0}, {-3, 0}, {0, 0}, {7, 0}}};
    static constexpr WalkOffsets RIGHT_HAND_DOWN = {{{0, 0}, {2, 0}, {0, 0}, {0, 3}}};

    static constexpr WalkOffsets LEFT_HAND_UP = {{{0, 0}, {6, -2}, {0, 0}, {0, 2}}};
    static constexpr WalkOffsets LEFT_HAND_SIDE = {{{0, 0}, {4, -4}, {0, 0}, {-6, 0}}};
    static constexpr WalkOffsets LEFT_HAND_DOWN = {{{0, 0}, {0, 3}, {0, 0}, {-2, 0}}};

    const bool right = (hand == Hand::RIGHT);
    const int frame = walk_frame % FRAMES;

    switch (direction) {
        case Facing::UP:
            return right ? RIGHT_HAND_UP[frame] : LEFT_HAND_UP[frame];
        case Facing::DOWN:
            return right ? RIGHT_HAND_DOWN[frame] : LEFT_HAND_DOWN[frame];
        default:  // derecha (la izquierda llega aca ya convertida a derecha)
            return right ? RIGHT_HAND_SIDE[frame] : LEFT_HAND_SIDE[frame];
    }
}

void ToolView::drawAt(SDL2pp::Renderer& renderer, ItemType tool, bool mirrored, Pose pose,
                      int foot_x, int foot_y, float scale) {

    const auto tool_sprite = item_map.getSprite(tool);
    if (!tool_sprite.has_value())
        return;

    Sprite& sprite = texture_manager.get(tool_sprite->getTextureID());
    const ToolData data = getToolData(tool);

    float grip_x = data.grip_x;

    // cuando mira a la izq usamos la misma pose que la derecha pero en espejo
    if (mirrored) {
        pose.x = CELL_W - pose.x;
        pose.angle = -pose.angle;
        grip_x = 1.0f - grip_x;
    }

    const float width = TOOL_WIDTH * scale;
    const float height = width * sprite.getFrameH() / sprite.getFrameW();

    // punto de agarre dentro de la herramienta, esta gira alrededor de este punto
    const SDL2pp::Point pivot(static_cast<int>(grip_x * width),
                              static_cast<int>(data.grip_y * height));

    const float hand_x = foot_x + (pose.x - CELL_W / 2) * scale;
    const float hand_y = foot_y + (pose.y - CELL_H) * scale;

    const SDL2pp::Rect destination(static_cast<int>(hand_x) - pivot.x,
                                   static_cast<int>(hand_y) - pivot.y, static_cast<int>(width),
                                   static_cast<int>(height));

    renderer.Copy(sprite.getTexture(), tool_sprite->source(sprite), destination, pose.angle, pivot,
                  mirrored ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void ToolView::draw(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int frame,
                    int foot_x, int foot_y, float scale) {

    // para mirar a la izquierda, reflejamos la pose de la derecha
    const bool mirrored = (direction == Facing::LEFT);
    const Facing base_direction = mirrored ? Facing::RIGHT : direction;

    const Swing swing = getSwing(tool, base_direction);

    const float t = static_cast<float>(frame) / (FRAMES - 1);

    const Pose pose{swing.start.x + (swing.end.x - swing.start.x) * t,
                    swing.start.y + (swing.end.y - swing.start.y) * t,
                    swing.start.angle + (swing.end.angle - swing.start.angle) * t};

    drawAt(renderer, tool, mirrored, pose, foot_x, foot_y, scale);
}

void ToolView::drawHeld(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int walk_frame,
                        int foot_x, int foot_y, float scale) {
    const bool mirrored = (direction == Facing::LEFT);
    const Facing base_direction = mirrored ? Facing::RIGHT : direction;

    HeldPose held = getHeldPose(tool, base_direction);

    // movemos la herramienta lo mismo que se movio la mano en este frame del paso
    const Offset offset = walkOffset(held.hand, base_direction, walk_frame);
    held.pose.x += offset.dx;
    held.pose.y += offset.dy;

    drawAt(renderer, tool, mirrored, held.pose, foot_x, foot_y, scale);
}
