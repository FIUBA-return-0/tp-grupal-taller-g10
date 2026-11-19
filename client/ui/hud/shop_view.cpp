#include "shop_view.h"

#include <string>
#include <utility>

#include "../../render/npcs_map.h"

namespace {
constexpr int WIDTH = 1616;
constexpr int HEIGHT = 596;
constexpr int PORTRAIT_FRAME_X = 56;
constexpr int PORTRAIT_FRAME_Y = 20;
constexpr int PORTRAIT_FRAME_SIZE = 288;
constexpr int PORTRAIT_SIZE = 256;
constexpr int CATALOG_X = 432;
constexpr int CATALOG_Y = 32;
constexpr int CATALOG_RIGHT_MARGIN = 32;
constexpr int ROW_HEIGHT = 94;
constexpr int ROW_GAP = 8;
constexpr int MAX_ROWS = 4;
constexpr int CANCEL_SIZE = 33;

constexpr const char* WELCOME_TEXT = "Welcome!\nWhat can I\nget you?";
constexpr const char* LOADING_TEXT = "Loading catalog...";

const TextStyle BODY_STYLE{FontID::BODY, {65, 35, 20, 255}};
const TextStyle SMALL_STYLE{FontID::SLOT, {65, 35, 20, 255}};
}  // namespace

ShopView::ShopView(int x, int y, TextureManager& textures, TextManager& texts, SoundManager& sounds,
                   std::function<void(ItemType)> on_buy, std::function<void()> on_close):
        UIComponent(x, y, WIDTH, HEIGHT),
        textures(textures),
        texts(texts),
        sounds(sounds),
        on_buy(std::move(on_buy)),
        on_close(std::move(on_close)),
        background(0, 0, WIDTH, HEIGHT, TextureID::SHOP_BACKGROUND, textures),
        seller_image(0, 0, PORTRAIT_SIZE, PORTRAIT_SIZE, NPCsMap().getPortrait(NPCType::Pierre),
                     textures),
        welcome_label(0, 0, WELCOME_TEXT, BODY_STYLE, texts),
        message_label(0, 0, LOADING_TEXT, SMALL_STYLE, texts),
        cancel_button(
                0, 0, CANCEL_SIZE, CANCEL_SIZE, textures, TextureID::BUTTON_CANCEL,
                [this] { this->on_close(); }, sounds) {
    setVisible(false);
    updateLayout();
}

void ShopView::updateLayout() {
    background.setPosition(x, y);
    seller_image.setPosition(x + PORTRAIT_FRAME_X + (PORTRAIT_FRAME_SIZE - PORTRAIT_SIZE) / 2,
                             y + PORTRAIT_FRAME_Y + PORTRAIT_FRAME_SIZE - PORTRAIT_SIZE);

    welcome_label.setPosition(x + 28, y + 380);
    message_label.setPosition(x + CATALOG_X, y + 452);

    cancel_button.setPosition(x + width + 8, y - 16);

    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        rows[i]->setPosition(x + CATALOG_X, y + CATALOG_Y + i * (ROW_HEIGHT + ROW_GAP));
    }
}

void ShopView::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void ShopView::showLoading(SpriteRef portrait) {
    seller_image.setSprite(portrait);

    rows.clear();
    message_label.setText(LOADING_TEXT);
}

void ShopView::setCatalog(const std::vector<ShopItemData>& items) {
    rows.clear();

    for (const auto& product: items) {
        if (rows.size() >= MAX_ROWS)
            break;

        rows.push_back(std::make_unique<ShopItemRow>(0, 0, width - CATALOG_X - CATALOG_RIGHT_MARGIN,
                                                     ROW_HEIGHT, product, textures, texts, on_buy));
    }

    updateLayout();
}

void ShopView::showMessage(std::string message) { message_label.setText(std::move(message)); }

void ShopView::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    background.draw(renderer);
    seller_image.draw(renderer);
    welcome_label.draw(renderer);

    for (auto& row: rows) row->draw(renderer);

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

    if (cancel_button.handleEvent(event))
        return true;

    for (auto& row: rows) {
        if (row->handleEvent(event))
            return true;
    }

    return true;
}

void ShopView::getFocus() {}

void ShopView::looseFocus() {}
