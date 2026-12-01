#include "shop_item_row.h"

#include <array>
#include <utility>

namespace ShopItemRowLayout {
constexpr int PADDING = 16;
constexpr int ICON_SIZE = 52;
constexpr int COIN_SIZE = 48;
constexpr int PRICE_GAP = 8;
}  // namespace ShopItemRowLayout

namespace ShopRowColors {
// el marco tiene 4 capas, de afuera hacia adentro
const SDL2pp::Color OUTER(103, 53, 23, 255);
const SDL2pp::Color OUTER_HOVER(165, 65, 20, 255);
const SDL2pp::Color MIDDLE(203, 137, 54, 255);
const SDL2pp::Color INNER(255, 239, 181, 255);
const SDL2pp::Color FILL(255, 213, 144, 255);
const SDL2pp::Color FILL_HOVER(255, 183, 88, 255);
}  // namespace ShopRowColors

const SDL2pp::Color ShopItemRow::TEXT_COLOR(65, 35, 20, 255);

ShopItemRow::ShopItemRow(int x, int y, int width, int height, const ShopItemData& product,
                         TextureManager& textures, TextManager& texts,
                         std::function<void(ItemType)> on_buy):
        UIComponent(x, y, width, height),
        item(product.type),
        name_label(0, 0, product.name, TextStyle{FontID::BODY, TEXT_COLOR}, texts),
        price_label(0, 0, product.price, TextStyle{FontID::BODY, TEXT_COLOR}, texts),
        icon(0, 0, ShopItemRowLayout::ICON_SIZE, ShopItemRowLayout::ICON_SIZE, product.sprite,
             textures),
        coin(0, 0, ShopItemRowLayout::COIN_SIZE, ShopItemRowLayout::COIN_SIZE, TextureID::COIN,
             textures),
        on_buy(std::move(on_buy)) {
    updateLayout();
}

void ShopItemRow::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    updateLayout();
}

void ShopItemRow::updateLayout() {
    icon.setPosition(x + ShopItemRowLayout::PADDING,
                     y + (height - ShopItemRowLayout::ICON_SIZE) / 2);

    name_label.setPosition(x + ShopItemRowLayout::PADDING * 2 + ShopItemRowLayout::ICON_SIZE,
                           y + (height - name_label.getHeight()) / 2);

    coin.setPosition(x + width - ShopItemRowLayout::PADDING - ShopItemRowLayout::COIN_SIZE,
                     y + (height - ShopItemRowLayout::COIN_SIZE) / 2);

    price_label.setPosition(coin.getX() - ShopItemRowLayout::PRICE_GAP - price_label.getWidth(),
                            y + (height - price_label.getHeight()) / 2);
}

void ShopItemRow::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    drawFrame(renderer, SDL2pp::Rect(x, y, width, height), hovered);
    icon.draw(renderer);
    name_label.draw(renderer);
    price_label.draw(renderer);
    coin.draw(renderer);
}

void ShopItemRow::drawFrame(SDL2pp::Renderer& renderer, const SDL2pp::Rect& area, bool hovered) {
    // de afuera hacia adentro: cada capa entra FRAME_BORDER pixeles mas que la anterior
    const std::array<SDL2pp::Color, 4> layers = {
            hovered ? ShopRowColors::OUTER_HOVER : ShopRowColors::OUTER, ShopRowColors::MIDDLE,
            ShopRowColors::INNER, hovered ? ShopRowColors::FILL_HOVER : ShopRowColors::FILL};
    for (std::size_t i = 0; i < layers.size(); ++i) {
        fillInset(renderer, area, static_cast<int>(i) * FRAME_BORDER, layers[i]);
    }
}

void ShopItemRow::fillInset(SDL2pp::Renderer& renderer, const SDL2pp::Rect& area, int inset,
                            const SDL2pp::Color& color) {
    renderer.SetDrawColor(color);
    renderer.FillRect(
            SDL2pp::Rect(area.x + inset, area.y + inset, area.w - 2 * inset, area.h - 2 * inset));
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
