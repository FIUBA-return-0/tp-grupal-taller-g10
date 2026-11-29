#ifndef I_RENDERABLE_H
#define I_RENDERABLE_H

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

class IRenderable {
public:
    virtual void draw(SDL2pp::Renderer& renderer) = 0;

    virtual ~IRenderable() = default;
};

#endif
