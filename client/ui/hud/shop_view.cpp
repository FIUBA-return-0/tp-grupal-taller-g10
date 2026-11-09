#include "shop_view.h"

#include <algorithm>
#include <string>
#include <utility>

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
constexpr int MONEY_RIGHT = 636;
constexpr int MONEY_Y = 548;
constexpr int MONEY_ICON_SIZE = 32;
constexpr int CONFIRM_WIDTH = 48;
constexpr int CONFIRM_HEIGHT = 44;
constexpr int CANCEL_SIZE = 33;

constexpr const char* WELCOME_TEXT = "Welcome!\nWhat can I\nget you?";
constexpr const char* LOADING_TEXT = "Loading catalog...";

const TextStyle BODY_STYLE{FontID::BODY, {65, 35, 20, 255}};
const TextStyle SMALL_STYLE{FontID::SLOT, {65, 35, 20, 255}};
}  // namespace

ShopView::ShopView(int x, int y, TextureManager& textures, TextManager& texts,
                   const ItemMap& item_map, std::function<void(ItemType)> on_buy,
                   std::function<void()> on_close):
        UIComponent(x, y, WIDTH, HEIGHT),
        textures(textures),
        texts(texts),
        item_map(item_map),
        on_buy(std::move(on_buy)),
        on_close(std::move(on_close)),
        background(0, 0, WIDTH, HEIGHT, TextureID::SHOP_BACKGROUND, textures),
        seller_image(0, 0, PORTRAIT_SIZE, PORTRAIT_SIZE, TextureID::PICTURE_PIERRE, textures),
        money_icon(0, 0, MONEY_ICON_SIZE, MONEY_ICON_SIZE, TextureID::COIN, textures),
        welcome_label(0, 0, WELCOME_TEXT, BODY_STYLE, texts),
        message_label(0, 0, LOADING_TEXT, SMALL_STYLE, texts),
        money_label(0, 0, "--", SMALL_STYLE, texts),
        buy_label(0, 0, "Buy", SMALL_STYLE, texts),
        confirm_button(0, 0, CONFIRM_WIDTH, CONFIRM_HEIGHT, textures, TextureID::BUTTON_CONFIRM,
                       [this] { confirmPurchase(); }),
        cancel_button(0, 0, CANCEL_SIZE, CANCEL_SIZE, textures, TextureID::BUTTON_CANCEL,
                      [this] { closeShop(); }) {
    setVisible(false);
    updateLayout();
}

void ShopView::updateLayout() {
    background.setPosition(x, y);
    seller_image.setPosition(x + PORTRAIT_FRAME_X + (PORTRAIT_FRAME_SIZE - PORTRAIT_SIZE) / 2,
                             y + PORTRAIT_FRAME_Y + PORTRAIT_FRAME_SIZE - PORTRAIT_SIZE);

    welcome_label.setPosition(x + 28, y + 380);
    message_label.setPosition(x + CATALOG_X, y + 452);

    money_icon.setPosition(x + CATALOG_X, y + MONEY_Y);
    money_label.setPosition(x + MONEY_RIGHT - money_label.getWidth(),
                            y + MONEY_Y + (MONEY_ICON_SIZE - money_label.getHeight()) / 2);

    confirm_button.setPosition(x + width - 80, y + 440);
    buy_label.setPosition(confirm_button.getX() - 12 - buy_label.getWidth(),
                          confirm_button.getY() + (CONFIRM_HEIGHT - buy_label.getHeight()) / 2);
    cancel_button.setPosition(x + width - 44, y + 8);

    for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
        rows[i]->setPosition(x + CATALOG_X, y + CATALOG_Y + i * (ROW_HEIGHT + ROW_GAP));
    }
}

void ShopView::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void ShopView::setNPC(NPCType npc) {
    seller_image.setTextureID(NPCsMap().getPortrait(npc));

    rows.clear();
    selected_item.reset();
    message_label.setText(LOADING_TEXT);
    updateLayout();
}

void ShopView::setCatalog(const std::unordered_map<ItemType, item_t>& catalog) {
    rows.clear();
    selected_item.reset();

    std::vector<ItemType> items;
    for (const auto& [type, product]: catalog) {
        if (type != ItemType::NONE && product.sell_price && item_map.getTexture(type))
            items.push_back(type);
    }
    std::sort(items.begin(), items.end());

    for (const auto type: items) {
        if (rows.size() >= MAX_ROWS)
            break;

        rows.push_back(std::make_unique<ShopItemRow>(
                0, 0, width - CATALOG_X - CATALOG_RIGHT_MARGIN, ROW_HEIGHT, catalog.at(type),
                textures, texts, item_map, [this](ItemType item) { selectItem(item); }));
    }

    message_label.setText(rows.empty() ? "No products available" : "Select an item");
    updateLayout();
}

void ShopView::setMoney(std::uint32_t money) {
    money_label.setText(std::to_string(money));
    updateLayout();
}

void ShopView::selectItem(ItemType item) {
    selected_item = item;
    for (auto& row: rows) row->setSelected(row->getItem() == item);
    message_label.setText("Quantity: 1");
}

void ShopView::confirmPurchase() {
    if (!selected_item)
        return;

    on_buy(*selected_item);
}

void ShopView::closeShop() { on_close(); }

void ShopView::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    background.draw(renderer);
    seller_image.draw(renderer);
    welcome_label.draw(renderer);

    for (auto& row: rows) row->draw(renderer);

    message_label.draw(renderer);

    money_icon.draw(renderer);
    money_label.draw(renderer);

    auto& confirm_buy_texture = textures.get(TextureID::BUTTON_CONFIRM).getTexture();
    confirm_buy_texture.SetAlphaMod(selected_item ? 255 : 96);
    confirm_button.draw(renderer);
    confirm_buy_texture.SetAlphaMod(255);
    buy_label.draw(renderer);
    cancel_button.draw(renderer);
}

bool ShopView::handleEvent(const SDL_Event& event) {
    if (!isVisible())
        return false;

    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
        closeShop();
        return true;
    }

    if (cancel_button.handleEvent(event) || confirm_button.handleEvent(event))
        return true;

    for (auto& row: rows) {
        if (row->handleEvent(event))
            return true;
    }

    return true;
}

void ShopView::getFocus() {}

void ShopView::looseFocus() {}
