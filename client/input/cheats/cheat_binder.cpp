#include "cheat_binder.h"

#include <sstream>
#include <utility>
#include <vector>

CheatBinder::CheatBinder(Context& ctx): ctx(ctx) {}

void CheatBinder::registerCheat(const std::string& name, std::unique_ptr<CheatCommand> cheat) {
    cheats[name] = std::move(cheat);
}

bool CheatBinder::execute(const std::string& text) {
    std::istringstream stream(text);
    std::vector<std::string> parts;
    std::string part;
    while (stream >> part) parts.push_back(part);

    if (parts.empty())
        return false;

    const std::string name = parts[0].substr(1);
    auto it = cheats.find(name);
    if (it == cheats.end())
        return false;  // cheat que no existe

    const std::vector<std::string> args(parts.begin() + 1, parts.end());
    return it->second->execute(ctx, args);
}
