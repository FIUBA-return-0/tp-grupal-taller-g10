#ifndef ALL_BUNDLES_CHEAT_H
#define ALL_BUNDLES_CHEAT_H

#include <string>
#include <vector>

#include "../cheat_command.h"

class AllBundlesCheat: public CheatCommand {
public:
    bool execute(Context& ctx, const std::vector<std::string>& args) override;
};

#endif
