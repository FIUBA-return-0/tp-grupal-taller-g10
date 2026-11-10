#include "shop_item_row.h"

#include <string>
#include <utility>

namespace {
constexpr int PADDING = 16;
constexpr int ICON_SIZE = 52;
constexpr int COIN_SIZE = 48;
constexpr int PRICE_GAP = 8;
}  // namespace

ShopItemRow::ShopItemRow(int x, int y, int width, int height, const item_t& product,
                         TextureManager& textures, TextManager& texts, const ItemMap& item_map,
                         std::function<void(ItemType)> on_buy):
        UIComponent(x, y, width, height),
        item(product.type),
        name_label(0, 0, item_map.getName(product.type), TextStyle{FontID::BODY, {65, 35, 20, 255}},
                   texts),
        price_label(0, 0, product.sell_price ? std::to_string(*product.sell_price) : "--",
                    TextStyle{FontID::BODY, {65, 35, 20, 255}}, texts),
        icon(0, 0, ICON_SIZE, ICON_SIZE, item_map.getTexture(product.type).value(), textures),
        coin(0, 0, COIN_SIZE, COIN_SIZE, TextureID::COIN, textures),
        on_buy(std::move(on_buy)) {
    updateLayout();
}

void ShopItemRow::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void ShopItemRow::updateLayout() {
    icon.setPosition(x + PADDING, y + (height - ICON_SIZE) / 2);

    name_label.setPosition(x + PADDING * 2 + ICON_SIZE, y + (height - name_label.getHeight()) / 2);

    coin.setPosition(x + width - PADDING - COIN_SIZE, y + (height - COIN_SIZE) / 2);

    price_label.setPosition(coin.getX() - PRICE_GAP - price_label.getWidth(),
                            y + (height - price_label.getHeight()) / 2);
}

void ShopItemRow::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    renderer.SetDrawColor(hovered ? SDL2pp::Color(165, 65, 20, 255) :
                                    SDL2pp::Color(103, 53, 23, 255));
    renderer.FillRect(SDL2pp::Rect(x, y, width, height));

    renderer.SetDrawColor(203, 137, 54, 255);
    renderer.FillRect(SDL2pp::Rect(x + 2, y + 2, width - 4, height - 4));

    renderer.SetDrawColor(255, 239, 181, 255);
    renderer.FillRect(SDL2pp::Rect(x + 4, y + 4, width - 8, height - 8));

    renderer.SetDrawColor(hovered ? SDL2pp::Color(255, 183, 88, 255) :
                                    SDL2pp::Color(255, 213, 144, 255));
    renderer.FillRect(SDL2pp::Rect(x + 6, y + 6, width - 12, height - 12));

    icon.draw(renderer);
    name_label.draw(renderer);
    price_label.draw(renderer);
    coin.draw(renderer);
}

bool ShopItemRow::handleEvent(const SDL_Event& event) {
    if (!isVisible())
        return false;

    if (event.type == SDL_MOUSEMOTION)
        hovered = isMouseOver(event.motion.x, event.motion.y);

    if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_LEAVE)
        hovered = false;

    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT &&
        isMouseOver(event.button.x, event.button.y)) {

        on_buy(item);
        return true;
    }
    return false;
}
