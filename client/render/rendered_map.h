#ifndef RENDERED_MAP_H
#define RENDERED_MAP_H

#include <SDL2pp/SDL2pp.hh>

struct RenderedMap {
    SDL2pp::Texture ground;
    SDL2pp::Texture permanent_objects_top;
};

#endif
