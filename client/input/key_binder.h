#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL.h>

#include "../core/context.h"

#include "command.h"
#include "i_event_handler.h"
#include "key_action.h"

class KeyBinder: public IEventHandler {
private:
    std::unordered_map<SDL_Scancode, std::unique_ptr<Command>> registered_key_down_commands;
    std::unordered_map<SDL_Scancode, std::unique_ptr<Command>> registered_key_up_commands;
    Context& ctx;

public:
    explicit KeyBinder(Context& ctx);
    void registerCommand(SDL_Scancode scancode, KeyAction key_action,
                         std::unique_ptr<Command> command);

    bool handleEvent(const SDL_Event& event) override;
};

#endif
