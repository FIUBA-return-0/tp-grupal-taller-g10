#include "all_bundles_cheat.h"

#include <memory>

#include "common/requests/complete_all_bundles_request.h"

bool AllBundlesCheat::execute(Context& ctx, const std::vector<std::string>& args) {
    if (!args.empty())
        return false;

    ctx.send(std::make_shared<CompleteAllBundlesRequest>(ctx.my_username));
    return true;
}
