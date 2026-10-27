#ifndef CENTERED_LAYOUT_H
#define CENTERED_LAYOUT_H

#include <memory>
#include <numeric>
#include <utility>
#include <vector>

#include "../../input/i_event_handler.h"
#include "../../ui/i_renderable.h"

#include "ui_component.h"

class CenteredLayout: public UIComponent {
private:
    std::vector<std::unique_ptr<UIComponent>> components;

    void updateLayout();

public:
    CenteredLayout(int x, int y, int width, int height);
    void addComponent(std::unique_ptr<UIComponent> component);

    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;
};

#endif
