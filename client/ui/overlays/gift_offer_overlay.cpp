#include "gift_offer_overlay.h"

#include <algorithm>
#include <utility>

#include "../constants.h"

namespace GiftOfferLayout {
constexpr int CENTER_X = UIConstants::SCREEN_WIDTH / 2;
constexpr int CENTER_Y = UIConstants::SCREEN_HEIGHT / 2;

// titulo y item arriba del centro, botones al centro, error abajo
constexpr int TITLE_Y = CENTER_Y - 120;
constexpr int ITEM_Y = CENTER_Y - 74;
constexpr int BUTTONS_OFFSET_X = 90;  // cada boton se corre esto del centro
constexpr int ACCEPT_X = CENTER_X - BUTTONS_OFFSET_X;
constexpr int REJECT_X = CENTER_X + BUTTONS_OFFSET_X;
constexpr int BUTTON_SIZE = 64;
constexpr int BUTTON_Y = CENTER_Y - 10;
constexpr int BUTTON_LABEL_GAP = 8;
constexpr int BUTTON_LABEL_Y = BUTTON_Y + BUTTON_SIZE + BUTTON_LABEL_GAP;
constexpr int ERROR_Y = CENTER_Y + 110;

// aviso que queda unos segundos arriba de la pantalla
constexpr float STATUS_DURATION = 5.0f;
constexpr int STATUS_Y = 24;
constexpr int STATUS_PADDING = 12;

const TextStyle TEXT_STYLE = {FontID::BODY, UIColors::WHITE};
const SDL2pp::Color BACKDROP(25, 25, 25, 220);
const SDL2pp::Color STATUS_BACKDROP(25, 25, 25, 140);

constexpr uint8_t SINGLE_ITEM = 1;
}  // namespace GiftOfferLayout

namespace Layout = GiftOfferLayout;

GiftOfferOverlay::GiftOfferOverlay(TextureManager& textures, TextManager& texts,
                                   SoundManager& sounds, const ItemMap& item_map,
                                   std::function<void(bool)> send_answer):
        UIComponent(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        item_map(item_map),
        send_answer(std::move(send_answer)),
        title(0, 0, "", Layout::TEXT_STYLE, texts),
        item(0, 0, "", Layout::TEXT_STYLE, texts),
        accept_label(0, 0, "Accept", Layout::TEXT_STYLE, texts),
        reject_label(0, 0, "Reject", Layout::TEXT_STYLE, texts),
        error(0, 0, "Could not send your answer. Try again.", Layout::TEXT_STYLE, texts),
        status_message(0, 0, "", Layout::TEXT_STYLE, texts),
        accept_button(
                Layout::ACCEPT_X - Layout::BUTTON_SIZE / 2, Layout::BUTTON_Y, Layout::BUTTON_SIZE,
                Layout::BUTTON_SIZE, textures, TextureID::BUTTON_CONFIRM, [this] { answer(true); },
                sounds),
        reject_button(
                Layout::REJECT_X - Layout::BUTTON_SIZE / 2, Layout::BUTTON_Y, Layout::BUTTON_SIZE,
                Layout::BUTTON_SIZE, textures, TextureID::BUTTON_CANCEL, [this] { answer(false); },
                sounds) {
    setVisible(false);
    centerLabel(accept_label, Layout::ACCEPT_X, Layout::BUTTON_LABEL_Y);
    centerLabel(reject_label, Layout::REJECT_X, Layout::BUTTON_LABEL_Y);
    centerLabel(error, Layout::CENTER_X, Layout::ERROR_Y);
}

void GiftOfferOverlay::show(const GiftOfferResponse& offer) {
    sender = offer.from;
    title.setText(sender + " sent you a gift");
    item.setText(std::to_string(offer.item.quantity.value_or(Layout::SINGLE_ITEM)) + " x " +
                 item_map.getName(offer.item.type));
    centerLabel(title, Layout::CENTER_X, Layout::TITLE_Y);
    centerLabel(item, Layout::CENTER_X, Layout::ITEM_Y);
    error.setVisible(false);
    setVisible(true);
}

void GiftOfferOverlay::handleStatus(const StatusResponse& status) {
    status_message.setText(status.getMessage());
    centerLabel(status_message, Layout::CENTER_X, Layout::STATUS_Y);
    status_time = Layout::STATUS_DURATION;

    if (isVisible() && status.getStatus() != 0 &&
        status.getMessage() == sender + "'s gift was cancelled") {
        setVisible(false);
    }
}

void GiftOfferOverlay::answer(bool accepted) {
    send_answer(accepted);
    setVisible(false);
}

void GiftOfferOverlay::update(float delta_time) {
    status_time = std::max(0.0f, status_time - delta_time);
}

void GiftOfferOverlay::draw(SDL2pp::Renderer& renderer) {
    if (isVisible()) {
        renderer.SetDrawColor(Layout::BACKDROP);
        renderer.FillRect(SDL2pp::Rect(x, y, width, height));
        title.draw(renderer);
        item.draw(renderer);
        accept_button.draw(renderer);
        reject_button.draw(renderer);
        accept_label.draw(renderer);
        reject_label.draw(renderer);
        if (error.isVisible())
            error.draw(renderer);
    }

    if (status_time > 0.0f) {
        renderer.SetDrawColor(Layout::STATUS_BACKDROP);
        renderer.FillRect(SDL2pp::Rect(status_message.getX() - Layout::STATUS_PADDING,
                                       status_message.getY() - Layout::STATUS_PADDING,
                                       status_message.getWidth() + 2 * Layout::STATUS_PADDING,
                                       status_message.getHeight() + 2 * Layout::STATUS_PADDING));
        status_message.draw(renderer);
    }
}

bool GiftOfferOverlay::handleEvent(const SDL_Event& event) {
    if (!isVisible())
        return false;

    if (!accept_button.handleEvent(event))
        reject_button.handleEvent(event);

    return true;
}

void GiftOfferOverlay::centerLabel(Label& label, int x, int y) {
    label.setPosition(x - label.getWidth() / 2, y);
}
