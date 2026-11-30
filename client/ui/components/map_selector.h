#ifndef MAP_SELECTOR_H
#define MAP_SELECTOR_H

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "button.h"
#include "image.h"
#include "label.h"
#include "ui_component.h"

struct MapOption {
    std::string id;
    std::string name;
};

class MapSelector: public UIComponent {
private:
    static constexpr int PADDING = 20;
    static constexpr int ROW_WIDTH = 500;
    static constexpr int ROW_HEIGHT = 64;
    static constexpr int ROW_GAP = 12;
    static constexpr int LABEL_LEFT_PADDING = 92;

    static constexpr int SCROLLBAR_WIDTH = 8;
    static constexpr int SCROLLBAR_MIN_THUMB = 20;
    static constexpr int SELECTED_BORDER = 5;  // grosor del borde verde del mapa elegido

    TextureManager& textures;
    TextManager& texts;
    SoundManager& sounds;

    Image background;

    std::vector<MapOption> maps;
    std::optional<std::size_t> selected_index;
    int scroll_offset = 0;

    std::vector<std::unique_ptr<Button>> map_buttons;
    std::vector<std::unique_ptr<Label>> map_labels;

    void updateLayout();
    void scroll(int delta);
    void drawScrollbar(SDL2pp::Renderer& renderer) const;

public:
    MapSelector(int x, int y, int width, int height, std::vector<MapOption> options,
                TextureManager& textures, TextManager& texts, SoundManager& sounds);

    MapSelector(const MapSelector&) = delete;
    MapSelector& operator=(const MapSelector&) = delete;

    void setMaps(std::vector<MapOption> options);

    void setPosition(int x, int y) override;
    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;

    const MapOption* getSelectedMap() const;
};

#endif
