#ifndef PLAYER_STATUS_RESPONSE_H
#define PLAYER_STATUS_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/entities/player.h"
#include "common/protocol.h"

class PlayerStatusResponse: public IParseable {
public:
    explicit PlayerStatusResponse(const std::string&& username, uint16_t hp, uint16_t energy);
    static std::shared_ptr<PlayerStatusResponse> fromProtocol(Protocol& protocol);
    std::vector<char> parse() override;
    int16_t getHP() const;
    int16_t getEnergy() const;
    const std::string& getUsername() const;

private:
    std::string username;
    uint16_t hp;
    uint16_t energy;
};

#endif
