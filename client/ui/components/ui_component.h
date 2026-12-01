#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include "../../input/i_event_handler.h"
#include "../interfaces/i_renderable.h"

class UIComponent: public IEventHandler, public IRenderable {
protected:
    int x, y;
    int width, height;
    bool visible = true;

public:
    UIComponent(const UIComponent&) = delete;
    UIComponent& operator=(const UIComponent&) = delete;

    int getX() const;

    int getY() const;

    int getWidth() const;

    int getHeight() const;

    void setVisible(bool visible);

    bool isVisible() const;

    virtual void setPosition(int x, int y);

    bool isMouseOver(int pos_mouse_x, int pos_mouse_y);

    bool handleEvent(const SDL_Event&) override { return false; }

    UIComponent(int x, int y, int width, int height);

    ~UIComponent() override = default;
};

#endif
