#ifndef I_SCREEN_H
#define I_SCREEN_H

#include <memory>

#include "../components/panel.h"

class IScreen {
public:
    virtual void addPanel(std::unique_ptr<Panel> panel) = 0;
    virtual void draw(SDL2pp::Renderer& renderer) = 0;
    virtual void handleEvent(const SDL_Event& event) = 0;

    virtual ~IScreen() = default;
};

#endif
