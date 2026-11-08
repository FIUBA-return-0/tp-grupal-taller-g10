#ifndef NPC_VIEW_H
#define NPC_VIEW_H

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/button.h"

class NPCView: public Button {
private:
    // TextureManager& textures;
    // TextureID npc_texture;

public:
    NPCView(TextureManager& textures, TextureID texture, int x, int y);

    // void draw(SDL2pp::Renderer& renderer) override;

    void updatePosition(int x, int y);
};

#endif
