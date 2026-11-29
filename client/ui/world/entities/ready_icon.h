#ifndef READY_ICON_H
#define READY_ICON_H

#include <SDL2pp/SDL2pp.hh>

#include "../../../resources/graphics/texture_manager.h"
#include "../../interfaces/i_updatable.h"

class ReadyIcon: public IUpdatable {
private:
    TextureManager& textures;

    float past_time = 0.0f;
    float wave = 0.0f;

public:
    explicit ReadyIcon(TextureManager& textures);

    void update(float delta_time) override;
    void drawAbove(SDL2pp::Renderer& renderer, const SDL2pp::Rect& target, int zoom);
    void drawBeside(SDL2pp::Renderer& renderer, const SDL2pp::Rect& target, int zoom);
};

#endif
