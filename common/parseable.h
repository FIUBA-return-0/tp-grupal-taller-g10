#ifndef PARSEABLE_H
#define PARSEABLE_H
#include <vector>


class IParseable {
public:
    virtual std::vector<char> parse() = 0;
    virtual ~IParseable() = default;
    virtual uint8_t get_opcode() = 0;
};

#endif
