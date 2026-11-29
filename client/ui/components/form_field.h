#ifndef FORM_FIELD_H
#define FORM_FIELD_H

#include <string>

#include "../../resources/fonts/text_style.h"

#include "input_box.h"
#include "linear_layout.h"

class FormField: public LinearLayout {
private:
    InputBox* input;

public:
    FormField(int x, int y, int width, int height, std::string label, TextureManager& textures,
              TextManager& texts, std::function<void(const std::string&)> on_submit = nullptr,
              GapMode gap_mode = GapMode::EVENLY, int gap = 0,
              const TextStyle& label_style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 255)});

    const std::string& getText() const;

    void setFocus(bool new_focus);
};

#endif
