#ifndef FORM_FIELD_H
#define FORM_FIELD_H

#include <string>

#include "input_box.h"
#include "linear_layout.h"

class FormField: public LinearLayout {
private:
    InputBox* input;

public:
    FormField(int x, int y, int width, int height, std::string label, TextureManager& textures,
              TextManager& texts, GapMode gap_mode = GapMode::EVENLY, int gap = 0);

    const std::string& getText() const;

    void setFocus(bool new_focus);
};

#endif
