#ifndef SHOP_ITEM_ROW_H
#define SHOP_ITEM_ROW_H

#include <functional>

#include "../../../common/types_temp.h"
#include "../../render/item_map.h"
#include "../components/image.h"
#include "../components/label.h"

class ShopItemRow: public UIComponent {
private:
    ItemType item;
    Label name_label;
    Label price_label;
    Image icon;
    Image coin;

    bool selected = false;
    std::function<void(ItemType)> on_select;

    void updateLayout();

public:
    ShopItemRow(int x, int y, int width, int height, const item_t& product,
                TextureManager& textures, TextManager& texts, const ItemMap& item_map,
                std::function<void(ItemType)> on_select);

    ItemType getItem() const;

    void setSelected(bool selected);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
