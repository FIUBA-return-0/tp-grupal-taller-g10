#include "npc_view.h"

#include <utility>

namespace {
constexpr int NPCS_SPRITES_WIDTH = 64;
constexpr int NPCS_SPRITES_HEIHGT = 128;
}  // namespace

NPCView::NPCView(TextureManager& textures, TextureID texture, int x, int y, NPCType npc,
                 std::function<void(NPCType)> on_npc_interact):
        Button(x, y, NPCS_SPRITES_WIDTH, NPCS_SPRITES_HEIHGT, textures, texture,
               [npc, on_npc_interact = std::move(on_npc_interact)] { on_npc_interact(npc); }) {}

void NPCView::updatePosition(int x, int y) {
    this->x = x;
    this->y = y;
}
