#ifndef GOLD_CHEAT_H
#define GOLD_CHEAT_H

#include <string>
#include <vector>

#include "../cheat_command.h"

class GoldCheat: public CheatCommand {
public:
    bool execute(Context& ctx, const std::vector<std::string>& args) override;
};

#endif
