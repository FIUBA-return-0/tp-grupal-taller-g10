#ifndef SCREEN_H
#define SCREEN_H

#include <memory>
#include <utility>
#include <vector>

#include "../../core/context.h"
#include "../../input/i_event_handler.h"
#include "../components/panel.h"
#include "../i_renderable.h"

class Screen: public IEventHandler, public IRenderable {
private:
    std::vector<std::unique_ptr<Panel>> panels;

protected:
    Context& ctx;
    explicit Screen(Context& ctx): ctx(ctx) {}

public:
    virtual bool handleEvent(const SDL_Event& event) override;
    virtual void draw(SDL2pp::Renderer& renderer) override;

    void addPanel(std::unique_ptr<Panel> panel);

    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;
};

#endif
