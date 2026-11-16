#ifndef TOOL_VIEW_H
#define TOOL_VIEW_H

#include <SDL2pp/SDL2pp.hh>

#include "../../render/animation.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"

class ToolView {
private:
    struct ToolData {
        float width;
        float grip_x;
        float grip_y;
    };

    struct Pose {
        float x, y, angle;
    };

    struct Swing {
        Pose start, end;
    };

    static constexpr int FRAMES = 4;
    static constexpr float CELL_W = 64;
    static constexpr float CELL_H = 128;

    TextureManager& texture_manager;

    ToolData getToolData(TextureID tool) const;
    Swing getSwing(TextureID tool, Facing direction) const;
    Pose getHeldPose(TextureID tool, Facing direction) const;

    void drawAt(SDL2pp::Renderer& renderer, TextureID tool, bool mirrored, Pose pose, int foot_x,
                int foot_y, float scale);

public:
    explicit ToolView(TextureManager& textures);

    // Dibuja la herramienta durante una accion
    void draw(SDL2pp::Renderer& renderer, TextureID tool, Facing direction, int frame, int foot_x,
              int foot_y, float scale);

    // Dibuja la herramienta sostenida mientras el personaje esta quieto.
    void drawHeld(SDL2pp::Renderer& renderer, TextureID tool, Facing direction, int foot_x,
                  int foot_y, float scale);
};

#endif
