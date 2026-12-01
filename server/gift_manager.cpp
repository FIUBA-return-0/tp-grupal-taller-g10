#include "gift_manager.h"

#include <stdexcept>

#include "server/constants.h"
#include "server/messages.h"

#include "game_state.h"

GiftManager::GiftManager(GameState& game_state): game_state(game_state) {}

bool GiftManager::isGiftable(const item_t& item) {
    return item.category != ItemCategory::Tool && item.type != ItemType::BED;
}

std::pair<std::string, item_t> GiftManager::offer(const std::string& username,
                                                  const position_t& pos) {
    const auto receiver = game_state.otherPlayerAt(username, pos);
    Player& giver = game_state.getPlayer(username);
    const item_t* held = giver.getSelected();
    if (!receiver || !held || !isGiftable(*held)) {
        throw std::invalid_argument(NOTHING_TO_GIFT);
    }
    if (pending.contains(*receiver)) {
        throw std::invalid_argument(*receiver + ALREADY_HAS_PENDING_GIFT);
    }
    pending.insert_or_assign(*receiver, Offer{username, giver.selected_slot, *held});
    return {*receiver, *held};
}

std::vector<GiftNotice> GiftManager::answer(const std::string& receiver, const bool accepted) {
    const auto offer_it = pending.find(receiver);
    if (offer_it == pending.end()) {
        return {{receiver, STATUS_ERROR, NO_PENDING_GIFT}};
    }
    const Offer offer = offer_it->second;
    pending.erase(offer_it);

    if (!accepted) {
        return {{receiver, STATUS_OK, GIFT_REJECTED},
                {offer.from, STATUS_OK, receiver + REJECTED_YOUR_GIFT}};
    }
    try {
        transfer(offer, receiver);
    } catch (const std::invalid_argument& e) {
        return {{receiver, STATUS_ERROR, e.what()}, {offer.from, STATUS_ERROR, e.what()}};
    }
    return {{receiver, STATUS_OK, GIFT_ACCEPTED},
            {offer.from, STATUS_OK, receiver + ACCEPTED_YOUR_GIFT}};
}

void GiftManager::transfer(const Offer& offer, const std::string& to) {
    if (!game_state.hasPlayer(offer.from)) {
        throw std::invalid_argument(offer.from + NO_LONGER_IN_GAME);
    }
    Player& giver = game_state.getPlayer(offer.from);
    Player& receiver = game_state.getPlayer(to);
    if (!giver.hasInSlot(offer.slot, offer.item)) {
        throw std::invalid_argument(GIFT_NO_LONGER_AVAILABLE);
    }
    try {
        receiver.give(offer.item);
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument(to + NO_ROOM_FOR_GIFT);
    }
    giver.removeFrom(offer.slot, *offer.item.quantity);
}

std::vector<GiftNotice> GiftManager::cancelAllOf(const std::string& username) {
    std::vector<GiftNotice> notices;
    if (const auto received = pending.find(username); received != pending.end()) {
        notices.push_back({received->second.from, STATUS_ERROR, username + LEFT_GIFT_CANCELLED});
        pending.erase(received);
    }
    std::erase_if(pending, [&](const auto& entry) {
        const auto& [receiver, offer] = entry;
        if (offer.from != username) {
            return false;
        }
        notices.push_back({receiver, STATUS_ERROR, username + GIFT_CANCELLED});
        return true;
    });
    return notices;
}
