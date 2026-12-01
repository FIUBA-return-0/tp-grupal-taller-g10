#ifndef INPUT_BOX_H
#define INPUT_BOX_H

#include <algorithm>
#include <functional>
#include <optional>
#include <string>
#include <utility>

#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"

#include "ui_component.h"

class InputBox: public UIComponent {
private:
    TextureManager& textures;
    TextManager& text_texture;
    TextureID frame_id;
    TextStyle style;

    std::size_t max_length;
    std::string text;
    bool focused = false;

    // textura del texto escrito (no se guarda en el cache del TextManager
    // que si no acumularia una textura por cada letra tipeada)
    std::optional<SDL2pp::Texture> rendered_text;
    bool text_changed = true;

    std::function<void(const std::string&)> on_submit;

    void insertText(const std::string&);

    void handleTextInput(const SDL_Event& event);

    bool handleKeyDown(const SDL_Event& event);

    bool handlePaste(const SDL_Event& event);

    void eraseLastChar();  // backspace

    int drawText(SDL2pp::Renderer& renderer);

    void drawCursor(SDL2pp::Renderer& renderer, int text_width);

public:
    InputBox(int x, int y, int width, int height, std::size_t max_length, TextureManager& textures,
             TextureID frame_id, TextManager& texts, const TextStyle& style,
             std::function<void(const std::string&)> on_submit);

    const std::string& getText() const;

    void clear();

    void setFocus(bool value);

    void addText(const std::string& text);

    bool handleEvent(const SDL_Event& event) override;

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
