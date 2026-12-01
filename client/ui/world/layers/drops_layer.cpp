#include "drops_layer.h"

#include <cmath>

namespace DropStyle {
// de 10px para que sea mas chico que la tile de 16px
constexpr int DROP_SIZE_PX = 10;

// para la animacion de flotar
constexpr float FLOATING_AMPLITUDE_PX = 1.5f;
constexpr float FLOATING_SPEED = 4.0f;

// sombra abajo del item
constexpr int SHADOW_W_PX = 8;
constexpr int SHADOW_H_PX = 2;
constexpr uint8_t SHADOW_ALPHA = 90;
}  // namespace DropStyle

DropsLayer::DropsLayer(GameState& game_state, TextureManager& textures, Camera& camera,
                       const ItemMap& item_map, WorldSounds& sounds):
        game_state(game_state),
        textures(textures),
        camera(camera),
        item_map(item_map),
        sounds(sounds),
        drops(game_state.getDrops()) {}


void DropsLayer::update(float delta_time) {
    this->past_time += delta_time;
    this->playPickupSounds();
}

void DropsLayer::playPickupSounds() {
    for (const WorldPosition& tile: game_state.consumePickedUpDrops()) {
        const WorldAssetPosition pos = camera.fromWorldtoWorldAssetSpritePossition(tile);
        sounds.dropPickedUp(pos);
    }
}

void DropsLayer::draw(SDL2pp::Renderer& renderer) {
    const int zoom = this->camera.getZoom();
    const int size = DropStyle::DROP_SIZE_PX * zoom;
    const int tile_w = UIConstants::TILE_WIDTH * zoom;
    const int tile_h = UIConstants::TILE_HEIGHT * zoom;

    for (const auto& [id, drop]: this->drops) {
        const auto sprite_ref = this->item_map.getSprite(drop.type, drop.quality);

        if (!sprite_ref.has_value()) {
            continue;
        }

        const ScreenPosition tile_pos = this->camera.fromWorldtoScreenPossition(drop.position);
        const int x = tile_pos.x + (tile_w - size) / 2;
        const int y = tile_pos.y + (tile_h - size) / 2;


        if (!this->camera.isVisible({static_cast<int16_t>(x), static_cast<int16_t>(y)}, size, size))
            continue;  // no es visible en la camara

        // sombra abajo del item
        renderer.SetDrawColor(0, 0, 0, DropStyle::SHADOW_ALPHA);
        renderer.FillRect(SDL2pp::Rect(tile_pos.x + (tile_w - DropStyle::SHADOW_W_PX * zoom) / 2,
                                       y + size - (DropStyle::SHADOW_H_PX * zoom) / 2,
                                       DropStyle::SHADOW_W_PX * zoom,
                                       DropStyle::SHADOW_H_PX * zoom));

        // el item sube y baja verticalmente por la animacion
        Sprite& sprite = this->textures.get(sprite_ref->getTextureID());
        const SDL2pp::Rect dst(x, y + this->floatHeight(id), size, size);
        renderer.Copy(sprite.getTexture(), sprite_ref->source(sprite), dst);
    }
}

int DropsLayer::floatHeight(uint32_t drop_id) const {
    // cada item dropeado arranca en una fase distinta (segun id) para que no floten sincronizados
    const float phase = static_cast<float>(drop_id % 7);
    const float wave =
            std::sin(this->past_time * DropStyle::FLOATING_SPEED + phase);  // fx seno entre -1 y 1
    const float offset_px = wave * DropStyle::FLOATING_AMPLITUDE_PX;

    return static_cast<int>(std::lround(offset_px * this->camera.getZoom()));
}
