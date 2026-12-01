#ifndef MOVE_UP_COMMAND_H
#define MOVE_UP_COMMAND_H

#include <memory>
#include <string>

#include "client/input/command.h"

class KeyDownCommand: public Command {
private:
    uint16_t diff_x;
    uint16_t diff_y;

public:
    explicit KeyDownCommand(uint16_t diff_x, uint16_t diff_y);
    void execute(Context& ctx) override;
};

#endif
