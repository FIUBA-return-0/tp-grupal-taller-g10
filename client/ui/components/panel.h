#ifndef COMPONENT_PANEL_H
#define COMPONENT_PANEL_H

#include <memory>
#include <utility>
#include <vector>

#include "ui_component.h"

class Panel: public UIComponent {
protected:
    std::vector<std::unique_ptr<UIComponent>> children;

public:
    Panel(int x, int y, int width, int height);

    void setPosition(int x, int y) override;

    void addComponent(std::unique_ptr<UIComponent> component);

    void clearComponents();

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    virtual void updateLayout();
};

#endif
