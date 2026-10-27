#include "key_binder.h"

void KeyBinder::registerCommand(SDL_Scancode scancode, std::unique_ptr<Command> command) {
    this->registered_commands[scancode] = std::move(command);
}
