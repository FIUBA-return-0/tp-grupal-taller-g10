#include "map_renderer.h"

#include <algorithm>

MapRenderer::MapRenderer(TextureManager& texture_manager, const editor::Catalog& catalog):
        texture_manager(texture_manager), catalog(catalog) {}

RenderedMap MapRenderer::renderMap(SDL2pp::Renderer& renderer, const MapModel& map) {
    SDL2pp::Texture ground(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
                           map.width * UIConstants::TILE_WIDTH,
                           map.height * UIConstants::TILE_HEIGHT);

    renderer.SetTarget(ground);
    renderer.SetDrawColor(0, 0, 0, 0);
    renderer.Clear();

    this->renderTiles(renderer, map);
    this->renderObjects(renderer, map, false);

    SDL2pp::Texture permanent_objects_top(
            renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
            map.width * UIConstants::TILE_WIDTH, map.height * UIConstants::TILE_HEIGHT);

    permanent_objects_top.SetBlendMode(SDL_BLENDMODE_BLEND);

    renderer.SetTarget(permanent_objects_top);
    renderer.Clear();

    this->renderObjects(renderer, map, true);

    renderer.SetTarget();

    RenderedMap rendered_map(std::move(ground), std::move(permanent_objects_top));
    rendered_map.places_of_interest = this->obtainPlacesOfInterest(map);

    return rendered_map;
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

void MapRenderer::renderObjects(SDL2pp::Renderer& renderer, const MapModel& map, bool only_top) {
    for (const auto& object: this->objectsInDrawOrder(map)) {
        this->renderObject(renderer, object, only_top);
    }
}

void MapRenderer::renderObject(SDL2pp::Renderer& renderer, const PermanentObjectModel& object,
                               bool only_top) {
    const auto sprite_ref = ObjectsMap::toSprite(catalog, object.type);
    if (!sprite_ref.has_value())
        return;

    Sprite& sprite = texture_manager.get(sprite_ref->getTextureID());
    auto src = sprite_ref->source(sprite).value();
    auto dst = this->objectDestination(object);

    if (only_top) {
        const auto& def = catalog.getObject(object.type);
        const int top_h = dst.GetH() - def.height * UIConstants::TILE_HEIGHT;
        if (top_h <= 0)
            return;
        src.SetH(top_h);
        dst.SetH(top_h);
    }

    renderer.Copy(sprite.getTexture(), src, dst);
}

SDL2pp::Rect MapRenderer::objectDestination(const PermanentObjectModel& object) const {
    const ObjectDefinition& definition = catalog.getObject(object.type);

    // base solida (las celdas que bloquea el object)  en pixeles
    const int base_x = object.pos.x * UIConstants::TILE_WIDTH;
    const int base_width = definition.width * UIConstants::TILE_WIDTH;
    const int base_bottom = (object.pos.y + definition.height) * UIConstants::TILE_HEIGHT;

    // el sprite se dibuja a su tamano real
    const int sprite_width = definition.sprite.source_width;
    const int sprite_height = definition.sprite.source_height;

    const int left = base_x + (base_width - sprite_width) / 2;
    const int top = base_bottom - sprite_height;

    return SDL2pp::Rect(left, top, sprite_width, sprite_height);
}

std::vector<PermanentObjectModel> MapRenderer::objectsInDrawOrder(const MapModel& map) const {
    auto objects = map.objects;

    std::stable_sort(objects.begin(), objects.end(),
                     [this](const PermanentObjectModel& a, const PermanentObjectModel& b) {
                         return baseRow(a) < baseRow(b);
                     });

    return objects;
}

int MapRenderer::baseRow(const PermanentObjectModel& object) const {
    return object.pos.y + catalog.getObject(object.type).height;
}

std::vector<PlaceOfInterestModel> MapRenderer::obtainPlacesOfInterest(const MapModel& map) {
    std::vector<PlaceOfInterestModel> ans;

    for (const auto& object: map.objects) {
        const auto& def = catalog.getObject(object.type);
        if (!UIConstants::POI_IDS.count(def.id))
            continue;

        const uint16_t cx = object.pos.x + def.width / 2.0f;
        const uint16_t cy = object.pos.y + def.height / 2.0f;
        ans.push_back(PlaceOfInterestModel{def.name, WorldPosition{cx, cy}});
    }

    return ans;
}
