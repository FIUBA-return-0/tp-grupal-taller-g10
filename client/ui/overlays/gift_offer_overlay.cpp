#include "gift_offer_overlay.h"

#include <algorithm>
#include <utility>

#include "../constants.h"

namespace {
constexpr int CENTER_X = UIConstants::SCREEN_WIDTH / 2;
constexpr int CENTER_Y = UIConstants::SCREEN_HEIGHT / 2;
constexpr int ACCEPT_X = CENTER_X - 90;
constexpr int REJECT_X = CENTER_X + 90;
constexpr int BUTTON_SIZE = 64;
constexpr int BUTTON_Y = CENTER_Y - 10;
constexpr float STATUS_DURATION = 5.0f;
constexpr int STATUS_Y = 24;
constexpr int STATUS_PADDING = 12;
const TextStyle TEXT_STYLE = {FontID::BODY, SDL2pp::Color(255, 255, 255, 255)};

void centerLabel(Label& label, int x, int y) { label.setPosition(x - label.getWidth() / 2, y); }
}  // namespace

GiftOfferOverlay::GiftOfferOverlay(TextureManager& textures, TextManager& texts,
                                   SoundManager& sounds, const ItemMap& item_map,
                                   std::function<bool(bool)> send_answer):
        UIComponent(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        item_map(item_map),
        send_answer(std::move(send_answer)),
        title(0, 0, "", TEXT_STYLE, texts),
        item(0, 0, "", TEXT_STYLE, texts),
        accept_label(0, 0, "Accept", TEXT_STYLE, texts),
        reject_label(0, 0, "Reject", TEXT_STYLE, texts),
        error(0, 0, "Could not send your answer. Try again.", TEXT_STYLE, texts),
        status_message(0, 0, "", TEXT_STYLE, texts),
        accept_button(
                ACCEPT_X - BUTTON_SIZE / 2, BUTTON_Y, BUTTON_SIZE, BUTTON_SIZE, textures,
                TextureID::BUTTON_CONFIRM, [this] { answer(true); }, sounds),
        reject_button(
                REJECT_X - BUTTON_SIZE / 2, BUTTON_Y, BUTTON_SIZE, BUTTON_SIZE, textures,
                TextureID::BUTTON_CANCEL, [this] { answer(false); }, sounds) {
    setVisible(false);
    centerLabel(accept_label, ACCEPT_X, BUTTON_Y + BUTTON_SIZE + 8);
    centerLabel(reject_label, REJECT_X, BUTTON_Y + BUTTON_SIZE + 8);
    centerLabel(error, CENTER_X, CENTER_Y + 110);
}

void GiftOfferOverlay::show(const GiftOfferResponse& offer) {
    sender = offer.from;
    title.setText(sender + " sent you a gift");
    item.setText(std::to_string(offer.item.quantity.value_or(1)) + " x " +
                 item_map.getName(offer.item.type));
    centerLabel(title, CENTER_X, CENTER_Y - 120);
    centerLabel(item, CENTER_X, CENTER_Y - 74);
    error.setVisible(false);
    setVisible(true);
}

void GiftOfferOverlay::handleStatus(const StatusResponse& status) {
    status_message.setText(status.getMessage());
    centerLabel(status_message, CENTER_X, STATUS_Y);
    status_time = STATUS_DURATION;

    // GIFT also carries outgoing gift updates, so only dismiss the matching cancellation.
    if (isVisible() && status.getStatus() != 0 &&
        status.getMessage() == sender + "'s gift was cancelled") {
        setVisible(false);
    }
}

void GiftOfferOverlay::answer(bool accepted) {
    if (send_answer(accepted))
        setVisible(false);
    else
        error.setVisible(true);
}

void GiftOfferOverlay::update(float delta_time) {
    status_time = std::max(0.0f, status_time - delta_time);
}

void GiftOfferOverlay::draw(SDL2pp::Renderer& renderer) {
    if (isVisible()) {
        renderer.SetDrawColor(25, 25, 25, 220);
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
        renderer.SetDrawColor(25, 25, 25, 140);
        renderer.FillRect(SDL2pp::Rect(status_message.getX() - STATUS_PADDING,
                                       status_message.getY() - STATUS_PADDING,
                                       status_message.getWidth() + 2 * STATUS_PADDING,
                                       status_message.getHeight() + 2 * STATUS_PADDING));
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
