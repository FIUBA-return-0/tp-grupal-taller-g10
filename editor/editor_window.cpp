#include "editor_window.h"

#include <QCloseEvent>
#include <QFileDialog>
#include <QIcon>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QSignalBlocker>
#include <algorithm>
#include <exception>
#include <string>
#include <vector>

#include "terrain_canvas.h"
#include "ui_editor_window.h"

EditorWindow::EditorWindow(QWidget* parent): QMainWindow(parent), ui(new Ui::EditorWindow) {
    ui->setupUi(this);
    canvas = new TerrainCanvas(controller, sprites);
    ui->mapScrollArea->setWidget(canvas);

    for (const auto& scenario: controller.getScenarios()) {
        ui->scenarioComboBox->addItem(scenarioName(scenario.getName()));
    }
    for (int zoom: {50, 100, 150, 200}) {
        QString text = QString::number(zoom) + "%";
        ui->zoomComboBox->addItem(text, zoom);
    }
    ui->zoomComboBox->setCurrentIndex(ui->zoomComboBox->findData(100));
    canvas->setGrid(ui->gridCheckBox->isChecked());

    populatePalettes();
    connectSignals();
    updateScenarioLabel();
    selectCurrentBrush();
}

void EditorWindow::connectSignals() {
    connect(ui->scenarioComboBox, &QComboBox::currentIndexChanged, this,
            &EditorWindow::changeScenario);
    connect(ui->zoomComboBox, &QComboBox::currentIndexChanged, this, &EditorWindow::changeZoom);
    connect(ui->gridCheckBox, &QCheckBox::toggled, canvas, &TerrainCanvas::setGrid);

    connect(ui->paletteList, &QListWidget::currentItemChanged, this,
            &EditorWindow::selectCurrentBrush);
    connect(ui->paletteList, &QListWidget::itemClicked, this, &EditorWindow::selectCurrentBrush);
    connect(ui->paletteTabs, &QTabWidget::currentChanged, this, &EditorWindow::selectCurrentBrush);
    connect(ui->actionEraser, &QAction::triggered, this, &EditorWindow::changeEraser);

    connect(canvas, &TerrainCanvas::scenarioEdited, this, &EditorWindow::markModified);
    connect(canvas, &TerrainCanvas::cellHovered, this, &EditorWindow::showCell);
    connect(canvas, &TerrainCanvas::editRejected, this, &EditorWindow::showEditError);
    connect(ui->actionImport, &QAction::triggered, this, &EditorWindow::importWorld);
    connect(ui->actionExport, &QAction::triggered, this, &EditorWindow::exportWorld);
    connect(ui->resizeButton, &QPushButton::clicked, this, &EditorWindow::resizeScenario);
    connect(ui->actionQuit, &QAction::triggered, this, &QWidget::close);
}

void EditorWindow::changeScenario(int index) {
    if (index < 0) {
        return;
    }
    controller.selectScenario(static_cast<std::size_t>(index));
    canvas->refreshScenario();
    updateScenarioLabel();
}

void EditorWindow::changeZoom(int index) {
    if (index >= 0) {
        int percent = ui->zoomComboBox->itemData(index).toInt();
        canvas->setZoom(percent);
    }
}

void EditorWindow::changeEraser(bool enabled) {
    if (enabled) {
        canvas->selectEraser();
        ui->statusbar->showMessage("Erase");
    } else {
        selectCurrentBrush();
    }
}

void EditorWindow::markModified() { setWindowModified(true); }

void EditorWindow::showEditError(const QString& reason) {
    ui->statusbar->showMessage(reason, 4000);
}

QString EditorWindow::scenarioName(const std::string& name) const {
    if (name == "farm")
        return "Farm";
    if (name == "town")
        return "Town";
    if (name == "community_center")
        return "Community Center";
    QString text = QString::fromStdString(name);
    if (text.startsWith("dungeon")) {
        QString level = text.mid(7);
        return "Dungeon - Level " + level;
    }
    return text;
}

void EditorWindow::populatePalettes() {
    const editor::Catalog& catalog = controller.getCatalog();
    QListWidgetItem* grass_item = nullptr;

    constexpr int IconSize = 48;
    ui->paletteList->setIconSize(QSize(IconSize, IconSize));

    for (const auto& tile_id: catalog.getTileOrder()) {
        const TileType& definition = catalog.getTile(tile_id);
        QPixmap image = SpriteCache::icon(sprites.tile(definition), IconSize);
        QString name = QString::fromStdString(definition.name);
        QString id = QString::fromStdString(definition.id);
        QListWidgetItem* item = new QListWidgetItem(QIcon(image), name);

        item->setData(Qt::UserRole, id);
        item->setToolTip(id);
        ui->paletteList->addItem(item);
        if (definition.id == "grass_1") {
            grass_item = item;
        }
    }

    struct ObjectTab {
        EditorObjectCategory category;
        const char* title;
    };
    constexpr ObjectTab tabs[] = {
            {EditorObjectCategory::BUILDINGS, "Buildings"},
            {EditorObjectCategory::TELEPORTS_AND_ENTRANCES, "Teleports"},
            {EditorObjectCategory::SPAWN_POINTS, "Spawns"},
            {EditorObjectCategory::BUNDLES, "Bundles"},
            {EditorObjectCategory::DECORATIONS, "Decorations"},
    };

    std::vector<const ObjectDefinition*> objects;
    for (const auto& object_id: catalog.getObjectOrder()) {
        const auto& definition = catalog.getObject(object_id);
        if (!fromGameOnly(definition.id)) {
            objects.push_back(&definition);
        }
    }
    std::stable_sort(objects.begin(), objects.end(),
                     [](const ObjectDefinition* left, const ObjectDefinition* right) {
                         return left->name < right->name;
                     });

    for (const auto& tab: tabs) {
        auto* list = new QListWidget(ui->paletteTabs);
        list->setIconSize(QSize(IconSize, IconSize));
        list->setAccessibleName(tab.title);
        ui->paletteTabs->addTab(list, tab.title);
        for (const auto* object: objects) {
            if (object->editor_category != tab.category) {
                continue;
            }
            const auto& definition = *object;
            QPixmap image = SpriteCache::icon(sprites.object(definition), IconSize);
            QString name = QString::fromStdString(definition.name);
            QString id = QString::fromStdString(definition.id);
            QListWidgetItem* item = new QListWidgetItem(QIcon(image), name);

            QString dimensions = QString::number(definition.width) + " x ";
            dimensions += QString::number(definition.height) + " cells";
            item->setData(Qt::UserRole, id);
            item->setToolTip(id + " | " + dimensions);
            list->addItem(item);
        }
        list->setCurrentRow(0);
        connect(list, &QListWidget::currentItemChanged, this, &EditorWindow::selectCurrentBrush);
        connect(list, &QListWidget::itemClicked, this, &EditorWindow::selectCurrentBrush);
    }

    if (grass_item != nullptr) {
        ui->paletteList->setCurrentItem(grass_item);
    } else {
        ui->paletteList->setCurrentRow(0);
    }
}

bool EditorWindow::fromGameOnly(const std::string& id) {
    return id == "fertilized_earth" || id == "watered_earth";
}

void EditorWindow::selectCurrentBrush() {
    QWidget* tab = ui->paletteTabs->currentWidget();
    const bool objects = tab != ui->terrainTab;
    auto* list = objects ? qobject_cast<QListWidget*>(tab) : ui->paletteList;
    if (list == nullptr) {
        return;
    }
    QListWidgetItem* item = list->currentItem();
    if (item == nullptr) {
        return;
    }

    // El nombre visible y el ID son distintos: el controller necesita el ID.
    const std::string id = item->data(Qt::UserRole).toString().toStdString();
    if (objects) {
        canvas->selectObject(id);
    } else {
        canvas->selectTile(id);
    }
    ui->actionEraser->setChecked(false);
    ui->statusbar->showMessage(item->text());
}

void EditorWindow::updateScenarioLabel() {
    const auto& scenario = controller.getCurrentScenario();
    QString width = QString::number(scenario.getWidth());
    QString height = QString::number(scenario.getHeight());
    ui->mapSizeLabel->setText(width + " x " + height + " cells");
    ui->widthSpinBox->setValue(scenario.getWidth());
    ui->heightSpinBox->setValue(scenario.getHeight());
}

void EditorWindow::resizeScenario() {
    try {
        if (controller.resizeCurrentScenario(ui->widthSpinBox->value(),
                                             ui->heightSpinBox->value())) {
            canvas->refreshScenario();
            updateScenarioLabel();
            markModified();
        }
    } catch (const std::exception& error) {
        updateScenarioLabel();
        QMessageBox::warning(this, "Could not resize scenario",
                             QString::fromStdString(error.what()));
    }
}

void EditorWindow::showCell(QPoint cell) {
    const auto& scenario = controller.getCurrentScenario();
    if (!scenario.is_cell_valid(cell.x(), cell.y())) {
        ui->statusbar->clearMessage();
        return;
    }
    const auto& catalog = controller.getCatalog();
    QString column = QString::number(cell.x());
    QString row = QString::number(cell.y());
    QString terrain_id = QString::fromStdString(scenario.getTerrain(cell.x(), cell.y()));
    QString text = ui->scenarioComboBox->currentText();
    text += " | Cell (" + column + ", " + row + ")";
    text += " | " + terrain_id;
    for (const auto& object: scenario.getObjects()) {
        const auto& definition = catalog.getObject(object.definition_id);
        if (cell.x() >= object.x && cell.x() < object.x + definition.width &&
            cell.y() >= object.y && cell.y() < object.y + definition.height) {
            text += " | " + QString::fromStdString(definition.name);
            break;
        }
    }
    ui->statusbar->showMessage(text);
}

void EditorWindow::importWorld() {
    QString path =
            QFileDialog::getOpenFileName(this, "Import World", QString(), "JSON Worlds (*.json)");
    if (path.isEmpty())
        return;
    if (isWindowModified()) {
        QMessageBox::StandardButton answer = QMessageBox::warning(
                this, "Unsaved changes", "There are unsaved changes. Discard them and import?",
                QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Cancel);
        if (answer != QMessageBox::Discard)
            return;
    }
    try {
        controller.importFrom(path.toStdString());
        {
            const QSignalBlocker blocker(ui->scenarioComboBox);
            ui->scenarioComboBox->clear();
            for (const auto& scenario: controller.getScenarios()) {
                ui->scenarioComboBox->addItem(scenarioName(scenario.getName()));
            }
        }
        changeScenario(0);
        setWindowModified(false);
        ui->statusbar->showMessage("World imported: " + path, 5000);
    } catch (const std::exception& error) {
        QString message = QString::fromStdString(error.what());
        QMessageBox::critical(this, "Could not import world", message);
    }
}

void EditorWindow::exportWorld() {
    QFileDialog dialog(this, "Export World");
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setNameFilter("JSON Worlds (*.json)");
    dialog.setDefaultSuffix("json");
    dialog.selectFile("world.json");
    if (dialog.exec() != QDialog::Accepted)
        return;
    QStringList files = dialog.selectedFiles();
    QString path = files.first();
    try {
        controller.exportTo(path.toStdString());
        setWindowModified(false);
        ui->statusbar->showMessage("World exported: " + path, 5000);
    } catch (const std::exception& error) {
        QString message = QString::fromStdString(error.what());
        QMessageBox::critical(this, "Could not export world", message);
    }
}

void EditorWindow::closeEvent(QCloseEvent* event) {
    if (!isWindowModified()) {
        event->accept();
        return;
    }
    QMessageBox::StandardButton answer = QMessageBox::warning(
            this, "Unsaved changes", "There are unsaved changes. Discard them and close?",
            QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Cancel);
    if (answer == QMessageBox::Discard) {
        event->accept();
    } else {
        event->ignore();
    }
}

EditorWindow::~EditorWindow() { delete ui; }
