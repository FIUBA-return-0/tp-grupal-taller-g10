#include "shop_sell_row.h"

#include <utility>

namespace {
constexpr int PADDING = 7;
constexpr int ICON_SIZE = 40;
constexpr int COIN_SIZE = 20;
constexpr int GAP = 6;

const SDL2pp::Color TEXT_COLOR(65, 35, 20, 255);
}  // namespace

ShopSellRow::ShopSellRow(int x, int y, int width, int height, const ShopItemData& product,
                         TextureManager& textures, TextManager& texts,
                         std::function<void(ItemType)> on_sell):
        UIComponent(x, y, width, height),
        item(product.type),
        price_label(0, 0, product.price, TextStyle{FontID::SLOT, TEXT_COLOR}, texts),
        icon(0, 0, ICON_SIZE, ICON_SIZE, product.sprite, textures),
        coin(0, 0, COIN_SIZE, COIN_SIZE, TextureID::COIN, textures),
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
    icon.setPosition(x + PADDING, y + (height - ICON_SIZE) / 2);

    price_label.setPosition(x + PADDING + ICON_SIZE + GAP,
                            y + (height - price_label.getHeight()) / 2);

    coin.setPosition(price_label.getX() + price_label.getWidth() + 4, y + (height - COIN_SIZE) / 2);
}

void ShopSellRow::drawFrame(SDL2pp::Renderer& renderer) {
    if (!available) {
        renderer.SetDrawColor(110, 100, 92, 255);
        renderer.FillRect(SDL2pp::Rect(x, y, width, height));
        renderer.SetDrawColor(175, 168, 160, 255);
        renderer.FillRect(SDL2pp::Rect(x + 2, y + 2, width - 4, height - 4));
        renderer.SetDrawColor(200, 195, 188, 255);
        renderer.FillRect(SDL2pp::Rect(x + 6, y + 6, width - 12, height - 12));
        return;
    }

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
        renderer.SetDrawColor(200, 195, 188, 150);
        renderer.FillRect(SDL2pp::Rect(x + 6, y + 6, width - 12, height - 12));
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
