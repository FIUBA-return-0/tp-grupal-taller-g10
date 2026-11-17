#ifndef EDITOR_TERRAIN_CANVAS_H
#define EDITOR_TERRAIN_CANVAS_H

#include <QPoint>  // coords {x,y}
#include <QWidget>
#include <string>

#include "editor_controller.h"
#include "sprite_cache.h"

class QPainter;

// hereda de QWidget para recibir eventos del mouse, dibujar contenido, etc
class TerrainCanvas: public QWidget {
    Q_OBJECT

private:
    EditorController& controller;
    SpriteCache& sprites;
    editor::EditorTool tool = editor::EditorTool::NONE;
    std::string selected_id;
    int zoom_percent = 100;
    bool grid_visible = true;
    bool painting = false;
    QPoint previous_cell{-1, -1};  // para no dejar huecos sin pintar
    QPoint hover_cell{-1, -1};     // para mostrar en que celda estamos parados

    QPoint cellAt(const QPointF& position) const;
    void updateHover(QPoint cell);
    void paintTo(QPoint cell);
    void cancelPaint();
    void updateSize();
    const world::PlacedObject* objectAt(QPoint cell) const;
    QRect footprintRect(const world::ObjectDefinition& definition, int x, int y) const;
    QRect spriteRect(const world::ObjectDefinition& definition, const QPixmap& image, int x,
                     int y) const;
    void drawPreview(QPainter& painter);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

public:
    TerrainCanvas(EditorController& controller, SpriteCache& sprites, QWidget* parent = nullptr);

    int cellSize() const;
    void selectTile(const world::TileId& id);
    void selectObject(const world::ObjectDefinitionId& id);
    void selectEraser();
    void refreshScenario();
    void setZoom(int percent);
    void setGrid(bool visible);

signals:
    void scenarioEdited();                     // el canvas avisa que se modifico el escenario
    void cellHovered(QPoint cell);             // el canvas informa coords del mouse
    void editRejected(const QString& reason);  // el canvas no pudo colocar x objeto
};

#endif
