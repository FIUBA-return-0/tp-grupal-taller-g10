#ifndef SHOP_SELL_ROW_H
#define SHOP_SELL_ROW_H

#include <functional>

#include "../components/image.h"
#include "../components/label.h"
#include "../components/ui_component.h"

#include "shop_item_data.h"

class ShopSellRow: public UIComponent {
private:
    ItemType item;
    Label price_label;
    Image icon;
    Image coin;

    bool available = false;
    bool hovered = false;
    std::function<void(ItemType)> on_sell;

    void updateLayout();

    void drawFrame(SDL2pp::Renderer& renderer);

public:
    ShopSellRow(int x, int y, int width, int height, const ShopItemData& product,
                TextureManager& textures, TextManager& texts,
                std::function<void(ItemType)> on_sell);

    ItemType getItem() const;

    void setAvailable(bool has_item);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
