#ifndef TOOL_VIEW_H
#define TOOL_VIEW_H

#include <array>

#include <SDL2pp/SDL2pp.hh>

#include "../../../../common/item_type.h"
#include "../../../render/animation.h"
#include "../../../render/sprite_maps/item_map.h"
#include "../../../resources/graphics/texture_manager.h"

class ToolView {
private:
    static constexpr int FRAMES = 4;
    static constexpr float TOOL_WIDTH = 54;
    static constexpr float CELL_W = 64;
    static constexpr float CELL_H = 128;

    // de donde se agarra la herramienta
    struct ToolData {
        float grip_x;
        float grip_y;
    };

    // donde esta la mano y la inclinacion de la herramienta
    struct Pose {
        float x, y, angle;
    };

    // la interaccion con la herramienta
    struct Swing {
        Pose start, end;
    };

    // mano del personaje que sostiene la herramienta
    enum class Hand { RIGHT, LEFT };

    // pose de la herramienta con el personaje quieto + con que mano la agarra
    struct HeldPose {
        Pose pose;
        Hand hand;
    };

    // desplazamiento de la mano respecto de la pose quieta
    struct Offset {
        float dx, dy;
    };

    using WalkOffsets = std::array<Offset, FRAMES>;

    TextureManager& texture_manager;
    const ItemMap& item_map;

    // de donde agarra cada herramienta
    ToolData getToolData(ItemType tool) const;

    // el golpe de cada herramienta segun la direccion a la que mire
    Swing getSwing(ItemType tool, Facing direction) const;

    // la pose quieta y con que mano sostiene
    HeldPose getHeldPose(ItemType tool, Facing direction) const;

    static Offset walkOffset(Hand hand, Facing direction, int walk_frame);

    void drawAt(SDL2pp::Renderer& renderer, ItemType tool, bool mirrored, Pose pose, int foot_x,
                int foot_y, float scale);

public:
    ToolView(TextureManager& textures, const ItemMap& item_map);

    // Dibuja la herramienta durante una accion
    void draw(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int frame, int foot_x,
              int foot_y, float scale);

    // Dibuja la herramienta sostenida en la mano, quieto o caminando
    void drawHeld(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int walk_frame,
                  int foot_x, int foot_y, float scale);
};

#endif
