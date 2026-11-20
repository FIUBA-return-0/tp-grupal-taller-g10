#include "input_box.h"

namespace {
constexpr int MIN_VISIBLE_WIDTH = 0;
constexpr int PADDING = 18;
constexpr int CURSOR_WIDTH = 2;
constexpr uint32_t CURSOR_BLINK_MS = 500;
const SDL2pp::Color PLACEHOLDER_COLOR(170, 170, 170, 255);
}  // namespace

InputBox::InputBox(int x, int y, int width, int height, std::size_t max_length,
                   TextureManager& textures, TextureID frame_id, TextManager& texts,
                   const TextStyle& style, std::function<void(const std::string&)> on_submit):
        UIComponent(x, y, width, height),
        textures(textures),
        text_texture(texts),
        frame_id(frame_id),
        style(style),
        max_length(max_length),
        on_submit(std::move(on_submit)) {}


const std::string& InputBox::getText() const { return this->text; }

void InputBox::clear() {
    this->text.clear();
    this->text_changed = true;
}

void InputBox::setFocus(bool value) {
    if (this->focused == value)
        return;

    this->focused = value;

    if (this->focused) {
        SDL_StartTextInput();
    } else {
        SDL_StopTextInput();
    }
}

void InputBox::eraseLastChar() {
    if (this->text.empty())
        return;

    this->text.pop_back();
    this->text_changed = true;
}

bool InputBox::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        setFocus(isMouseOver(event.button.x, event.button.y));
        return false;  // lo necesitan ver otros input boxs para perder el foco
    }

    if (!this->focused)
        return false;

    if (event.type == SDL_TEXTINPUT) {
        handleTextInput(event);

    } else if (event.type == SDL_KEYDOWN) {
        handleKeyDown(event.key.keysym.sym);

    } else {
        return false;
    }

    return true;
}

void InputBox::handleTextInput(const SDL_Event& event) {
    const std::string input = event.text.text;

    if (this->text.size() + input.size() <= this->max_length) {
        this->text += input;
        this->text_changed = true;
    }
}

void InputBox::handleKeyDown(SDL_Keycode key) {
    switch (key) {
        case SDLK_BACKSPACE:
            eraseLastChar();
            break;

        case SDLK_RETURN:

        case SDLK_KP_ENTER:
            if (this->on_submit)
                on_submit(text);
            break;

        case SDLK_ESCAPE:
            setFocus(false);
            break;

        default:
            break;
    }
}

void InputBox::draw(SDL2pp::Renderer& renderer) {
    SDL2pp::Rect rect(x, y, width, height);
    renderer.Copy(textures.get(frame_id).getTexture(), SDL2pp::NullOpt, rect);

    const int text_width = drawText(renderer);

    drawCursor(renderer, text_width);
}

int InputBox::drawText(SDL2pp::Renderer& renderer) {
    if (text_changed) {
        rendered_text.reset();
        if (!text.empty()) {
            SDL2pp::Surface surface = text_texture.renderLine(style.font, style.color, text);
            rendered_text.emplace(renderer, surface);
        }
        text_changed = false;
    }

    if (!rendered_text)
        return 0;

    SDL2pp::Texture& texture = *rendered_text;

    const int available_width = std::max(MIN_VISIBLE_WIDTH, width - 2 * PADDING);

    const int visible_width = std::min(texture.GetWidth(), available_width);

    if (visible_width == 0)
        return 0;

    const int text_y = y + (height - texture.GetHeight()) / 2;

    renderer.Copy(
            texture,
            SDL2pp::Rect(texture.GetWidth() - visible_width, 0, visible_width, texture.GetHeight()),
            SDL2pp::Rect(x + PADDING, text_y, visible_width, texture.GetHeight()));

    return visible_width;
}

void InputBox::drawCursor(SDL2pp::Renderer& renderer, int text_width) {
    const bool cursor_visible = (SDL_GetTicks() / CURSOR_BLINK_MS) % 2 == 0;

    if (!focused || !cursor_visible)
        return;

    renderer.SetDrawColor(style.color.r, style.color.g, style.color.b, style.color.a);

    renderer.FillRect(SDL2pp::Rect(x + PADDING + text_width, y + PADDING, CURSOR_WIDTH,
                                   std::max(0, height - 2 * PADDING)));
}
