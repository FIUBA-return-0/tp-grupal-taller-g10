#include "energy_cheat.h"

#include <memory>

#include "common/requests/set_energy_request.h"

bool EnergyCheat::execute(Context& ctx, const std::vector<std::string>& args) {
    int16_t energy;
    if (args.size() != 1 || !parseInt16(args[0], energy) || energy < 0)
        return false;

    ctx.send(std::make_shared<SetEnergyRequest>(ctx.my_username, energy));
    return true;
}
