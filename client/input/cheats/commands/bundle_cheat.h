#ifndef BUNDLE_CHEAT_H
#define BUNDLE_CHEAT_H

#include <string>
#include <vector>

#include "../cheat_command.h"

class BundleCheat: public CheatCommand {
public:
    bool execute(Context& ctx, const std::vector<std::string>& args) override;
};

#endif
