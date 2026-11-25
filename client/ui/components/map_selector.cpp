#include "map_selector.h"

#include <algorithm>
#include <utility>

MapSelector::MapSelector(int x, int y, int width, int height, std::vector<MapOption> options,
                         TextureManager& textures, TextManager& texts, SoundManager& sounds):
        UIComponent(x, y, width, height),
        textures(textures),
        texts(texts),
        sounds(sounds),
        background(x, y, width, height, TextureID::MAP_SELECTOR_BACKGROUND, textures) {
    setMaps(std::move(options));
}

void MapSelector::setMaps(std::vector<MapOption> options) {
    selected_index.reset();
    scroll_offset = 0;

    map_buttons.clear();
    map_labels.clear();

    maps = std::move(options);

    const TextStyle style{FontID::BODY, SDL2pp::Color(80, 40, 10, 255)};

    const int inner_height = height - 2 * PADDING;
    const int button_width = std::min(ROW_WIDTH, width - 2 * PADDING);

    const int visible_rows = (inner_height + ROW_GAP) / (ROW_HEIGHT + ROW_GAP);

    const int button_count = std::min(static_cast<int>(maps.size()), visible_rows);

    for (int row = 0; row < button_count; ++row) {
        map_buttons.push_back(std::make_unique<Button>(
                0, 0, button_width, ROW_HEIGHT, textures, TextureID::BUTTON_SELECT_MAP,
                [this, row]() { selected_index = scroll_offset + row; }, sounds));

        map_labels.push_back(std::make_unique<Label>(0, 0, maps[row].name, style, texts));
    }

    updateLayout();
}

void MapSelector::updateLayout() {
    background.setPosition(x, y);

    const int row_count = static_cast<int>(map_buttons.size());
    const int content_height = row_count * ROW_HEIGHT + std::max(0, row_count - 1) * ROW_GAP;
    const int first_row_y = y + (height - content_height) / 2;

    for (std::size_t i = 0; i < map_buttons.size(); ++i) {
        const int row_x = x + (width - map_buttons[i]->getWidth()) / 2;
        const int row_y = first_row_y + static_cast<int>(i) * (ROW_HEIGHT + ROW_GAP);

        map_buttons[i]->setPosition(row_x, row_y);

        map_labels[i]->setText(maps[scroll_offset + i].name);

        map_labels[i]->setPosition(row_x + LABEL_LEFT_PADDING,
                                   row_y + (ROW_HEIGHT - map_labels[i]->getHeight()) / 2);
    }
}

void MapSelector::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void MapSelector::scroll(int delta) {
    if (map_buttons.empty())
        return;

    const int max_offset = static_cast<int>(maps.size()) - static_cast<int>(map_buttons.size());

    scroll_offset = std::clamp(scroll_offset + delta, 0, max_offset);

    updateLayout();
}

void MapSelector::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    background.draw(renderer);

    for (std::size_t i = 0; i < map_buttons.size(); ++i) {
        const auto& button = map_buttons[i];

        button->draw(renderer);

        if (selected_index && *selected_index == scroll_offset + i) {
            renderer.SetDrawColor(55, 140, 45, 255);

            for (int inset = 0; inset < 3; ++inset) {
                renderer.DrawRect(SDL2pp::Rect(button->getX() + inset, button->getY() + inset,
                                               button->getWidth() - 2 * inset,
                                               button->getHeight() - 2 * inset));
            }
        }

        map_labels[i]->draw(renderer);
    }
}

bool MapSelector::handleEvent(const SDL_Event& event) {
    if (!isVisible() || map_buttons.empty())
        return false;

    if (event.type == SDL_MOUSEWHEEL) {
        if (!isMouseOver(event.wheel.mouseX, event.wheel.mouseY) || event.wheel.y == 0) {
            return false;
        }

        int delta = event.wheel.y > 0 ? -1 : 1;

        if (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) {
            delta = -delta;
        }

        scroll(delta);
        return true;
    }

    for (const auto& button: map_buttons) {
        if (button->handleEvent(event))
            return true;
    }

    return false;
}

const MapOption* MapSelector::getSelectedMap() const {
    if (!selected_index.has_value()) {
        return nullptr;
    }

    const std::size_t index = selected_index.value();
    return &maps[index];
}
