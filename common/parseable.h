#ifndef PARSEABLE_H
#define PARSEABLE_H
#include <vector>

class IParseable {
public:
    virtual ~IParseable() = default;
    virtual std::vector<char> parse() = 0;
    int getOpcode() const { return opcode; }

protected:
    int opcode;
};

#endif
