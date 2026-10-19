#ifndef EXECUTABLE_H
#define EXECUTABLE_H
#include <memory>

#include "parseable.h"

class Protocol;
class IExecutable: public IParseable {
public:
    ~IExecutable() override = default;
    static std::unique_ptr<IExecutable> create(Protocol& protocol, uint8_t opcode);
    virtual int execute() = 0;
};


#endif
