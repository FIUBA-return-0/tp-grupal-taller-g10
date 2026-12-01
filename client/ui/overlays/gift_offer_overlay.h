#ifndef GIFT_OFFER_OVERLAY_H
#define GIFT_OFFER_OVERLAY_H

#include <functional>
#include <string>

#include "../../../common/responses/gift_offer_response.h"
#include "../../../common/responses/status_response.h"
#include "../../render/sprite_maps/item_map.h"
#include "../components/button.h"
#include "../components/label.h"

class GiftOfferOverlay: public UIComponent {
private:
    const ItemMap& item_map;
    std::function<void(bool)> send_answer;
    std::string sender;
    Label title;
    Label item;
    Label accept_label;
    Label reject_label;
    Label error;
    Label status_message;
    float status_time = 0.0f;
    Button accept_button;
    Button reject_button;

    void answer(bool accepted);
    static void centerLabel(Label& label, int x, int y);

public:
    GiftOfferOverlay(TextureManager& textures, TextManager& texts, SoundManager& sounds,
                     const ItemMap& item_map, std::function<void(bool)> send_answer);

    void show(const GiftOfferResponse& offer);
    void handleStatus(const StatusResponse& status);
    void update(float delta_time);
    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;
};

#endif
