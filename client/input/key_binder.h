#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL.h>

#include "common/libs/queue.h"
#include "common/requestDTO.h"

#include "command.h"
#include "i_event_handler.h"

class KeyBinder: public IEventHandler {
private:
    std::unordered_map<SDL_Scancode, std::unique_ptr<Command>> registered_commands;

public:
    void registerCommand(SDL_Scancode scancode, std::unique_ptr<Command> command);
};

#endif
