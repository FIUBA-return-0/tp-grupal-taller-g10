#include "application.h"

#include <iostream>

Application::Application(): sdl(SDL_INIT_VIDEO), window("Stardew Valley", 800, 600) {}

void Application::run() {
    const uint8_t TARGET_FPS = 30;
    // ms que debe durar cada frame (a 30 fps -> 33 ms)
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;

    while (input_manager.shouldKeepRunning()) {
        const uint32_t frame_start = SDL_GetTicks();  // toma la hora a la que empieza el frame

        input_manager.updateStates();

        if (input_manager.isPressed(SDL_SCANCODE_A)) {
            std::cout << "A" << std::endl;
        }

        // actualizamos el juego
        window.clear();
        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}
