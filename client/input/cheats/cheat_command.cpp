#include "cheat_command.h"

bool CheatCommand::parseInt16(const std::string& text, int16_t& result) {
    int value;
    try {
        value = std::stoi(text);
    } catch (...) {
        return false;
    }
    if (value < INT16_MIN || value > INT16_MAX)
        return false;
    result = static_cast<int16_t>(value);
    return true;
}
