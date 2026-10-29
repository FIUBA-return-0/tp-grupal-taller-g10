#include "application.h"

Application::Application(const std::string& username, bool create_party,
                         const std::string& hostname, const std::string& servname):
        sdl(SDL_INIT_VIDEO),
        window("Stardew Valley", 800, 600),
        game_state(username),
        protocol(Socket(hostname.c_str(), servname.c_str())),
        responses(std::make_shared<Queue<std::shared_ptr<Response>>>()),
        requests(std::make_shared<Queue<std::shared_ptr<Request>>>()),
        receiver(protocol, responses),
        sender(protocol, requests) {
    ctx.should_keep_running = true;

    auto& renderer = this->window.getRenderer();

    ctx.textures.load(renderer, TextureID::PLAYER_STATIC, "assets/player_INMOBILE.png");
    ctx.textures.load(renderer, TextureID::PLAYER_DOWN, "assets/player_DOWN.png", 32, 56, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_UP, "assets/player_UP.png", 28, 56, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_LEFT, "assets/player_LEFT.png", 30, 56, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_RIGHT, "assets/player_RIGHT.png", 30, 54, 4);

    ctx.textures.load(renderer, TextureID::MENU_BACKGROUND, "assets/main_menu.png");
    ctx.textures.load(renderer, TextureID::CONFIG_BACKGROUND, "assets/config_screen.png");
    ctx.textures.load(renderer, TextureID::INPUT_BOX, "assets/input_box.png");
    ctx.textures.load(renderer, TextureID::BUTTON_CONNECT, "assets/button_connect.png");
    ctx.textures.load(renderer, TextureID::BUTTON_NEW, "assets/button_new.png");
    ctx.textures.load(renderer, TextureID::BUTTON_LOAD, "assets/button_load.png");
    ctx.textures.load(renderer, TextureID::BUTTON_COOP, "assets/button_coop.png");
    ctx.textures.load(renderer, TextureID::BUTTON_EXIT, "assets/button_exit.png");

    if (TTF_Init() == -1) {
        throw std::runtime_error("TTF_Init: " + std::string(TTF_GetError()));
    }

    ctx.texts.loadFont(FontID::BODY, "assets/geist_pixel.ttf", 24);

    player_views.emplace(username,
                         PlayerView(username, TextureID::PLAYER_STATIC, {username, 1, 1}));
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
            player_views.emplace(id, PlayerView(id, TextureID::PLAYER_STATIC, {id, dto.x, dto.y}));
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

    auto main_menu = std::make_unique<ConfigScreen>(ctx);

    while (ctx.should_keep_running) {
        const uint32_t frame_start = SDL_GetTicks();

        event_pumper.pumpEvents(ctx, *main_menu);

        // tiempo que paso desde el ultimo frame, en segundos
        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        std::shared_ptr<Response> response;
        while (responses->try_pop(response)) {
            handleResponse(game_state, *response);
        }

        updateViews();

        window.clear();

        for (auto& [id, view]: player_views) {
            view.update(delta_time, ctx.textures);
            view.render(window.getRenderer(), ctx.textures);
        }

        main_menu->draw(window.getRenderer());

        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}
