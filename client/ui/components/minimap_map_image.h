#ifndef MINIMAP_MAP_IMAGE_H
#define MINIMAP_MAP_IMAGE_H

#include <string>
#include <vector>

#include "../../resources/fonts/text_manager.h"
#include "../../state/models/player_model.h"

#include "image.h"

class MinimapMapImage: public Image {
private:
    TextManager& text_manager;
    std::string map_name;
    const std::vector<MinimapPlayerModel>& player_models;
    float scale;

public:
    MinimapMapImage(int x, int y, int w, int h, SDL2pp::Texture& texture, TextManager& text_manager,
                    std::string map_name, const std::vector<MinimapPlayerModel>& player_models,
                    float scale);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
