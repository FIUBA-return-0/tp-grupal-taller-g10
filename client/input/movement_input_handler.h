#ifndef MOVEMENT_INPUT_HANDLER_H
#define MOVEMENT_INPUT_HANDLER_H

#include <cstdint>
#include <functional>
#include <utility>

#include "i_event_handler.h"

class MovementInputHandler: public IEventHandler {
private:
    int8_t up, down, left, right;
    int8_t last_dx, last_dy;

    std::function<void(int8_t, int8_t)> send;

    void sendIfChanged();

public:
    MovementInputHandler(const MovementInputHandler&) = delete;
    MovementInputHandler& operator=(const MovementInputHandler&) = delete;

    explicit MovementInputHandler(std::function<void(int8_t, int8_t)> send);
    bool handleEvent(const SDL_Event& event) override;
    void stop();
};

#endif
