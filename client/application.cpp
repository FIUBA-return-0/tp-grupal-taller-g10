#include "application.h"

Application::Application(): sdl(SDL_INIT_VIDEO), window("Stardew Valley", 800, 600), game_state(1) {
    // iniciar hanlders de comandos
    player_views.emplace(1, PlayerView(1));
    last_ticks = 0;
}

void Application::updateViews() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);
        if (it == player_views.end()) {
            player_views.emplace(id, PlayerView(id));
            player_views.at(id).updateFromDTO(dto);
        } else {
            it->second.updateFromDTO(dto);
        }
    }
}

void Application::run() {
    const uint8_t TARGET_FPS = 30;
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;

    while (input_manager.shouldKeepRunning()) {
        const uint32_t frame_start = SDL_GetTicks();  // toma la hora a la que empieza el frame

        input_manager.updateStates();

        // manejar comandos
        // traer data from server
        // updateViews();

        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        window.clear();

        for (auto& [id, view]: player_views) {
            // harcodeado!
            view.updateFromDTO({1, 100, 100});
            if (input_manager.isPressed(SDL_SCANCODE_A)) {
                player_views.at(1).updateFromDTO({1, 80, 100});
            }

            view.update(delta_time);
            view.render(window.getRenderer());
        }


        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}
