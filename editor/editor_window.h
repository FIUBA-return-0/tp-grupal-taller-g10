
#ifndef EDITOR_EDITOR_WINDOW_H
#define EDITOR_EDITOR_WINDOW_H

#include <QMainWindow>
#include <string>

#include "editor_controller.h"
#include "sprite_cache.h"

namespace Ui {
class EditorWindow;
}

class QCloseEvent;
class TerrainCanvas;

class EditorWindow: public QMainWindow {
    Q_OBJECT

private:
    Ui::EditorWindow* ui;
    EditorController controller;
    SpriteCache sprites;
    TerrainCanvas* canvas;

    void connectSignals();
    void populatePalettes();
    static bool fromGameOnly(const std::string& id);
    void selectCurrentBrush();
    void changeScenario(int index);
    void changeZoom(int index);
    void changeEraser(bool enabled);
    void markModified();
    void showEditError(const QString& reason);
    void showCell(QPoint cell);
    void updateScenarioLabel();
    void importWorld();
    void saveWorld();
    void resizeScenario();
    void exportWorld();
    QString scenarioName(const std::string& name) const;

protected:
    void closeEvent(QCloseEvent* event) override;

public:
    explicit EditorWindow(QWidget* parent = nullptr);
    ~EditorWindow() override;
};

#endif
