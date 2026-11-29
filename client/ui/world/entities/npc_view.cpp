#include "npc_view.h"

#include <utility>

namespace {
constexpr int NPCS_SPRITES_WIDTH = 64;
constexpr int NPCS_SPRITES_HEIHGT = 128;
}  // namespace

NPCView::NPCView(TextureManager& textures, SoundManager& sounds, SpriteRef sprite, int x, int y,
                 NPCType npc, std::function<void(NPCType)> on_npc_interact):
        Button(
                x, y, NPCS_SPRITES_WIDTH, NPCS_SPRITES_HEIHGT, textures, sprite,
                [npc, on_npc_interact = std::move(on_npc_interact)] { on_npc_interact(npc); },
                sounds) {}
