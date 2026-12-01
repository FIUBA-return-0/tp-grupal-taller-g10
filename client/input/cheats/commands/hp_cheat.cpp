#include "hp_cheat.h"

#include <memory>

#include "common/requests/set_hp_request.h"

bool HPCheat::execute(Context& ctx, const std::vector<std::string>& args) {
    int16_t hp;
    if (args.size() != 1 || !parseInt16(args[0], hp) || hp < 0)
        return false;

    ctx.send(std::make_shared<SetHPRequest>(ctx.my_username, hp));
    return true;
}
