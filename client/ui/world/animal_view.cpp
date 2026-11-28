#include "animal_view.h"

AnimalView::AnimalView(TextureManager& textures, TextureID texture_id, WorldAssetPosition pos,
                       int width, int height):
        EntityView(pos, width, height),
        texture_manager(textures),
        texture_id(texture_id),
        ready_icon(textures) {}

void AnimalView::setReady(bool is_ready) { this->ready = is_ready; }

void AnimalView::updateFacing(float dx, float dy) {
    const Facing new_facing = facingFrom(dx, dy);

    // al girar arranca la animacion de la nueva direccion desde el primer frame
    if (new_facing != facing) {
        facing = new_facing;
        animator.reset();
    }
}

void AnimalView::animate(float delta_time, WorldAssetPosition offset) {
    ready_icon.update(delta_time);

    if (InterpolatedPosition::isMoving(offset)) {
        updateFacing(offset.x, offset.y);
        const int frames = texture_manager.get(texture_id).getFrameCount();
        animator.advanceLoop(delta_time, FRAME_TIME, frames);
    } else {
        animator.reset();  // primer frame
    }
}

void AnimalView::draw(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(this->texture_id);
    SDL2pp::Texture& tex = sprite.getTexture();

    const int column = static_cast<int>(facing) * sprite.getFrameCount() + animator.current();

    SDL2pp::Rect src(column * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    SDL2pp::Rect dst(this->x - this->width / 2, this->y - this->height, this->width, this->height);

    renderer.Copy(tex, src, dst);

    if (this->ready) {
        const int zoom = this->width / sprite.getFrameW();
        const int top_padding = COW_TOP_PADDING_PX * zoom;
        const SDL2pp::Rect icon_target(dst.x, dst.y + top_padding, dst.w, dst.h - top_padding);
        this->ready_icon.drawAbove(renderer, icon_target, zoom);
    }
}
