#include "gold_cheat.h"

#include <memory>

#include "common/requests/modify_gold_request.h"

bool GoldCheat::execute(Context& ctx, const std::vector<std::string>& args) {
    int16_t amount;
    if (args.size() != 1 || !parseInt16(args[0], amount))
        return false;

    ctx.send(std::make_shared<ModifyGoldRequest>(ctx.my_username, amount));
    return true;
}
