#ifndef SHOP_VIEW_H
#define SHOP_VIEW_H

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

#include "../../render/npcs_map.h"
#include "../components/button.h"
#include "../components/multiline_label.h"
#include "../i_focusable.h"

#include "shop_item_row.h"

class ShopView: public UIComponent, public IFocusable {
private:
    TextureManager& textures;
    TextManager& texts;

    const ItemMap& item_map;

    std::function<void(ItemType)> on_buy;
    std::function<void()> on_close;

    Image background;
    Image seller_image;
    Image money_icon;

    MultilineLabel welcome_label;
    Label message_label;
    Label money_label;
    Label buy_label;

    Button confirm_button;
    Button cancel_button;

    std::vector<std::unique_ptr<ShopItemRow>> rows;
    std::optional<ItemType> selected_item;

    void updateLayout();

    void selectItem(ItemType item);

    void confirmPurchase();

    void closeShop();

public:
    ShopView(int x, int y, TextureManager& textures, TextManager& texts, const ItemMap& item_map,
             std::function<void(ItemType)> on_buy, std::function<void()> on_close);

    void setNPC(NPCType npc);

    void setCatalog(const std::unordered_map<ItemType, item_t>& catalog);

    void setMoney(std::uint32_t money);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;

    void looseFocus() override;
};

#endif
