#include "projectile_view.h"

#include <cmath>

ProjectileView::ProjectileView(TextureManager& textures, const projectile_t& projectile,
                               Camera& camera):
        UIComponent(0, 0,
                    static_cast<int>(textures.get(TextureID::FLAMES).getFrameW() *
                                     camera.getZoom() * FLAME_SCALE),
                    static_cast<int>(textures.get(TextureID::FLAMES).getFrameH() *
                                     camera.getZoom() * FLAME_SCALE)),
        texture_manager(textures),
        flame(projectile.flame),
        position(centerOfTile(projectile, camera), false) {}

WorldAssetPosition ProjectileView::centerOfTile(const projectile_t& projectile,
                                                const Camera& camera) {
    const WorldPosition tile{static_cast<uint16_t>(projectile.pos.x),
                             static_cast<uint16_t>(projectile.pos.y)};

    WorldAssetPosition center = camera.fromWorldtoWorldAssetPossition(tile);
    center.x += HALF_TILE_ASSET_PX;
    center.y += HALF_TILE_ASSET_PX;
    return center;
}

void ProjectileView::syncWith(const projectile_t& projectile, const Camera& camera) {
    position.setTarget(centerOfTile(projectile, camera));
}

void ProjectileView::projectOntoScreen(const Camera& camera) {
    const ScreenPosition screen_pos = position.onScreen(camera);
    setPosition(screen_pos.x, screen_pos.y);
}


// En el png la llama esta a la derecha, si se mueve hacia la izquierda la espejamos.
void ProjectileView::faceHorizontalMovement(float dx) {
    if (std::abs(dx) >= InterpolatedPosition::MOVEMENT_THRESHOLD)
        facing_left = dx < 0;
}

void ProjectileView::update(float delta_time) {
    faceHorizontalMovement(position.offsetToTarget().x);
    position.approach(delta_time);
}

void ProjectileView::draw(SDL2pp::Renderer& renderer) {
    Sprite& sprite = texture_manager.get(TextureID::FLAMES);

    SDL2pp::Rect src(0, static_cast<int>(flame) * sprite.getFrameH(), sprite.getFrameW(),
                     sprite.getFrameH());

    // x,y es el centro de la casilla centramos la llama ahi
    SDL2pp::Rect dst(x - width / 2, y - height / 2, width, height);

    renderer.Copy(sprite.getTexture(), src, dst, 0.0, SDL2pp::NullOpt,
                  facing_left ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}
