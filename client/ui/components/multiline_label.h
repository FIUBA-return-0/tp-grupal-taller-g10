#ifndef MULTILINE_LABEL_H
#define MULTILINE_LABEL_H

#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../../render/text_manager.h"
#include "../../render/text_style.h"

#include "ui_component.h"

class MultilineLabel: public UIComponent {
private:
    std::string text;
    TextStyle style;

    TextManager& texts;

    std::vector<std::string> lines;
    std::vector<SDL2pp::Texture> textures;
    int line_height = 0;

    void rebuild();

public:
    MultilineLabel(int x, int y, std::string text, const TextStyle& style, TextManager& texts);

    void setText(std::string new_text);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
