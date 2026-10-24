#include "application.h"

Application::Application(const std::string& username, bool create_party,
                         const std::string& hostname, const std::string& servname):
        sdl(SDL_INIT_VIDEO),
        window("Stardew Valley", 500, 500),
        game_state(username),
        protocol(Socket(hostname.c_str(), servname.c_str())),
        responses(std::make_shared<Queue<std::shared_ptr<Response>>>()),
        requests(std::make_shared<Queue<std::shared_ptr<Request>>>()),
        receiver(protocol, responses),
        sender(protocol, requests) {

    input_handler.registerCommand(SDL_SCANCODE_A, std::make_unique<MoveLeftCommand>());
    input_handler.registerCommand(SDL_SCANCODE_D, std::make_unique<MoveRightCommand>());
    input_handler.registerCommand(SDL_SCANCODE_W, std::make_unique<MoveUpCommand>());
    input_handler.registerCommand(SDL_SCANCODE_S, std::make_unique<MoveDownCommand>());

    auto& renderer = this->window.getRenderer();

    sprites.load(renderer, SpriteType::PLAYER_INMOBILE, "assets/player_INMOBILE.png", 28, 56, 1);
    sprites.load(renderer, SpriteType::PLAYER_DOWN, "assets/player_DOWN.png", 32, 56, 4);
    sprites.load(renderer, SpriteType::PLAYER_UP, "assets/player_UP.png", 28, 56, 4);
    sprites.load(renderer, SpriteType::PLAYER_LEFT, "assets/player_LEFT.png", 30, 56, 4);
    sprites.load(renderer, SpriteType::PLAYER_RIGHT, "assets/player_RIGHT.png", 30, 54, 4);

    player_views.emplace(username,
                         PlayerView(username, SpriteType::PLAYER_INMOBILE, {username, 1, 1}));
    last_ticks = SDL_GetTicks();

    receiver.start();
    sender.start();

    // TODO harcodeado
    if (create_party) {
        std::cout << "create" << std::endl;
        requests->push(std::make_shared<Request>(CreateRequest{"hola", username}));
    } else {
        requests->push(std::make_shared<Request>(JoinRequest{"hola", username}));
    }
}

void Application::updateViews() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);

        if (it == player_views.end()) {
            player_views.emplace(id,
                                 PlayerView(id, SpriteType::PLAYER_INMOBILE, {id, dto.x, dto.y}));
        } else {
            it->second.updateFromDTO(dto);
        }
    }
}

void Application::handleResponse(GameState& game_state, const Response& response) {
    constexpr int CELL_SIZE = 50;

    if (const auto* move = std::get_if<MoveResponse>(&response)) {
        const PlayerDTO dto{move->username, static_cast<uint16_t>(move->x * CELL_SIZE),
                            static_cast<uint16_t>(move->y * CELL_SIZE)};

        game_state.updatePlayer(dto);
    }
}

void Application::run() {
    const uint8_t TARGET_FPS = 60;
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;
    auto main_menu = std::make_unique<MainMenu>();

    while (input_manager.shouldKeepRunning()) {
        const uint32_t frame_start = SDL_GetTicks();

        input_manager.updateStates(*main_menu);

        // tiempo que paso desde el ultimo frame, en segundos
        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        input_handler.executeCommands(input_manager, requests, game_state.my_username, delta_time);

        std::shared_ptr<Response> response;
        while (responses->try_pop(response)) {
            handleResponse(game_state, *response);
        }

        updateViews();

        window.clear();

        for (auto& [id, view]: player_views) {
            view.update(delta_time, sprites);
            view.render(window.getRenderer(), sprites);
        }

        main_menu.get()->draw(window.getRenderer());

        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}
