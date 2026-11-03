#include "label.h"

Label::Label(int x, int y, std::string text, const TextStyle& style, TextManager& texts):
        UIComponent(x, y, 0, 0), text(std::move(text)), style(style), text_texture(texts) {
    updateDimentions();
}

void Label::updateDimentions() {
    Dimention dimentions = this->text_texture.getTextSize(style.font, this->text);

    this->width = dimentions.width;
    this->height = dimentions.height;
}

void Label::setText(std::string&& new_text) {
    text = std::move(new_text);
    this->updateDimentions();
}

void Label::draw(SDL2pp::Renderer& renderer) {
    if (!text.empty()) {
        SDL2pp::Texture& texture = text_texture.getText(renderer, style.font, style.color, text);
        SDL2pp::Rect rect(x, y, texture.GetWidth(), texture.GetHeight());
        renderer.Copy(texture, SDL2pp::NullOpt, rect);
    }
}
