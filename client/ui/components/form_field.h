#ifndef FORM_FIELD_H
#define FORM_FIELD_H

#include <string>

#include "../../resources/fonts/text_style.h"
#include "../constants.h"

#include "input_box.h"
#include "linear_layout.h"

class FormField: public LinearLayout {
private:
    InputBox* input;

public:
    // medidas tipicas de un campo: el titulo arriba y la caja de texto abajo
    static constexpr int TITLE_HEIGHT = 32;
    static constexpr int INPUT_HEIGHT = 80;
    static constexpr int DEFAULT_WIDTH = 500;
    static constexpr int DEFAULT_HEIGHT = TITLE_HEIGHT + INPUT_HEIGHT;

    FormField(int x, int y, int width, int height, std::string label, TextureManager& textures,
              TextManager& texts, std::function<void(const std::string&)> on_submit = nullptr,
              GapMode gap_mode = GapMode::EVENLY, int gap = 0,
              const TextStyle& label_style = {FontID::BODY, UIColors::BLACK});

    const std::string& getText() const;

    void setFocus(bool new_focus);
    void addText(const std::string& text);
};

#endif
