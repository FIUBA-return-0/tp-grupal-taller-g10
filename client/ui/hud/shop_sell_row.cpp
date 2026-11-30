#include "shop_sell_row.h"

#include <utility>

#include "shop_item_row.h"

namespace ShopSellRowLayout {
constexpr int PADDING = 7;
constexpr int ICON_SIZE = 40;
constexpr int COIN_SIZE = 20;
constexpr int GAP = 6;
constexpr int COIN_GAP = 4;  // entre el precio y la moneda
}  // namespace ShopSellRowLayout

namespace DisabledRowStyle {
// fila gris: el jugador no tiene ese item para vender
const SDL2pp::Color OUTER(110, 100, 92, 255);
const SDL2pp::Color MIDDLE(175, 168, 160, 255);
const SDL2pp::Color FILL(200, 195, 188, 255);
const SDL2pp::Color OVERLAY(200, 195, 188, 150);  // semitransparente, tapa icono y precio

constexpr int MIDDLE_INSET = ShopItemRow::FRAME_BORDER;
constexpr int FILL_INSET = 3 * ShopItemRow::FRAME_BORDER;
}  // namespace DisabledRowStyle

ShopSellRow::ShopSellRow(int x, int y, int width, int height, const ShopItemData& product,
                         TextureManager& textures, TextManager& texts,
                         std::function<void(ItemType)> on_sell):
        UIComponent(x, y, width, height),
        item(product.type),
        price_label(0, 0, product.price, TextStyle{FontID::SLOT, ShopItemRow::TEXT_COLOR}, texts),
        icon(0, 0, ShopSellRowLayout::ICON_SIZE, ShopSellRowLayout::ICON_SIZE, product.sprite,
             textures),
        coin(0, 0, ShopSellRowLayout::COIN_SIZE, ShopSellRowLayout::COIN_SIZE, TextureID::COIN,
             textures),
        on_sell(std::move(on_sell)) {
    updateLayout();
}

ItemType ShopSellRow::getItem() const { return item; }

void ShopSellRow::setAvailable(bool has_item) { available = has_item; }

void ShopSellRow::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void ShopSellRow::updateLayout() {
    icon.setPosition(x + ShopSellRowLayout::PADDING,
                     y + (height - ShopSellRowLayout::ICON_SIZE) / 2);

    price_label.setPosition(
            x + ShopSellRowLayout::PADDING + ShopSellRowLayout::ICON_SIZE + ShopSellRowLayout::GAP,
            y + (height - price_label.getHeight()) / 2);

    coin.setPosition(price_label.getX() + price_label.getWidth() + ShopSellRowLayout::COIN_GAP,
                     y + (height - ShopSellRowLayout::COIN_SIZE) / 2);
}

void ShopSellRow::drawFrame(SDL2pp::Renderer& renderer) {
    const SDL2pp::Rect area(x, y, width, height);

    if (available) {
        ShopItemRow::drawFrame(renderer, area, hovered);
        return;
    }

    ShopItemRow::fillInset(renderer, area, 0, DisabledRowStyle::OUTER);
    ShopItemRow::fillInset(renderer, area, DisabledRowStyle::MIDDLE_INSET,
                           DisabledRowStyle::MIDDLE);
    ShopItemRow::fillInset(renderer, area, DisabledRowStyle::FILL_INSET, DisabledRowStyle::FILL);
}

void ShopSellRow::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    drawFrame(renderer);
    icon.draw(renderer);
    price_label.draw(renderer);
    coin.draw(renderer);

    if (!available) {
        const SDL_BlendMode previous_blend_mode = renderer.GetDrawBlendMode();
        renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
        ShopItemRow::fillInset(renderer, SDL2pp::Rect(x, y, width, height),
                               DisabledRowStyle::FILL_INSET, DisabledRowStyle::OVERLAY);
        renderer.SetDrawBlendMode(previous_blend_mode);
    }
}

bool ShopSellRow::handleEvent(const SDL_Event& event) {
    if (!isVisible())
        return false;

    if (event.type == SDL_MOUSEMOTION)
        hovered = isMouseOver(event.motion.x, event.motion.y);

    if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_LEAVE)
        hovered = false;

    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT &&
        isMouseOver(event.button.x, event.button.y)) {
        if (available)
            on_sell(item);
        return true;
    }
    return false;
}
