#ifndef PARSEABLE_H
#define PARSEABLE_H
#include <vector>

class IParseable {
    virtual ~IParseable() = default;
    virtual std::vector<char> parse();
};

#endif
