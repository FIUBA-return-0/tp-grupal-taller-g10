#ifndef COMMAND_H
#define COMMAND_H
#include <cstdint>
#include <vector>

class Command {
private:
    uint8_t opcode;

public:
    explicit Command(uint8_t opcode);
    virtual std::vector<char> parse() = 0;
    virtual int process_self() = 0;
    virtual ~Command() = default;
};

#endif
