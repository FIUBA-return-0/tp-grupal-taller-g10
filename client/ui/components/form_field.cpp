#include "form_field.h"

#include <cstddef>
#include <memory>
#include <utility>

#include "../../resources/fonts/text_style.h"

#include "label.h"

namespace FormFieldLayout {
constexpr std::size_t MAX_LENGTH = 255;  // caracteres que se pueden escribir
}  // namespace FormFieldLayout

FormField::FormField(int x, int y, int width, int height, std::string label,
                     TextureManager& textures, TextManager& texts,
                     std::function<void(const std::string&)> on_submit, GapMode gap_mode, int gap,
                     const TextStyle& label_style):
        LinearLayout(x, y, width, height, Axis::COLUMN, gap_mode, gap) {
    const TextStyle style = {FontID::BODY, UIColors::BLACK};

    addComponent(std::make_unique<Label>(0, 0, std::move(label), label_style, texts));

    auto input_box =
            std::make_unique<InputBox>(0, 0, width, INPUT_HEIGHT, FormFieldLayout::MAX_LENGTH,
                                       textures, TextureID::INPUT_BOX, texts, style, on_submit);
    input = input_box.get();
    addComponent(std::move(input_box));
}

const std::string& FormField::getText() const { return input->getText(); }

void FormField::setFocus(bool new_focus) { this->input->setFocus(new_focus); }

void FormField::addText(const std::string& text) { this->input->addText(text); }
