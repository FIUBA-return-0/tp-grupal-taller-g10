#ifndef GIFT_MANAGER_H
#define GIFT_MANAGER_H

#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/types_temp.h"

class GameState;

struct GiftNotice {
    std::string to;
    uint8_t status;
    std::string message;
};

class GiftManager {
public:
    GiftManager(const GiftManager&) = delete;
    GiftManager& operator=(const GiftManager&) = delete;
    explicit GiftManager(GameState& game_state);

    static bool isGiftable(const item_t& item);

    std::pair<std::string, item_t> offer(const std::string& username, const position_t& pos);
    std::vector<GiftNotice> answer(const std::string& receiver, bool accepted);
    std::vector<GiftNotice> cancelAllOf(const std::string& username);

private:
    struct Offer {
        std::string from;
        uint8_t slot;
        item_t item;
    };

    GameState& game_state;
    std::unordered_map<std::string, Offer> pending;

    void transfer(const Offer& offer, const std::string& to);
};

#endif
