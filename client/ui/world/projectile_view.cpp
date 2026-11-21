#include "projectile_view.h"

ProjectileView::ProjectileView(const projectile_t& projectile, const Camera& camera):
        UIComponent(0, 0, SIZE, SIZE),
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

void ProjectileView::update(float delta_time) { position.approach(delta_time); }

SDL2pp::Color ProjectileView::colorOf(FlameType flame) {
    switch (flame) {
        case FlameType::GREEN:
            return {80, 220, 80, 255};
        case FlameType::BLUE:
        default:
            return {80, 140, 255, 255};
    }
}

void ProjectileView::draw(SDL2pp::Renderer& renderer) {
    // TODO reemplazar por el sprite de la llama (TextureID::FLAMES) cuando este disponible.
    const SDL2pp::Color color = colorOf(flame);
    renderer.SetDrawColor(color.r, color.g, color.b, color.a);

    renderer.FillRect(SDL2pp::Rect(x - width / 2, y - height / 2, width, height));
}
