#ifndef MINIMAP_MAP_IMAGE_H
#define MINIMAP_MAP_IMAGE_H

#include <string>
#include <vector>

#include "../../resources/fonts/text_manager.h"
#include "../../state/models/place_of_interest_model.h"
#include "../../state/models/player_model.h"

#include "image.h"

class MinimapMapImage: public Image {
private:
    TextManager& text_manager;
    std::string map_name;
    const std::vector<MinimapPlayerModel>& player_models;
    std::vector<PlaceOfInterestModel>& places_of_interest;
    float scale;

    void renderPoint(SDL2pp::Renderer& renderer, const std::string& label, WorldPosition pos,
                     SDL2pp::Color point_color, SDL2pp::Color label_color);

public:
    MinimapMapImage(int x, int y, int w, int h, SDL2pp::Texture& texture, TextManager& text_manager,
                    std::string map_name, const std::vector<MinimapPlayerModel>& player_models,
                    std::vector<PlaceOfInterestModel>& places_of_interest, float scale);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
