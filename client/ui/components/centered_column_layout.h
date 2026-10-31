#ifndef CENTERED_ROW_LAYOUT_H
#define CENTERED_ROW_LAYOUT_H

#include <memory>
#include <numeric>
#include <utility>
#include <vector>

#include "../../input/i_event_handler.h"
#include "../../ui/i_renderable.h"

#include "panel.h"

class CenteredColumnLayout: public Panel {
public:
    CenteredColumnLayout(int x, int y, int width, int height);
    void updateLayout() override;
};

#endif
