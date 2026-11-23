#include "movement_input_handler.h"

MovementInputHandler::MovementInputHandler(std::function<bool(int8_t, int8_t)> send):
        up(0), down(0), left(0), right(0), last_dx(0), last_dy(0), send(std::move(send)) {}

bool MovementInputHandler::handleEvent(const SDL_Event& event) {
    if ((event.type != SDL_KEYDOWN && event.type != SDL_KEYUP) || event.key.repeat)
        return false;
    const bool keydown = event.type == SDL_KEYDOWN;

    switch (event.key.keysym.scancode) {
        case SDL_SCANCODE_W:
            up = keydown ? 1 : 0;
            break;
        case SDL_SCANCODE_S:
            down = keydown ? 1 : 0;
            break;
        case SDL_SCANCODE_A:
            left = keydown ? 1 : 0;
            break;
        case SDL_SCANCODE_D:
            right = keydown ? 1 : 0;
            break;
        default:
            return false;
    }
    sendIfChanged();
    return true;
}

void MovementInputHandler::sendIfChanged() {
    const int8_t dx = right - left;
    const int8_t dy = down - up;

    if (dx == last_dx && dy == last_dy)
        return;

    if (send(dx, dy)) {
        last_dx = dx;
        last_dy = dy;
    }
}

void MovementInputHandler::stop() {
    up = down = left = right = 0;
    sendIfChanged();
}
