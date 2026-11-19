#ifndef SHOP_VIEW_H
#define SHOP_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "../../audio/sound_manager.h"
#include "../components/button.h"
#include "../components/multiline_label.h"
#include "../i_focusable.h"

#include "shop_item_data.h"
#include "shop_item_row.h"

class ShopView: public UIComponent, public IFocusable {
private:
    TextureManager& textures;
    TextManager& texts;
    [[maybe_unused]] SoundManager& sounds;

    std::function<void(ItemType)> on_buy;
    std::function<void()> on_close;

    Image background;
    Image seller_image;

    MultilineLabel welcome_label;
    Label message_label;
    Button cancel_button;

    std::vector<std::unique_ptr<ShopItemRow>> rows;

    void updateLayout();

public:
    ShopView(int x, int y, TextureManager& textures, TextManager& texts, SoundManager& sounds,
             std::function<void(ItemType)> on_buy, std::function<void()> on_close);

    void showLoading(SpriteRef portrait);

    void setCatalog(const std::vector<ShopItemData>& items);

    void showMessage(std::string message);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;

    void looseFocus() override;
};

#endif
