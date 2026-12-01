#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL.h>

#include "../app/context.h"
#include "../ui/interfaces/i_focusable.h"

#include "command.h"
#include "i_event_handler.h"
#include "key_action.h"

// TODO wrapearlo, no debería ser "focusable", no es UI
class KeyBinder: public IEventHandler, public IFocusable {
private:
    std::unordered_map<SDL_Scancode, std::unique_ptr<Command>> registered_key_down_commands;
    std::unordered_map<SDL_Scancode, std::unique_ptr<Command>> registered_key_up_commands;
    Context& ctx;

public:
    KeyBinder(const KeyBinder&) = delete;
    KeyBinder& operator=(const KeyBinder&) = delete;

    explicit KeyBinder(Context& ctx);
    void registerCommand(SDL_Scancode scancode, KeyAction key_action,
                         std::unique_ptr<Command> command);

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;
};

#endif
