#ifndef SHOP_VIEW_H
#define SHOP_VIEW_H

#include <functional>
#include <memory>
#include <string>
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

    MultilineLabel welcome_label;
    Label message_label;
    Button cancel_button;

    std::vector<std::unique_ptr<ShopItemRow>> rows;
    NPCType npc = NPCType::Pierre;

    void updateLayout();

    void closeShop();

public:
    ShopView(int x, int y, TextureManager& textures, TextManager& texts, const ItemMap& item_map,
             std::function<void(ItemType)> on_buy, std::function<void()> on_close);

    void setNPC(NPCType npc);

    NPCType getNPC() const;

    void setCatalog(const std::unordered_map<ItemType, item_t>& catalog);

    void showMessage(std::string message);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;

    void looseFocus() override;
};

#endif
