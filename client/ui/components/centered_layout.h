#ifndef CENTERED_LAYOUT_H
#define CENTERED_LAYOUT_H

#include <memory>
#include <numeric>
#include <utility>
#include <vector>

#include "../../input/i_event_handler.h"
#include "../../ui/i_renderable.h"

#include "panel.h"

class CenteredLayout: public Panel {
protected:
    void updateLayout() override;

public:
    CenteredLayout(int x, int y, int width, int height);
};

#endif
