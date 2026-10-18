#include "application.h"

#include <iostream>  //TEMP TODO REMOVE

Application::Application(): window("hola", 800, 600) {
    SDL_Init(SDL_INIT_VIDEO);  // TODO CHECK ERROR
    should_keep_running = true;
}

void Application::run() {
    window.init();

    const int TARGET_FPS = 30;
    const Uint32 FRAME_TARGET_TIME = 1000 / TARGET_FPS;

    uint32_t lastFrameTime = SDL_GetTicks();

    while (should_keep_running) {
        uint32_t timeToWait = FRAME_TARGET_TIME - (SDL_GetTicks() - lastFrameTime);

        if (timeToWait > 0 && timeToWait <= FRAME_TARGET_TIME) {
            SDL_Delay(timeToWait);
        }

        // float deltaTime = (SDL_GetTicks() - lastFrameTime) / 1000.0f;
        lastFrameTime = SDL_GetTicks();

        input_manager.updateStates();

        if (input_manager.shouldKeepRunning() == false)
            this->should_keep_running = false;

        if (input_manager.isPressed(SDL_SCANCODE_A))
            std::cout << "A" << std::endl;

        // update game
        window.present();
    }
}
