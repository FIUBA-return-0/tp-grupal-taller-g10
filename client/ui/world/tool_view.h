#ifndef TOOL_VIEW_H
#define TOOL_VIEW_H

#include <SDL2pp/SDL2pp.hh>

#include "../../../common/item_type.h"
#include "../../render/animation.h"
#include "../../render/item_map.h"
#include "../../render/texture_manager.h"

class ToolView {
private:
    struct ToolData {
        float grip_x;
        float grip_y;
    };

    struct Pose {
        float x, y, angle;
    };

    struct Swing {
        Pose start, end;
    };

    static constexpr float TOOL_WIDTH = 48;

    static constexpr int FRAMES = 4;
    static constexpr float CELL_W = 64;
    static constexpr float CELL_H = 128;

    TextureManager& texture_manager;
    const ItemMap& item_map;

    ToolData getToolData(ItemType tool) const;
    Swing getSwing(ItemType tool, Facing direction) const;
    Pose getHeldPose(ItemType tool, Facing direction) const;

    void drawAt(SDL2pp::Renderer& renderer, ItemType tool, bool mirrored, Pose pose, int foot_x,
                int foot_y, float scale);

public:
    ToolView(TextureManager& textures, const ItemMap& item_map);

    // Dibuja la herramienta durante una accion
    void draw(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int frame, int foot_x,
              int foot_y, float scale);

    // Dibuja la herramienta sostenida mientras el personaje esta quieto.
    void drawHeld(SDL2pp::Renderer& renderer, ItemType tool, Facing direction, int foot_x,
                  int foot_y, float scale);
};

#endif
