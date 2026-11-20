#ifndef CHEAT_COMMAND_H
#define CHEAT_COMMAND_H

#include <cstdint>
#include <string>
#include <vector>

#include "client/core/context.h"

class CheatCommand {
protected:
    static bool parseInt16(const std::string& text, int16_t& result);

public:
    virtual ~CheatCommand() = default;

    // false = argumentos invalidos
    virtual bool execute(Context& ctx, const std::vector<std::string>& args) = 0;
};

#endif
