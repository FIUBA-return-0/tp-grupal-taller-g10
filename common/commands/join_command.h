#ifndef JOIN_COMMAND_H
#define JOIN_COMMAND_H
#include <memory>
#include <string>
#include <vector>

#include "common/executable.h"
class JoinCommand: public IExecutable {
private:
    uint8_t opcode;
    uint16_t party_id;
    uint8_t player_id;
    std::string player_name;

public:
    JoinCommand(uint16_t party_id, uint8_t player_id, std::string&& player_name);
    std::vector<char> parse() override;
    static std::unique_ptr<JoinCommand> from_protocol(Protocol& protocol);
    int execute(GameMonitor& game_monitor) override;
    uint8_t get_opcode() override;
    ~JoinCommand() override = default;
};

#endif
