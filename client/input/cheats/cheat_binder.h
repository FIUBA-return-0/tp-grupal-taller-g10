#ifndef CHEAT_BINDER_H
#define CHEAT_BINDER_H

#include <memory>
#include <string>
#include <unordered_map>

#include "../../core/context.h"

#include "cheat_command.h"

class CheatBinder {
private:
    std::unordered_map<std::string, std::unique_ptr<CheatCommand>> cheats;
    Context& ctx;

public:
    explicit CheatBinder(Context& ctx);

    void registerCheat(const std::string& name, std::unique_ptr<CheatCommand> cheat);

    bool execute(const std::string& text);
};

#endif
