#ifndef SHOP_VIEW_H
#define SHOP_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

#include "../../resources/audio/sound_manager.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../interfaces/i_focusable.h"

#include "shop_item_data.h"
#include "shop_item_row.h"
#include "shop_sell_row.h"

class ShopView: public UIComponent, public IFocusable {
private:
    TextureManager& textures;
    TextManager& texts;

    std::function<void(ItemType)> on_buy;
    std::function<void(ItemType)> on_sell;
    std::function<void()> on_close;

    Image background;
    Image seller_image;

    Label message_label;
    Label empty_catalog_label;
    Button cancel_button;

    std::vector<std::unique_ptr<ShopItemRow>> rows;
    int scroll_offset = 0;

    std::unique_ptr<LinearLayout> sell_grid;
    std::vector<ShopSellRow*> sell_rows;

    void updateLayout();

    void scroll(int delta);

public:
    ShopView(int x, int y, TextureManager& textures, TextManager& texts, SoundManager& sounds,
             std::function<void(ItemType)> on_buy, std::function<void(ItemType)> on_sell,
             std::function<void()> on_close);

    void showLoading(SpriteRef portrait);

    void setCatalog(const std::vector<ShopItemData>& items);

    void setSellCatalog(const std::vector<ShopItemData>& items);

    void updateAvailable(const std::unordered_set<ItemType>& available_items);

    void showMessage(std::string message);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;

    void looseFocus() override;
};

#endif
