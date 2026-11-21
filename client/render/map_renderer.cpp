#include "map_renderer.h"

MapRenderer::MapRenderer(TextureManager& texture_manager, const editor::Catalog& catalog):
        texture_manager(texture_manager), catalog(catalog) {}

SDL2pp::Texture MapRenderer::renderMap(SDL2pp::Renderer& renderer, const MapModel& map) {
    SDL2pp::Texture target(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
                           map.width * UIConstants::TILE_WIDTH,
                           map.height * UIConstants::TILE_HEIGHT);

    renderer.SetTarget(target);
    renderer.SetDrawColor(0, 0, 0, 0);
    renderer.Clear();

    for (int y = 0; y < map.height; ++y) {
        for (int x = 0; x < map.width; ++x) {
            const auto tile = TilesMap::toSprite(catalog, map.tiles[y][x]);
            if (!tile.has_value())
                continue;

            Sprite& sprite = texture_manager.get(tile->getTextureID());

            const SDL2pp::Rect dst(x * UIConstants::TILE_WIDTH, y * UIConstants::TILE_HEIGHT,
                                   UIConstants::TILE_WIDTH, UIConstants::TILE_HEIGHT);
            renderer.Copy(sprite.getTexture(), tile->source(sprite), dst);
        }
    }

    renderer.SetTarget();

    return target;
}
