#include "application.h"

Application::Application(const std::string& username, bool create_party,
                         const std::string& hostname, const std::string& servname):
        sdl(SDL_INIT_VIDEO),
        window("Stardew Valley", 800, 600),
        protocol(Socket(hostname.c_str(), servname.c_str()), ResponseParser::fromProtocol),
        responses(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        requests(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        receiver(protocol, responses, nullptr),
        sender(protocol, requests),
        ctx(requests) {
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

    last_ticks = SDL_GetTicks();

    receiver.start();
    sender.start();

    // TODO harcodeado
    if (create_party) {
        requests->push(std::make_shared<CreateRequest>("hola", username));
        // in_game = true;
    }
}

void Application::createParty() {
    // if (in_game) {
    //     return;
    // }
    requests->push(std::make_shared<CreateRequest>("hola", "facu"));
    // in_game = true;
}

void Application::run() {
    const uint8_t TARGET_FPS = 10;
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;

    // auto main_menu = std::make_unique<ConfigScreen>(ctx);
    auto game_screen = std::make_unique<GameScreen>(ctx);

    bool is_game_screen = true;
    auto actual_screen = &game_screen;

    while (ctx.should_keep_running) {
        const uint32_t frame_start = SDL_GetTicks();

        event_pumper.pumpEvents(ctx, *(*actual_screen));

        // tiempo que paso desde el ultimo frame, en segundos
        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        window.clear();

        if (is_game_screen) {
            std::shared_ptr<IParseable> response;
            while (responses->try_pop(response)) {
                game_screen->handleResponse(*response);
            }

            game_screen->updateViews();
            game_screen->update(delta_time, window.getRenderer());
        }

        (*actual_screen)->draw(window.getRenderer());

        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}
