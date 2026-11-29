#ifndef PARTY_STATE_H
#define PARTY_STATE_H
#include <memory>
#include <string>

#include "../visitors/party_visitor.h"
#include "server/game_monitor.h"

#include "state.h"

class GameMonitor;

/*
 * en este estado "no se procesa nada" sino q la reenvia la request por la cola
 * al hilo partida quien lo procesa con un partyVisitor */

class PartyState: public State {
private:
    PartyMembership membership;
    GameMonitor& game_monitor;
    std::shared_ptr<SenderQueue> sender_queue;
    std::string username;

public:
    PartyState(const PartyState&) = delete;
    PartyState& operator=(const PartyState&) = delete;
    explicit PartyState(PartyMembership party_membership, GameMonitor& game_monitor,
                        std::shared_ptr<SenderQueue> sender_queue, std::string username);
    bool isStillInParty() const;
    std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req) override;
    ~PartyState() override = default;
};

#endif
