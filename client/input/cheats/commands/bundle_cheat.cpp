#include "bundle_cheat.h"

#include <memory>
#include <unordered_map>

#include "common/bundles.h"
#include "common/requests/complete_bundle_request.h"

bool BundleCheat::execute(Context& ctx, const std::vector<std::string>& args) {
    if (args.size() != 1)
        return false;

    static const std::unordered_map<std::string, BundleType> bundles = {
            {"crops", BundleType::CROPS},
            {"metals", BundleType::METALS},
            {"animals", BundleType::ANIMAL_PRODUCTS},
            {"money", BundleType::MONEY},
            {"enemies", BundleType::ENEMY}};

    auto it = bundles.find(args[0]);
    if (it == bundles.end())
        return false;

    ctx.send(std::make_shared<CompleteBundleRequest>(ctx.my_username, it->second));
    return true;
}
