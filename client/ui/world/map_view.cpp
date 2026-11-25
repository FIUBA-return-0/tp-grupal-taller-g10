#include "map_view.h"

MapView::MapView(GameState& game_state, Camera& camera, TextureManager& texture_manager,
                 std::function<void()> on_map_change):
        game_state(game_state),
        camera(camera),
        map_renderer(texture_manager, catalog),
        on_map_change(on_map_change) {}

void MapView::drawLayer(SDL2pp::Renderer& renderer, const SDL2pp::Texture& layer_tex) {
    const auto& tex = layer_tex;

    auto origin = this->camera.getTopLeftVisible();
    WorldAssetPosition src_origin = {std::max(0.0f, origin.x), std::max(0.0f, origin.y)};

    const float view_width = static_cast<float>(UIConstants::SCREEN_WIDTH) / camera.getZoom();
    const float view_height = static_cast<float>(UIConstants::SCREEN_HEIGHT) / camera.getZoom();

    const auto tex_size = tex.GetSize();
    const float vis_w = std::min<float>(view_width, tex_size.x);
    const float vis_h = std::min<float>(view_height, tex_size.y);

    SDL_Rect src{static_cast<int>(std::floor(src_origin.x)),
                 static_cast<int>(std::floor(src_origin.y)), static_cast<int>(std::ceil(vis_w)) + 1,
                 static_cast<int>(std::ceil(vis_h)) + 1};
    src.w = std::min(src.w, tex_size.x - src.x);
    src.h = std::min(src.h, tex_size.y - src.y);

    auto zoom = static_cast<float>(camera.getZoom());
    const float frac_x = (origin.x - std::floor(origin.x));
    const float frac_y = (origin.y - std::floor(origin.y));
    const float dst_x = (origin.x < 0 ? -origin.x : -frac_x) * zoom;
    const float dst_y = (origin.y < 0 ? -origin.y : -frac_y) * zoom;

    SDL_FRect dst{dst_x, dst_y, src.w * zoom, src.h * zoom};

    if (SDL_RenderCopyF(renderer.Get(), tex.Get(), &src, &dst) != 0) {
        throw std::runtime_error("Error con SDL_RenderCopyF en MapView");
    }
}

void MapView::updateMapIfNeeded(SDL2pp::Renderer& renderer) {
    auto server_map = this->game_state.getCurrentMapName();
    if (!server_map.has_value())
        return;

    if (this->current_map_name.has_value() && this->current_map_name.value() == server_map.value())
        return;

    this->on_map_change();

    const auto map = this->game_state.getCurrentMap();
    auto it = maps.find(map->name);

    if (it == maps.end()) {
        this->maps.emplace(map->name, this->map_renderer.renderMap(renderer, *map));
    }

    this->current_map_name.emplace(map->name);
    this->camera.setNewMapSize(map->width, map->height);
}

void MapView::drawGround(SDL2pp::Renderer& renderer) {
    this->updateMapIfNeeded(renderer);

    if (!current_map_name.has_value())
        return;

    this->drawLayer(renderer, this->maps.at(current_map_name.value()).ground);
}

void MapView::drawPermanentObjects(SDL2pp::Renderer& renderer) {
    this->updateMapIfNeeded(renderer);

    if (!current_map_name.has_value())
        return;

    this->drawLayer(renderer, this->maps.at(current_map_name.value()).permanent_objects_top);
}
