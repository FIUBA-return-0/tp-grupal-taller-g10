#ifndef RENDERED_MAP_H
#define RENDERED_MAP_H

#include <utility>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../state/models/place_of_interest_model.h"

struct RenderedMap {
    SDL2pp::Texture ground;
    SDL2pp::Texture permanent_objects_top;
    std::vector<PlaceOfInterestModel> places_of_interest;

    RenderedMap(SDL2pp::Texture ground, SDL2pp::Texture permanent_objects_top):
            ground(std::move(ground)),
            permanent_objects_top(std::move(permanent_objects_top)),
            places_of_interest(0) {}
};

#endif
