#ifndef CREATE_COMMAND_H
#define CREATE_COMMAND_H
#include <memory>
#include <string>
#include <vector>

#include "../parseable.h"
#include "common/executable.h"
#include "common/protocol.h"
class CreateCommand: public IExecutable {
private:
    uint8_t opcode;
    std::string party_name;
    std::string player_name;

public:
    CreateCommand(std::string&& party_name, std::string&& player_name);
    std::vector<char> parse() override;
    static std::unique_ptr<CreateCommand> from_protocol(Protocol& protocol);
    int execute(GameMonitor& game_monitor) override;
    uint8_t get_opcode() override;
    ~CreateCommand() override = default;
};

#endif
