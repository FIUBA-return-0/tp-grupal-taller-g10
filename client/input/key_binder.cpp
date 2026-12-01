#include "key_binder.h"

KeyBinder::KeyBinder(Context& ctx): ctx(ctx) {}

void KeyBinder::registerCommand(SDL_Scancode scancode, KeyAction key_action,
                                std::unique_ptr<Command> command) {
    if (key_action == KeyAction::DOWN) {
        this->registered_key_down_commands[scancode] = std::move(command);
    } else if (key_action == KeyAction::UP) {
        this->registered_key_up_commands[scancode] = std::move(command);
    }
}

bool KeyBinder::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
        auto it = this->registered_key_down_commands.find(event.key.keysym.scancode);
        if (it == this->registered_key_down_commands.end())
            return false;
        it->second->execute(this->ctx);
        return true;
    } else if (event.type == SDL_KEYUP) {
        auto it = this->registered_key_up_commands.find(event.key.keysym.scancode);
        if (it == this->registered_key_up_commands.end())
            return false;
        it->second->execute(this->ctx);
        return true;
    }
    return false;
}

void KeyBinder::getFocus() {}
void KeyBinder::looseFocus() {}
