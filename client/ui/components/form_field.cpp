#include "form_field.h"

#include <cstddef>
#include <memory>
#include <utility>

#include "../../resources/fonts/text_style.h"

#include "label.h"

namespace {
constexpr int INPUT_HEIGHT = 80;
constexpr std::size_t MAX_LENGTH = 255;
}  // namespace

FormField::FormField(int x, int y, int width, int height, std::string label,
                     TextureManager& textures, TextManager& texts,
                     std::function<void(const std::string&)> on_submit, GapMode gap_mode, int gap,
                     const TextStyle& label_style):
        LinearLayout(x, y, width, height, Axis::COLUMN, gap_mode, gap) {
    const TextStyle style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 255)};

    addComponent(std::make_unique<Label>(0, 0, std::move(label), label_style, texts));

    auto input_box = std::make_unique<InputBox>(0, 0, width, INPUT_HEIGHT, MAX_LENGTH, textures,
                                                TextureID::INPUT_BOX, texts, style, on_submit);
    input = input_box.get();
    addComponent(std::move(input_box));
}

const std::string& FormField::getText() const { return input->getText(); }

void FormField::setFocus(bool new_focus) { this->input->setFocus(new_focus); }
