#include "input_handler.h"

InputHandler::InputHandler() { ignore_time = 0; }

void InputHandler::registerCommand(SDL_Scancode scancode, std::unique_ptr<Command> command) {
    this->registered_commands[scancode] = std::move(command);
}

void InputHandler::executeCommands(const InputManager& input_manager,
                                   std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests,
                                   std::string username, float delta_time) {

    if (ignore_time > 0) {
        ignore_time -= delta_time;
        return;
    }

    ignore_time = .1;

    for (const auto& [scancode, command]: registered_commands) {
        if (input_manager.isPressed(scancode) && command) {
            command->execute(username, requests);
        }
    }
}
