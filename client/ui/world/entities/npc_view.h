#ifndef NPC_VIEW_H
#define NPC_VIEW_H

#include <functional>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../../../server/entities/npc/npc_attributes.h"
#include "../../../resources/graphics/sprite_ref.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/positions.h"
#include "../../components/button.h"

class NPCView: public Button {
public:
    NPCView(TextureManager& textures, SoundManager& sounds, SpriteRef sprite, int x, int y,
            NPCType npc, std::function<void(NPCType)> on_npc_interact);
};

#endif
