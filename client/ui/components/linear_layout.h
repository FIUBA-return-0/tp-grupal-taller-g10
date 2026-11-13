#ifndef LINEAR_LAYOUT_H
#define LINEAR_LAYOUT_H

#include "panel.h"


enum class Axis { ROW, COLUMN };

enum class GapMode { EVENLY, FIXED };

enum class Alignment { START, CENTER, END };

class LinearLayout: public Panel {
private:
    Axis axis;
    GapMode gap_mode;
    int fixed_gap;              // si es evenly esto se ignora
    Alignment main_alignment;   // como se ubican los componentes a lo largo de fila/columna
    Alignment cross_alignment;  // como se alinea cada componente en la direccion perpendicular

    static int alignmentOffset(int free_space, Alignment alignment);

public:
    LinearLayout(int x, int y, int width, int height, Axis axis, GapMode gap_mode,
                 int fixed_gap = 0, Alignment main_alignment = Alignment::CENTER,
                 Alignment cross_alignment = Alignment::CENTER);

    void updateLayout() override;
};

#endif
