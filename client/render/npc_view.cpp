#include "npc_view.h"

NPCView::NPCView(TextureID texture, int x, int y): npc_texture(texture), x(x), y(y) {}

void NPCView::render(SDL2pp::Renderer& renderer, TextureManager& textures) {
    Sprite& sprite = textures.get(npc_texture);
    SDL2pp::Rect rect(x, y, sprite.getFrameW(), sprite.getFrameH());

    renderer.Copy(sprite.getTexture(), SDL2pp::NullOpt, rect);
}
