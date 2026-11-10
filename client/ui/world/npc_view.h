#ifndef NPC_VIEW_H
#define NPC_VIEW_H

#include <functional>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../../server/entities/npc_utils/npc_attributes.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/button.h"

class NPCView: public Button {
public:
    NPCView(TextureManager& textures, TextureID texture, int x, int y, NPCType npc,
            std::function<void(NPCType)> on_npc_interact);

    void updatePosition(int x, int y);
};

#endif
