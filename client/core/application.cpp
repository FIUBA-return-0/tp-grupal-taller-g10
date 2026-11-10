#include "application.h"

Application::Application():
        sdl(SDL_INIT_VIDEO),
        window("Return 0; Valley", UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        ctx(
                [this](std::shared_ptr<IParseable> r) {
                    return this->requests->try_push(std::move(r));
                },
                [this](auto& u, auto& h, auto& s) { connect(u, h, s); },
                [this]() { return updateConnectionStatus(); },
                [this](ScreenId id) { screen_manager.requestTransition(id); }),
        screen_manager(ctx),
        global_keybindings(ctx),
        responses(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        requests(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        protocol(std::nullopt),
        server_connector(nullptr) {
    ctx.should_keep_running = true;

    loadPreloadedResources();
    setGlobalKeyBindings();

    last_ticks = SDL_GetTicks();
}

void Application::setStartScreen(ScreenId screen_id) {
    screen_manager.requestTransition(screen_id);
}

void Application::run() {
    const uint8_t TARGET_FPS = 120;
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;

    while (ctx.should_keep_running) {
        const uint32_t frame_start = SDL_GetTicks();

        screen_manager.update();

        event_pumper.pumpEvents(ctx, screen_manager.getActualScreen(), global_keybindings);

        // tiempo que paso desde el ultimo frame, en segundos
        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        window.clear();

        auto asResponseHandler = screen_manager.getActualScreen().asResponseHandler();
        if (asResponseHandler) {
            std::shared_ptr<IParseable> response;
            while (responses->try_pop(response)) {
                const auto parsed_response = dynamic_pointer_cast<const IResponse>(response);
                asResponseHandler->handleResponse(*parsed_response);
            }
        }

        auto asUpdatable = screen_manager.getActualScreen().asUpdatable();
        if (asUpdatable) {
            asUpdatable->update(delta_time);
        }

        screen_manager.getActualScreen().draw(window.getRenderer());

        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}

void Application::loadPreloadedResources() {
    auto& renderer = this->window.getRenderer();

    // TODO ver como cargarlo
    ctx.textures.load(renderer, TextureID::MAP_MOCK, "assets/map_mock.png", 64, 128, 4);

    ctx.textures.load(renderer, TextureID::PLAYER_DOWN, "assets/player_down.png", 64, 128, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_UP, "assets/player_up.png", 64, 128, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_LEFT, "assets/player_left.png", 64, 128, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_RIGHT, "assets/player_right.png", 64, 128, 4);

    ctx.textures.load(renderer, TextureID::HAIRS, "assets/hairs.png", 64, 128, 4);
    ctx.textures.load(renderer, TextureID::SHIRTS, "assets/shirts.png", 64, 128, 4);
    ctx.textures.load(renderer, TextureID::PANTS, "assets/pants.png", 64, 128, 4);
    ctx.textures.load(renderer, TextureID::EXTRAS, "assets/extras.png", 64, 128, 4);


    ctx.textures.load(renderer, TextureID::NPC_PIERRE, "assets/npc_pierre.png");
    ctx.textures.load(renderer, TextureID::NPC_CLINT, "assets/npc_clint.png");
    ctx.textures.load(renderer, TextureID::NPC_MARNIE, "assets/npc_marnie.png");
    ctx.textures.load(renderer, TextureID::NPC_ROBIN, "assets/npc_robin.png");

    ctx.textures.load(renderer, TextureID::PICTURE_PIERRE, "assets/picture_pierre.png");
    ctx.textures.load(renderer, TextureID::PICTURE_MARNIE, "assets/picture_marnie.png");
    ctx.textures.load(renderer, TextureID::PICTURE_CLINT, "assets/picture_clint.png");
    ctx.textures.load(renderer, TextureID::PICTURE_ROBIN, "assets/picture_robin.png");

    ctx.textures.load(renderer, TextureID::MAIN_MENU_BACKGROUND, "assets/main_menu_background.png");
    ctx.textures.load(renderer, TextureID::HOTBAR_BACKGROUND, "assets/hotbar_background.png");
    ctx.textures.load(renderer, TextureID::CHAT_BACKGROUND, "assets/chat_background.png");
    ctx.textures.load(renderer, TextureID::CHAT_IB_BACKGROUND, "assets/chat_input_background.png");
    ctx.textures.load(renderer, TextureID::SHOP_BACKGROUND, "assets/shop_menu_background.png");
    ctx.textures.load(renderer, TextureID::COIN, "assets/coin.png");
    ctx.textures.load(renderer, TextureID::BUTTON_CONFIRM, "assets/confirm.png");
    ctx.textures.load(renderer, TextureID::BUTTON_CANCEL, "assets/cancel.png");
    ctx.textures.load(renderer, TextureID::CONNECTION_SCREEN_BACKGROUND,
                      "assets/connection_screen_background.png");
    ctx.textures.load(renderer, TextureID::CUSTOMIZATION_SCREEN_BACKGROUND,
                      "assets/customization_screen_background.png");
    ctx.textures.load(renderer, TextureID::PLAYER_CUSTOMIZATION_BACKGROUND,
                      "assets/player_customization_background.png");

    ctx.textures.load(renderer, TextureID::LOGO_BIG, "assets/logo_big.png");
    ctx.textures.load(renderer, TextureID::INPUT_BOX, "assets/input_box.png");
    ctx.textures.load(renderer, TextureID::BUTTON_CONNECT, "assets/button_connect.png");
    ctx.textures.load(renderer, TextureID::BUTTON_NEW, "assets/button_new.png");
    ctx.textures.load(renderer, TextureID::BUTTON_CREATE, "assets/button_create.png");
    ctx.textures.load(renderer, TextureID::BUTTON_LOAD, "assets/button_load.png");
    ctx.textures.load(renderer, TextureID::BUTTON_COOP, "assets/button_coop.png");
    ctx.textures.load(renderer, TextureID::BUTTON_EXIT, "assets/button_exit.png");
    ctx.textures.load(renderer, TextureID::BUTTON_LEFT, "assets/button_left.png");
    ctx.textures.load(renderer, TextureID::BUTTON_RIGHT, "assets/button_right.png");
    ctx.textures.load(renderer, TextureID::BUTTON_OK, "assets/button_ok.png");

    ctx.textures.load(renderer, TextureID::HEALTH_BAR, "assets/health_bar.png");
    ctx.textures.load(renderer, TextureID::ENERGY_BAR, "assets/energy_bar.png");

    ctx.textures.load(renderer, TextureID::PICKAXE, "assets/pickaxe.png");
    ctx.textures.load(renderer, TextureID::SHOVEL, "assets/shovel.png");
    ctx.textures.load(renderer, TextureID::SWORD, "assets/sword.png");

    ctx.textures.load(renderer, TextureID::COW, "assets/cow.png");
    ctx.textures.load(renderer, TextureID::CHICKEN, "assets/chicken.png");

    ctx.textures.load(renderer, TextureID::STRAWBERRY_SEEDS, "assets/strawberry_seeds.png");
    ctx.textures.load(renderer, TextureID::SPRING_ONION_SEEDS, "assets/spring_onion_seeds.png");
    ctx.textures.load(renderer, TextureID::POTATO_SEEDS, "assets/potato_seeds.png");
    ctx.textures.load(renderer, TextureID::PUMPKIN_SEEDS, "assets/pumpkin_seeds.png");

    ctx.textures.load(renderer, TextureID::CHEST, "assets/chest.png");
    ctx.textures.load(renderer, TextureID::CHAIR, "assets/chair.png");
    ctx.textures.load(renderer, TextureID::TABLE, "assets/table.png");

    if (TTF_Init() == -1) {
        throw std::runtime_error("TTF_Init: " + std::string(TTF_GetError()));
    }

    ctx.texts.loadFont(FontID::BODY, "assets/geist_pixel.ttf", 35);
    ctx.texts.loadFont(FontID::SLOT, "assets/fira_code_bold.ttf", 23);
}

void Application::setGlobalKeyBindings() {
    this->global_keybindings.registerCommand(
            SDL_SCANCODE_F11, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this] { this->window.toogleFullScreen(); }));
}

void Application::connect(const std::string& username, const std::string& hostname,
                          const std::string& servname) {
    if (ctx.connection_status == ConnectionStatus::CONNECTED ||
        ctx.connection_status == ConnectionStatus::CONNECTING)
        return;

    server_connector = make_unique<ServerConnector>(hostname, servname);
    server_connector->start();
    ctx.connection_status = ConnectionStatus::CONNECTING;
    this->ctx.navigate(ScreenId::LOADING_SCREEN);

    this->ctx.my_username = username;
}

ConnectionStatus Application::updateConnectionStatus() {
    if (ctx.connection_status == ConnectionStatus::CONNECTED)
        return ConnectionStatus::CONNECTED;
    if (!server_connector)
        return ConnectionStatus::FAILED;
    if (server_connector->getStatus() == ConnectionStatus::CONNECTING)
        return ConnectionStatus::CONNECTING;

    server_connector->join();
    if (server_connector->getStatus() == ConnectionStatus::CONNECTED) {
        protocol = server_connector->takeProtocol();
        server_connector.reset();

        ctx.connection_status = ConnectionStatus::CONNECTED;

        startNetworkThreads();
        return ConnectionStatus::CONNECTED;
    } else if (server_connector->getStatus() == ConnectionStatus::FAILED) {
        ctx.connection_status = ConnectionStatus::FAILED;
        throw std::runtime_error("Error al intentar conectar con el servidor: " +
                                 server_connector->getError());
    }

    return ConnectionStatus::FAILED;
}

void Application::startNetworkThreads() {
    receiver = std::make_unique<Receiver>(protocol.value(), responses, nullptr);
    sender = std::make_unique<Sender>(protocol.value(), requests);

    receiver->start();
    sender->start();
}
