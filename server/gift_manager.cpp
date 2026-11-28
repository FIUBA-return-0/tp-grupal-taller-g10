#include "gift_manager.h"

#include <stdexcept>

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
        throw std::invalid_argument("Nothing to gift");
    }
    if (pending.contains(*receiver)) {
        throw std::invalid_argument(*receiver + " already has a pending gift");
    }
    pending.insert_or_assign(*receiver, Offer{username, giver.selected_slot, *held});
    return {*receiver, *held};
}

std::vector<GiftNotice> GiftManager::answer(const std::string& receiver, const bool accepted) {
    const auto offer_it = pending.find(receiver);
    if (offer_it == pending.end()) {
        return {{receiver, 1, "You have no pending gift"}};
    }
    const Offer offer = offer_it->second;
    pending.erase(offer_it);

    if (!accepted) {
        return {{receiver, 0, "Gift rejected"}, {offer.from, 0, receiver + " rejected your gift"}};
    }
    try {
        transfer(offer, receiver);
    } catch (const std::invalid_argument& e) {
        return {{receiver, 1, e.what()}, {offer.from, 1, e.what()}};
    }
    return {{receiver, 0, "Gift accepted"}, {offer.from, 0, receiver + " accepted your gift"}};
}

void GiftManager::transfer(const Offer& offer, const std::string& to) {
    // el que regala puede haberse ido de la partida mientras tanto
    if (!game_state.hasPlayer(offer.from)) {
        throw std::invalid_argument(offer.from + " is no longer in the game");
    }
    Player& giver = game_state.getPlayer(offer.from);
    Player& receiver = game_state.getPlayer(to);
    if (!giver.hasInSlot(offer.slot, offer.item)) {
        throw std::invalid_argument("The gift is no longer available");
    }
    try {
        receiver.give(offer.item);
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument(to + " has no room for the gift");
    }
    giver.removeFrom(offer.slot, *offer.item.quantity);
}

std::vector<GiftNotice> GiftManager::cancelAllOf(const std::string& username) {
    std::vector<GiftNotice> notices;
    if (const auto received = pending.find(username); received != pending.end()) {
        notices.push_back({received->second.from, 1, username + " left, the gift was cancelled"});
        pending.erase(received);
    }
    std::erase_if(pending, [&](const auto& entry) {
        const auto& [receiver, offer] = entry;
        if (offer.from != username) {
            return false;
        }
        notices.push_back({receiver, 1, username + "'s gift was cancelled"});
        return true;
    });
    return notices;
}
