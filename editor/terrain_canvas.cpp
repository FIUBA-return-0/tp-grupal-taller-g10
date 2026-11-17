#include "terrain_canvas.h"

#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <algorithm>
#include <cstdlib>

namespace {
constexpr int BaseCellSize = 32;
constexpr int SpriteCellSize = 16;  // pixeles de una celda en los spritesheets
const QPoint InvalidCell(-1, -1);   // el mouse esta fuera del mapa
}  // namespace

TerrainCanvas::TerrainCanvas(EditorController& controller, SpriteCache& sprites, QWidget* parent):
        QWidget(parent), controller(controller), sprites(sprites) {
    setMouseTracking(true);
    setCursor(Qt::CrossCursor);
    updateSize();
}

int TerrainCanvas::cellSize() const { return BaseCellSize * zoom_percent / 100; }

void TerrainCanvas::updateSize() {
    const auto& scenario = controller.getCurrentScenario();
    setFixedSize(scenario.getWidth() * cellSize(), scenario.getHeight() * cellSize());
}

void TerrainCanvas::selectTile(const world::TileId& id) {
    controller.selectTile(id);
    cancelPaint();
    tool = editor::EditorTool::TILE_BRUSH;
    selected_id = id;
    update();
}

void TerrainCanvas::selectObject(const world::ObjectDefinitionId& id) {
    controller.selectObject(id);
    cancelPaint();
    tool = editor::EditorTool::OBJECT_BRUSH;
    selected_id = id;
    update();
}

void TerrainCanvas::selectEraser() {
    controller.selectEraser();
    cancelPaint();
    tool = editor::EditorTool::ERASER;
    selected_id.clear();
    update();
}

void TerrainCanvas::refreshScenario() {
    cancelPaint();
    updateSize();
    updateHover(InvalidCell);
}

void TerrainCanvas::setZoom(int percent) {
    cancelPaint();
    if (percent < 50) {
        percent = 50;
    }
    if (percent > 200) {
        percent = 200;
    }
    zoom_percent = percent;
    updateSize();
    updateHover(InvalidCell);
}

void TerrainCanvas::setGrid(bool visible) {
    grid_visible = visible;
    update();
}

QPoint TerrainCanvas::cellAt(const QPointF& position) const {
    if (position.x() < 0 || position.y() < 0 || position.x() >= width() || position.y() >= height())
        return InvalidCell;
    int column = static_cast<int>(position.x()) / cellSize();
    int row = static_cast<int>(position.y()) / cellSize();
    return QPoint(column, row);
}

void TerrainCanvas::updateHover(QPoint cell) {
    hover_cell = cell;
    emit cellHovered(cell);
    update();
}

void TerrainCanvas::cancelPaint() {
    painting = false;
    previous_cell = InvalidCell;
}

void TerrainCanvas::paintTo(QPoint cell) {
    const auto& scenario = controller.getCurrentScenario();
    if (!scenario.is_cell_valid(cell.x(), cell.y())) {
        previous_cell = InvalidCell;
        return;
    }

    // si el mouse se movio rapido, pintamos tambien las celdas intermedias
    QPoint from = cell;
    if (scenario.is_cell_valid(previous_cell.x(), previous_cell.y())) {
        from = previous_cell;
    }
    const int dx = cell.x() - from.x();
    const int dy = cell.y() - from.y();
    const int steps = std::max(std::abs(dx), std::abs(dy));
    const int divisor = std::max(1, steps);  // Evita dividir por cero al hacer clic.
    bool changed = false;

    for (int i = 0; i <= steps; ++i) {
        const int x = from.x() + dx * i / divisor;
        const int y = from.y() + dy * i / divisor;
        if (controller.applyTo(x, y)) {
            changed = true;
        }
    }

    previous_cell = cell;
    if (changed) {
        emit scenarioEdited();
    } else if (tool == editor::EditorTool::OBJECT_BRUSH) {
        emit editRejected("No hay espacio para colocar el objeto en esa posicion.");
    }
}

void TerrainCanvas::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }
    cancelPaint();
    const QPoint cell = cellAt(event->position());
    painting = controller.getCurrentScenario().is_cell_valid(cell.x(), cell.y());
    updateHover(cell);
    if (painting)
        paintTo(cell);
}

void TerrainCanvas::mouseMoveEvent(QMouseEvent* event) {
    const QPoint cell = cellAt(event->position());
    if (painting && event->buttons().testFlag(Qt::LeftButton)) {
        if (tool != editor::EditorTool::OBJECT_BRUSH)
            paintTo(cell);
    } else {
        cancelPaint();
    }
    updateHover(cell);
}

void TerrainCanvas::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) {
        QWidget::mouseReleaseEvent(event);
        return;
    }
    const QPoint cell = cellAt(event->position());
    if (painting && tool != editor::EditorTool::OBJECT_BRUSH)
        paintTo(cell);
    cancelPaint();
    if (cell != hover_cell || tool != editor::EditorTool::OBJECT_BRUSH)
        updateHover(cell);
}

void TerrainCanvas::leaveEvent(QEvent* event) {
    previous_cell = InvalidCell;
    updateHover(InvalidCell);
    QWidget::leaveEvent(event);
}

const world::PlacedObject* TerrainCanvas::objectAt(QPoint cell) const {
    const auto& catalog = controller.getCatalog();

    for (const auto& object: controller.getCurrentScenario().getObjects()) {
        const auto& definition = catalog.getObject(object.definition_id);

        if (cell.x() >= object.x && cell.x() < object.x + definition.width &&
            cell.y() >= object.y && cell.y() < object.y + definition.height)
            return &object;
    }
    return nullptr;
}

QRect TerrainCanvas::footprintRect(const world::ObjectDefinition& definition, int x, int y) const {
    // celdas que ocupa el objeto en el mapa (para colisiones)
    const int size = cellSize();
    return QRect(x * size, y * size, definition.width * size, definition.height * size);
}

QRect TerrainCanvas::spriteRect(const world::ObjectDefinition& definition, const QPixmap& image,
                                int x, int y) const {
    const QRect footprint = footprintRect(definition, x, y);
    const int width = image.width() * cellSize() / SpriteCellSize;
    const int height = image.height() * cellSize() / SpriteCellSize;
    const int left = footprint.left() + (footprint.width() - width) / 2;
    const int top = footprint.top() + footprint.height() - height;
    return QRect(left, top, width, height);
}

void TerrainCanvas::drawPreview(QPainter& painter) {
    // es la preview de donde se va a dibujar en pantalla el objeto seleccionado
    if (!controller.getCurrentScenario().is_cell_valid(hover_cell.x(), hover_cell.y()) ||
        tool == editor::EditorTool::NONE)
        return;

    const int size = cellSize();
    QRect rect(hover_cell.x() * size, hover_cell.y() * size, size, size);
    const auto& catalog = controller.getCatalog();

    painter.save();
    painter.setOpacity(0.5);

    if (tool == editor::EditorTool::TILE_BRUSH) {
        const auto& definition = catalog.getTile(selected_id);
        QPixmap image = sprites.tile(definition);
        painter.drawPixmap(rect, image);

    } else if (tool == editor::EditorTool::OBJECT_BRUSH) {
        const auto& definition = catalog.getObject(selected_id);
        QPixmap image = sprites.object(definition);
        painter.drawPixmap(spriteRect(definition, image, hover_cell.x(), hover_cell.y()), image);
        rect = footprintRect(definition, hover_cell.x(), hover_cell.y());

    } else {
        const world::PlacedObject* object = objectAt(hover_cell);
        if (object != nullptr) {
            const auto& definition = catalog.getObject(object->definition_id);
            rect = footprintRect(definition, object->x, object->y);
        }
        painter.fillRect(rect, QColor("#c50000"));
    }

    painter.setOpacity(1.0);
    painter.setPen(QPen(Qt::white, 1, Qt::DashLine));
    painter.drawRect(rect.adjusted(0, 0, -1, -1));
    painter.restore();
}

void TerrainCanvas::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);
    painter.fillRect(event->rect(), QColor("#292d35"));

    const auto& scenario = controller.getCurrentScenario();
    const auto& catalog = controller.getCatalog();

    const int size = cellSize();
    const QRect exposed = event->rect();
    const int first_x = std::max(0, exposed.left() / size);
    const int last_x = std::min(scenario.getWidth() - 1, exposed.right() / size);
    const int first_y = std::max(0, exposed.top() / size);
    const int last_y = std::min(scenario.getHeight() - 1, exposed.bottom() / size);

    for (int y = first_y; y <= last_y; ++y) {
        for (int x = first_x; x <= last_x; ++x) {
            const std::string& tile_id = scenario.getTerrain(x, y);
            const auto& definition = catalog.getTile(tile_id);
            QPixmap image = sprites.tile(definition);
            QRect cell_rect(x * size, y * size, size, size);
            painter.drawPixmap(cell_rect, image);
        }
    }

    for (int row = 0; row <= scenario.getHeight(); ++row) {
        for (const auto& object: scenario.getObjects()) {
            const auto& definition = catalog.getObject(object.definition_id);
            if (object.y + definition.height != row) {
                continue;  // este objeto termina en otra fila
            }

            QPixmap image = sprites.object(definition);
            const QRect rect = spriteRect(definition, image, object.x, object.y);
            if (rect.intersects(exposed)) {
                painter.drawPixmap(rect, image);
            }
        }
    }
    if (grid_visible) {
        painter.setPen(QColor(0, 0, 0, 65));
        for (int x = first_x; x <= last_x + 1; ++x)
            painter.drawLine(x * size, exposed.top(), x * size, exposed.bottom());
        for (int y = first_y; y <= last_y + 1; ++y)
            painter.drawLine(exposed.left(), y * size, exposed.right(), y * size);
    }

    drawPreview(painter);
}
