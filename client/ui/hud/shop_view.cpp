#include "shop_view.h"

#include <algorithm>
#include <string>
#include <utility>

#include "../../render/sprite_maps/npcs_map.h"

namespace ShopLayout {
constexpr int WIDTH = 1616;
constexpr int HEIGHT = 596;
constexpr int PORTRAIT_FRAME_X = 56;
constexpr int PORTRAIT_FRAME_Y = 20;
constexpr int PORTRAIT_FRAME_SIZE = 288;
constexpr int PORTRAIT_SIZE = 256;
constexpr int CATALOG_X = 432;
constexpr int CATALOG_Y = 32;
constexpr int CATALOG_RIGHT_MARGIN = 32;
constexpr int CATALOG_WIDTH = WIDTH - CATALOG_X - CATALOG_RIGHT_MARGIN;
constexpr int ROW_HEIGHT = 94;
constexpr int ROW_GAP = 8;
constexpr int MAX_ROWS = 4;
constexpr int CANCEL_SIZE = 33;

constexpr int SELL_BOX_X = 20;
constexpr int SELL_BOX_Y = 374;
constexpr int SELL_BOX_W = 316;
constexpr int SELL_BOX_H = 182;

constexpr int SELL_COLS = 2;
constexpr int SELL_MAX_ITEMS = 6;
constexpr int SELL_CELL_W = 150;
constexpr int SELL_CELL_H = 54;
constexpr int SELL_GAP_X = 8;
constexpr int SELL_GAP_Y = 6;
constexpr int SELL_ROW_W = SELL_COLS * SELL_CELL_W + (SELL_COLS - 1) * SELL_GAP_X;

constexpr const char* LOADING_TEXT = "Loading catalog...";
constexpr const char* EMPTY_CATALOG_TEXT = "I don't sell anything, but I buy!";

const TextStyle BODY_STYLE{FontID::BODY, {65, 35, 20, 255}};
const TextStyle SMALL_STYLE{FontID::SLOT, {65, 35, 20, 255}};

// posiciones relativas a la esquina de la tienda
constexpr int MESSAGE_Y = 452;
constexpr int EMPTY_CATALOG_Y = 200;
constexpr int CANCEL_OFFSET_X = 8;
constexpr int CANCEL_OFFSET_Y = -16;
}  // namespace ShopLayout

ShopView::ShopView(int x, int y, TextureManager& textures, TextManager& texts, SoundManager& sounds,
                   std::function<void(ItemType)> on_buy, std::function<void(ItemType)> on_sell,
                   std::function<void()> on_close):
        UIComponent(x, y, ShopLayout::WIDTH, ShopLayout::HEIGHT),
        textures(textures),
        texts(texts),
        on_buy(std::move(on_buy)),
        on_sell(std::move(on_sell)),
        on_close(std::move(on_close)),
        background(0, 0, ShopLayout::WIDTH, ShopLayout::HEIGHT, TextureID::SHOP_BACKGROUND,
                   textures),
        seller_image(0, 0, ShopLayout::PORTRAIT_SIZE, ShopLayout::PORTRAIT_SIZE,
                     NPCsMap().getPortrait(NPCType::Pierre), textures),
        message_label(0, 0, ShopLayout::LOADING_TEXT, ShopLayout::SMALL_STYLE, texts),
        empty_catalog_label(0, 0, ShopLayout::EMPTY_CATALOG_TEXT, ShopLayout::BODY_STYLE, texts),
        cancel_button(
                0, 0, ShopLayout::CANCEL_SIZE, ShopLayout::CANCEL_SIZE, textures,
                TextureID::BUTTON_CANCEL, [this] { this->on_close(); }, sounds) {
    setVisible(false);
    empty_catalog_label.setVisible(false);
    updateLayout();
}

void ShopView::updateLayout() {
    background.setPosition(x, y);
    seller_image.setPosition(
            x + ShopLayout::PORTRAIT_FRAME_X +
                    (ShopLayout::PORTRAIT_FRAME_SIZE - ShopLayout::PORTRAIT_SIZE) / 2,
            y + ShopLayout::PORTRAIT_FRAME_Y + ShopLayout::PORTRAIT_FRAME_SIZE -
                    ShopLayout::PORTRAIT_SIZE);

    message_label.setPosition(x + ShopLayout::CATALOG_X, y + ShopLayout::MESSAGE_Y);
    empty_catalog_label.setPosition(
            x + ShopLayout::CATALOG_X +
                    (ShopLayout::CATALOG_WIDTH - empty_catalog_label.getWidth()) / 2,
            y + ShopLayout::EMPTY_CATALOG_Y);

    cancel_button.setPosition(x + width + ShopLayout::CANCEL_OFFSET_X,
                              y + ShopLayout::CANCEL_OFFSET_Y);

    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        const int visible_index = i - scroll_offset;
        const bool visible = visible_index >= 0 && visible_index < ShopLayout::MAX_ROWS;

        rows[i]->setVisible(visible);
        if (visible)
            rows[i]->setPosition(
                    x + ShopLayout::CATALOG_X,
                    y + ShopLayout::CATALOG_Y +
                            visible_index * (ShopLayout::ROW_HEIGHT + ShopLayout::ROW_GAP));
    }

    if (sell_grid)
        sell_grid->setPosition(x + ShopLayout::SELL_BOX_X, y + ShopLayout::SELL_BOX_Y);
}

void ShopView::scroll(int delta) {
    const int max_offset = std::max(0, static_cast<int>(rows.size()) - ShopLayout::MAX_ROWS);
    scroll_offset = std::clamp(scroll_offset + delta, 0, max_offset);
    updateLayout();
}

void ShopView::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void ShopView::showLoading(SpriteRef portrait) {
    seller_image.setSprite(portrait);

    rows.clear();
    sell_rows.clear();
    sell_grid.reset();
    scroll_offset = 0;
    empty_catalog_label.setVisible(false);
    message_label.setText(ShopLayout::LOADING_TEXT);
}

void ShopView::setCatalog(const std::vector<ShopItemData>& items) {
    rows.clear();
    scroll_offset = 0;

    for (const auto& product: items) {
        // cppcheck-suppress useStlAlgorithm
        rows.push_back(std::make_unique<ShopItemRow>(0, 0, ShopLayout::CATALOG_WIDTH,
                                                     ShopLayout::ROW_HEIGHT, product, textures,
                                                     texts, on_buy));
    }

    empty_catalog_label.setVisible(rows.empty());

    updateLayout();
}

void ShopView::setSellCatalog(const std::vector<ShopItemData>& items) {
    sell_rows.clear();

    sell_grid = std::make_unique<LinearLayout>(
            x + ShopLayout::SELL_BOX_X, y + ShopLayout::SELL_BOX_Y, ShopLayout::SELL_BOX_W,
            ShopLayout::SELL_BOX_H, Axis::COLUMN, GapMode::FIXED, ShopLayout::SELL_GAP_Y,
            Alignment::START, Alignment::CENTER);

    std::unique_ptr<LinearLayout> row;
    for (const auto& product: items) {
        if (static_cast<int>(sell_rows.size()) == ShopLayout::SELL_MAX_ITEMS)
            break;

        if (!row)
            row = std::make_unique<LinearLayout>(0, 0, ShopLayout::SELL_ROW_W,
                                                 ShopLayout::SELL_CELL_H, Axis::ROW, GapMode::FIXED,
                                                 ShopLayout::SELL_GAP_X, Alignment::CENTER);

        auto button = std::make_unique<ShopSellRow>(0, 0, ShopLayout::SELL_CELL_W,
                                                    ShopLayout::SELL_CELL_H, product, textures,
                                                    texts, on_sell);
        sell_rows.push_back(button.get());
        row->addComponent(std::move(button));

        if (sell_rows.size() % ShopLayout::SELL_COLS == 0)
            sell_grid->addComponent(std::move(row));
    }

    if (row)
        sell_grid->addComponent(std::move(row));
}

void ShopView::updateAvailable(const std::unordered_set<ItemType>& available_items) {
    for (ShopSellRow* row: sell_rows) row->setAvailable(available_items.contains(row->getItem()));
}

void ShopView::showMessage(std::string message) { message_label.setText(std::move(message)); }

void ShopView::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    background.draw(renderer);
    seller_image.draw(renderer);

    if (sell_grid)
        sell_grid->draw(renderer);

    for (auto& row: rows) row->draw(renderer);

    if (empty_catalog_label.isVisible())
        empty_catalog_label.draw(renderer);

    message_label.draw(renderer);

    cancel_button.draw(renderer);
}

bool ShopView::handleEvent(const SDL_Event& event) {
    if (!isVisible())
        return false;

    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
        on_close();
        return true;
    }

    if (event.type == SDL_MOUSEWHEEL) {
        if (event.wheel.y != 0)
            scroll(event.wheel.y > 0 ? -1 : 1);
        return true;
    }

    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_UP) {
        scroll(-1);
        return true;
    }

    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_DOWN) {
        scroll(1);
        return true;
    }

    if (cancel_button.handleEvent(event))
        return true;

    for (auto& row: rows) {
        if (row->handleEvent(event))
            return true;
    }

    if (sell_grid)
        sell_grid->handleEvent(event);

    return true;
}

void ShopView::getFocus() {}

void ShopView::looseFocus() {}
