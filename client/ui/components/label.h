#ifndef LABEL_H
#define LABEL_H

#include <string>
#include <utility>

#include "../../resources/fonts/text_manager.h"
#include "../../resources/fonts/text_style.h"
#include "../dimention.h"

#include "ui_component.h"

class Label: public UIComponent {
private:
    std::string text;
    TextStyle style;

    TextManager& text_texture;

    void updateDimentions();

public:
    Label(int x, int y, std::string text, const TextStyle& style, TextManager& texts);

    void setText(const std::string& new_text);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
