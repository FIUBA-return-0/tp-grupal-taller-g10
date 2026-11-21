#include "map_view.h"

MapView::MapView(TextureManager& texture_manager, Camera& camera):
        texture_manager(texture_manager), camera(camera) {}

void MapView::draw(SDL2pp::Renderer& renderer) {
    if (!map)
        return;

    auto origin = this->camera.getTopLeftVisible();
    WorldAssetPosition src_origin = {std::max(0.0f, origin.x), std::max(0.0f, origin.y)};

    const float view_width = static_cast<float>(UIConstants::SCREEN_WIDTH) / camera.getZoom();
    const float view_height = static_cast<float>(UIConstants::SCREEN_HEIGHT) / camera.getZoom();

    const auto tex_size = map->GetSize();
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

    if (SDL_RenderCopyF(renderer.Get(), this->map.value().Get(), &src, &dst) != 0) {
        throw std::runtime_error("Error con SDL_RenderCopyF en MapView");
    }
}

void MapView::setMap(SDL2pp::Texture&& texture) { this->map = std::move(texture); }
