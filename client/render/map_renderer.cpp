#include "map_renderer.h"

#include <algorithm>

MapRenderer::MapRenderer(TextureManager& texture_manager, const editor::Catalog& catalog):
        texture_manager(texture_manager), catalog(catalog) {}

SDL2pp::Texture MapRenderer::renderMap(SDL2pp::Renderer& renderer, const MapModel& map) {
    SDL2pp::Texture target(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
                           map.width * UIConstants::TILE_WIDTH,
                           map.height * UIConstants::TILE_HEIGHT);

    renderer.SetTarget(target);
    renderer.SetDrawColor(0, 0, 0, 0);
    renderer.Clear();

    this->renderTiles(renderer, map);
    this->renderObjects(renderer, map);

    renderer.SetTarget();

    return target;
}

void MapRenderer::renderTiles(SDL2pp::Renderer& renderer, const MapModel& map) {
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
}

void MapRenderer::renderObjects(SDL2pp::Renderer& renderer, const MapModel& map) {
    for (const auto& object: this->objectsInDrawOrder(map)) {
        this->renderObject(renderer, object);
    }
}

void MapRenderer::renderObject(SDL2pp::Renderer& renderer, const PlacedObject& object) {
    const auto sprite_ref = ObjectsMap::toSprite(catalog, object.definition_id);
    if (!sprite_ref.has_value())
        return;

    Sprite& sprite = texture_manager.get(sprite_ref->getTextureID());
    renderer.Copy(sprite.getTexture(), sprite_ref->source(sprite), this->objectDestination(object));
}

std::vector<PlacedObject> MapRenderer::objectsInDrawOrder(const MapModel& map) const {
    std::vector<PlacedObject> objects = map.objects;

    // ordena igual que sort pero si hay empate, se garantiza el orden con el que vienen
    std::stable_sort(objects.begin(), objects.end(),
                     [this](const PlacedObject& a, const PlacedObject& b) {
                         return baseRow(a) < baseRow(b);
                     });

    return objects;
}

int MapRenderer::baseRow(const PlacedObject& object) const {
    return object.y + catalog.getObject(object.definition_id).height;
}

SDL2pp::Rect MapRenderer::objectDestination(const PlacedObject& object) const {
    const ObjectDefinition& definition = catalog.getObject(object.definition_id);

    // base solida (las celdas que bloquea el object)  en pixeles
    const int base_x = object.x * UIConstants::TILE_WIDTH;
    const int base_width = definition.width * UIConstants::TILE_WIDTH;
    const int base_bottom = (object.y + definition.height) * UIConstants::TILE_HEIGHT;

    // el sprite se dibuja a su tamano real
    const int sprite_width = definition.sprite.source_width;
    const int sprite_height = definition.sprite.source_height;

    const int left = base_x + (base_width - sprite_width) / 2;
    const int top = base_bottom - sprite_height;

    return SDL2pp::Rect(left, top, sprite_width, sprite_height);
}
