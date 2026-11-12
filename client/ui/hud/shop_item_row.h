#ifndef SHOP_ITEM_ROW_H
#define SHOP_ITEM_ROW_H

#include <functional>

#include "../components/image.h"
#include "../components/label.h"
#include "../components/ui_component.h"

#include "shop_item_data.h"

class ShopItemRow: public UIComponent {
private:
    ItemType item;
    Label name_label;
    Label price_label;
    Image icon;
    Image coin;

    bool hovered = false;
    std::function<void(ItemType)> on_buy;

    void updateLayout();

    void drawFrame(SDL2pp::Renderer& renderer);

public:
    ShopItemRow(int x, int y, int width, int height, const ShopItemData& product,
                TextureManager& textures, TextManager& texts, std::function<void(ItemType)> on_buy);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
