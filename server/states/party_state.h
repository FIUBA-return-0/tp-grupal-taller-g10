#ifndef PARTY_STATE_H
#define PARTY_STATE_H
#include <memory>
#include <string>

#include "../visitors/party_visitor.h"

#include "state.h"

class GameMonitor;

/*
 * en este estado "no se procesa nada" sino q la reenvia la request por la cola
 * al hilo partida quien lo procesa con un partyVisitor */

class PartyState: public State {
private:
    std::shared_ptr<RecvQueue> party_queue;
    GameMonitor& game_monitor;
    std::shared_ptr<SenderQueue> sender_queue;
    std::string username;

public:
    PartyState(const PartyState&) = delete;
    PartyState& operator=(const PartyState&) = delete;
    explicit PartyState(std::shared_ptr<RecvQueue> party_queue, GameMonitor& game_monitor,
                        std::shared_ptr<SenderQueue> sender_queue, std::string username);
    std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req) override;
    ~PartyState() override = default;
};

#endif
