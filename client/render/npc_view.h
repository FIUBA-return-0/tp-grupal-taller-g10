#ifndef NPC_VIEW_H
#define NPC_VIEW_H

#include <SDL2pp/SDL2pp.hh>

#include "texture_id.h"
#include "texture_manager.h"

class NPCView {
private:
    TextureID npc_texture;
    int x, y;

public:
    NPCView(TextureID texture, int x, int y);

    void render(SDL2pp::Renderer& renderer, TextureManager& textures);
};

#endif
