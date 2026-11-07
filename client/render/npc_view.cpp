#include "npc_view.h"

namespace {
constexpr int NPCS_SPRITES_WIDTH = 64;
constexpr int NPCS_SPRITES_HEIHGT = 128;
}  // namespace

NPCView::NPCView(TextureManager& textures, TextureID texture, int x, int y):
        Button(x, y, NPCS_SPRITES_WIDTH, NPCS_SPRITES_HEIHGT, textures, texture,
               [this] { std::cout << "ouch" << std::endl; }),
        textures(textures),
        npc_texture(texture) {}

// void NPCView::draw(SDL2pp::Renderer& renderer) {
//     // TODO: renderizar correctamente sobre el piso
//     Button::draw(renderer);
//     // Sprite& sprite = this->textures.get(npc_texture);
//     // SDL2pp::Rect rect(x, y, sprite.getFrameW(), sprite.getFrameH());

//     // renderer.Copy(sprite.getTexture(), SDL2pp::NullOpt, rect);
// }

void NPCView::updatePosition(int x, int y) {
    this->x = x;
    this->y = y;
}
