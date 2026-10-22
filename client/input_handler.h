#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL.h>

#include "../common/libs/queue.h"
#include "../common/requestDTO.h"

#include "command.h"
#include "input_manager.h"

class InputHandler {
private:
    std::unordered_map<SDL_Scancode, std::unique_ptr<Command>> registered_commands;
    float ignore_time;

public:
    InputHandler();

    void registerCommand(SDL_Scancode scancode, std::unique_ptr<Command> command);
    void executeCommands(const InputManager& input_manager,
                         std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests,
                         std::string username, float delta_time);
};

#endif
