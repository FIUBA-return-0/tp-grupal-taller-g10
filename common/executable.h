#ifndef EXECUTABLE_H
#define EXECUTABLE_H
#include <memory>

#include "server/game_monitor.h"

#include "parseable.h"


class Protocol;
class IExecutable: public IParseable {
public:
    ~IExecutable() override = default;
    virtual uint8_t get_opcode() = 0;
    static std::unique_ptr<IExecutable> create(Protocol& protocol, uint8_t opcode);
    virtual int execute(GameMonitor& gm) = 0;
};


#endif
