#include "tool_view.h"

ToolView::ToolView(TextureManager& textures, const ItemMap& item_map):
        texture_manager(textures), item_map(item_map) {}

ToolView::ToolData ToolView::getToolData(ItemType tool) const {
    switch (tool) {
        case ItemType::PICKAXE:
            return {64, 0.144f, 0.794f};
        case ItemType::SHOVEL:
            return {64, 0.150f, 0.850f};
        case ItemType::SWORD:
            return {64, 0.168f, 0.833f};
        case ItemType::WATERING_CAN:
            return {48, 0.06f, 0.60f};
        default:
            return {64, 0.144f, 0.794f};
    }
}

ToolView::Swing ToolView::getSwing(ItemType tool, Facing direction) const {
    switch (tool) {
        case ItemType::PICKAXE:
        case ItemType::SHOVEL:
            if (direction == Facing::UP)
                return {{50, 62, -20}, {48, 72, 40}};
            if (direction == Facing::DOWN)
                return {{10, 42, -40}, {14, 74, 130}};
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

        default:
            return {{50, 70, 0}, {50, 70, 0}};
    }
}

ToolView::Pose ToolView::getHeldPose(ItemType tool, Facing direction) const {
    if (tool == ItemType::WATERING_CAN) {
        if (direction == Facing::UP)
            return {54, 90, 0};  // mano derecha
        if (direction == Facing::DOWN)
            return {52, 93, 0};  // mano derecha
        return {26, 92, 0};      // derecha
    }

    // pico, pala y espada
    if (direction == Facing::UP)
        return {54, 90, -30};
    if (direction == Facing::DOWN)
        return {12, 93, -70};
    return {22, 90, -85};  // derecha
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

    const float width = data.width * scale;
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

void ToolView::drawHeld(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int foot_x,
                        int foot_y, float scale) {
    const bool mirrored = (direction == Facing::LEFT);
    const Facing base_direction = mirrored ? Facing::RIGHT : direction;

    const Pose pose = getHeldPose(tool, base_direction);

    drawAt(renderer, tool, mirrored, pose, foot_x, foot_y, scale);
}
