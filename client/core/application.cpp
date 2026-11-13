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
            while (!screen_manager.hasPendingTransition() && responses->try_pop(response)) {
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
    ctx.textures.loadTexture(renderer, TextureID::MISSING_TEXTURE, "assets/ui/missing_texture.png");

    ctx.textures.loadTexture(renderer, TextureID::MAP_MOCK, "assets/maps/map_mock.png", 64, 128, 4);

    ctx.textures.loadTexture(renderer, TextureID::PLAYER_DOWN,
                             "assets/player/sprites/player_down.png", 64, 128, 4);
    ctx.textures.loadTexture(renderer, TextureID::PLAYER_UP, "assets/player/sprites/player_up.png",
                             64, 128, 4);
    ctx.textures.loadTexture(renderer, TextureID::PLAYER_LEFT,
                             "assets/player/sprites/player_left.png", 64, 128, 4);
    ctx.textures.loadTexture(renderer, TextureID::PLAYER_RIGHT,
                             "assets/player/sprites/player_right.png", 64, 128, 4);

    ctx.textures.loadTexture(renderer, TextureID::HAIRS, "assets/player/customization/hairs.png",
                             64, 128, 4);
    ctx.textures.loadTexture(renderer, TextureID::SHIRTS, "assets/player/customization/shirts.png",
                             64, 128, 4);
    ctx.textures.loadTexture(renderer, TextureID::PANTS, "assets/player/customization/pants.png",
                             64, 128, 4);
    ctx.textures.loadTexture(renderer, TextureID::EXTRAS, "assets/player/customization/extras.png",
                             64, 128, 4);


    ctx.textures.loadTexture(renderer, TextureID::NPC_PIERRE, "assets/npcs/sprites/npc_pierre.png");
    ctx.textures.loadTexture(renderer, TextureID::NPC_CLINT, "assets/npcs/sprites/npc_clint.png");
    ctx.textures.loadTexture(renderer, TextureID::NPC_MARNIE, "assets/npcs/sprites/npc_marnie.png");
    ctx.textures.loadTexture(renderer, TextureID::NPC_ROBIN, "assets/npcs/sprites/npc_robin.png");

    ctx.textures.loadTexture(renderer, TextureID::PICTURE_PIERRE,
                             "assets/npcs/portraits/picture_pierre.png");
    ctx.textures.loadTexture(renderer, TextureID::PICTURE_MARNIE,
                             "assets/npcs/portraits/picture_marnie.png");
    ctx.textures.loadTexture(renderer, TextureID::PICTURE_CLINT,
                             "assets/npcs/portraits/picture_clint.png");
    ctx.textures.loadTexture(renderer, TextureID::PICTURE_ROBIN,
                             "assets/npcs/portraits/picture_robin.png");

    ctx.textures.loadTexture(renderer, TextureID::MAIN_MENU_BACKGROUND,
                             "assets/ui/backgrounds/main_menu_background.png");
    ctx.textures.loadTexture(renderer, TextureID::HOTBAR_BACKGROUND,
                             "assets/ui/backgrounds/hotbar_background.png");
    ctx.textures.loadTexture(renderer, TextureID::CHAT_BACKGROUND,
                             "assets/ui/backgrounds/chat_background.png");
    ctx.textures.loadTexture(renderer, TextureID::CHAT_IB_BACKGROUND,
                             "assets/ui/backgrounds/chat_input_background.png");
    ctx.textures.loadTexture(renderer, TextureID::SHOP_BACKGROUND,
                             "assets/ui/backgrounds/shop_menu_background.png");
    ctx.textures.loadTexture(renderer, TextureID::COIN, "assets/ui/icons/coin.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_CONFIRM, "assets/ui/buttons/confirm.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_CANCEL, "assets/ui/buttons/cancel.png");
    ctx.textures.loadTexture(renderer, TextureID::CONNECTION_SCREEN_BACKGROUND,
                             "assets/ui/backgrounds/connection_screen_background.png");
    ctx.textures.loadTexture(renderer, TextureID::CUSTOMIZATION_SCREEN_BACKGROUND,
                             "assets/ui/backgrounds/customization_screen_background.png");
    ctx.textures.loadTexture(renderer, TextureID::PLAYER_CUSTOMIZATION_BACKGROUND,
                             "assets/ui/backgrounds/player_customization_background.png");
    ctx.textures.loadTexture(renderer, TextureID::CLOUD_SCREEN_BACKGROUND,
                             "assets/ui/backgrounds/cloud_screen_background.png");

    ctx.textures.loadTexture(renderer, TextureID::LOGO_BIG, "assets/ui/logos/logo_big.png");
    ctx.textures.loadTexture(renderer, TextureID::INPUT_BOX, "assets/ui/backgrounds/input_box.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_CONNECT,
                             "assets/ui/buttons/button_connect.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_NEW, "assets/ui/buttons/button_new.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_LOAD, "assets/ui/buttons/button_load.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_COOP, "assets/ui/buttons/button_coop.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_EXIT, "assets/ui/buttons/button_exit.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_LEFT, "assets/ui/buttons/button_left.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_RIGHT,
                             "assets/ui/buttons/button_right.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_OK, "assets/ui/buttons/button_ok.png");
    ctx.textures.loadTexture(renderer, TextureID::BUTTON_BACK, "assets/ui/buttons/button_back.png");

    ctx.textures.loadTexture(renderer, TextureID::HEALTH_BAR, "assets/ui/bars/health_bar.png");
    ctx.textures.loadTexture(renderer, TextureID::ENERGY_BAR, "assets/ui/bars/energy_bar.png");

    ctx.textures.loadTexture(renderer, TextureID::PICKAXE, "assets/items/tools/pickaxe.png");
    ctx.textures.loadTexture(renderer, TextureID::SHOVEL, "assets/items/tools/shovel.png");
    ctx.textures.loadTexture(renderer, TextureID::SWORD, "assets/items/tools/sword.png");

    ctx.textures.loadTexture(renderer, TextureID::COW, "assets/items/animals/cow.png");
    ctx.textures.loadTexture(renderer, TextureID::CHICKEN, "assets/items/animals/chicken.png");

    ctx.textures.loadTexture(renderer, TextureID::STRAWBERRY_SEEDS,
                             "assets/items/seeds/strawberry_seeds.png");
    ctx.textures.loadTexture(renderer, TextureID::SPRING_ONION_SEEDS,
                             "assets/items/seeds/spring_onion_seeds.png");
    ctx.textures.loadTexture(renderer, TextureID::POTATO_SEEDS,
                             "assets/items/seeds/potato_seeds.png");
    ctx.textures.loadTexture(renderer, TextureID::PUMPKIN_SEEDS,
                             "assets/items/seeds/pumpkin_seeds.png");

    ctx.textures.loadTexture(renderer, TextureID::CHEST, "assets/items/furniture/chest.png");
    ctx.textures.loadTexture(renderer, TextureID::CHAIR, "assets/items/furniture/chair.png");
    ctx.textures.loadTexture(renderer, TextureID::TABLE, "assets/items/furniture/table.png");

    ctx.textures.loadTexture(renderer, TextureID::FARM_LAND, "assets/tiles/farmland.png");

    if (TTF_Init() == -1) {
        throw std::runtime_error("TTF_Init: " + std::string(TTF_GetError()));
    }

    ctx.texts.loadFont(FontID::BODY, "assets/fonts/geist_pixel.ttf", 35);
    ctx.texts.loadFont(FontID::SLOT, "assets/fonts/fira_code_bold.ttf", 23);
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
