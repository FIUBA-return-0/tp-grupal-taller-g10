#ifndef ENERGY_CHEAT_H
#define ENERGY_CHEAT_H

#include <string>
#include <vector>

#include "../cheat_command.h"

class EnergyCheat: public CheatCommand {
public:
    bool execute(Context& ctx, const std::vector<std::string>& args) override;
};

#endif
