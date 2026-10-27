#ifndef LABEL_H
#define LABEL_H

#include <string>

#include "../../render/text_manager.h"

#include "ui_component.h"

class Label: public UIComponent {

private:
    int x, y;
    std::string text;
    TextStyle style;

    TextManager& text_texture;

public:
    Label(int x, int y, std::string text, const TextStyle& style, TextManager& texts);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
