#include "multiline_label.h"

#include <algorithm>
#include <sstream>
#include <utility>

MultilineLabel::MultilineLabel(int x, int y, std::string text, const TextStyle& style,
                               TextManager& texts):
        UIComponent(x, y, 0, 0), text(std::move(text)), style(style), texts(texts) {
    rebuild();
}

void MultilineLabel::setText(std::string new_text) {
    if (new_text == text)
        return;
    text = std::move(new_text);
    rebuild();
}

void MultilineLabel::draw(SDL2pp::Renderer& renderer) {
    if (!visible)
        return;

    if (textures.empty()) {
        for (const std::string& line: lines) {
            SDL2pp::Surface surface = texts.renderLine(style.font, style.color, line);
            textures.emplace_back(renderer, surface);
        }
    }

    int line_y = y;
    for (SDL2pp::Texture& texture: textures) {
        renderer.Copy(texture, SDL2pp::NullOpt,
                      SDL2pp::Rect(x, line_y, texture.GetWidth(), texture.GetHeight()));
        line_y += line_height;
    }
}

void MultilineLabel::rebuild() {
    lines.clear();
    textures.clear();
    width = 0;

    std::istringstream stream(text);
    std::string line;

    while (std::getline(stream, line)) {
        if (line.empty()) {
            line = " ";
        }
        width = std::max(width, texts.getTextSize(style.font, line).width);
        lines.push_back(line);
    }

    line_height = texts.getTextSize(style.font, "A").height + 2;
    height = static_cast<int>(lines.size()) * line_height;
}
