#ifndef CENTERED_GAPPED_ROW_LAYOUT_H
#define CENTERED_GAPPED_ROW_LAYOUT_H

#include <memory>
#include <numeric>
#include <utility>
#include <vector>

#include "../../input/i_event_handler.h"
#include "../../ui/i_renderable.h"

#include "panel.h"

class CenteredGappedRowLayout: public Panel {
private:
    int gap;

public:
    CenteredGappedRowLayout(int x, int y, int width, int height, int gap);
    void updateLayout() override;
};

#endif
