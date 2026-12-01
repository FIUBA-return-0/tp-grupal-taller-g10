#include "npc_view.h"

#include <utility>

namespace NPCSprite {
constexpr int NPCS_SPRITES_WIDTH = 64;
constexpr int NPCS_SPRITES_HEIGHT = 128;
}  // namespace NPCSprite

NPCView::NPCView(TextureManager& textures, SoundManager& sounds, SpriteRef sprite, int x, int y,
                 NPCType npc, std::function<void(NPCType)> on_npc_interact):
        Button(
                x, y, NPCSprite::NPCS_SPRITES_WIDTH, NPCSprite::NPCS_SPRITES_HEIGHT, textures,
                sprite,
                [npc, on_npc_interact = std::move(on_npc_interact)] { on_npc_interact(npc); },
                sounds) {}
