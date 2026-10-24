#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include <functional>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

class UIComponent {
public:
    virtual void draw(SDL2pp::Renderer& renderer) = 0;

    virtual void handleEvent(const SDL_Event& event) = 0;

    virtual ~UIComponent() = default;
};

#endif
