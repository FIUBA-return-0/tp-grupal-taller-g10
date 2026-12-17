#include "application.h"

namespace FrameTiming {
constexpr uint32_t TARGET_FPS = 60;
constexpr uint32_t MS_PER_SECOND = 1000;
constexpr float MS_PER_SECOND_F = 1000.0f;
constexpr uint32_t FRAME_TARGET_TIME = MS_PER_SECOND / TARGET_FPS;  // ms que dura un frame
}  // namespace FrameTiming

namespace Fonts {
constexpr const char* PATH = "assets/fonts/stardew_valley.otf";
constexpr int TITLE_SIZE = 50;
constexpr int BODY_SIZE = 46;
constexpr int SLOT_SIZE = 26;
constexpr int HUD_SIZE = 40;
constexpr int CHAT_SIZE = 30;
}  // namespace Fonts

namespace Network {
constexpr std::size_t QUEUE_CAPACITY = 256;  // pedidos/respuestas que pueden esperar en la cola
}  // namespace Network

Application::Application():
        sdl(SDL_INIT_VIDEO),
        window("Stardew Valley", UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        ctx([this](std::shared_ptr<IParseable> r) { this->sendRequest(r); },
            [this](auto& u, auto& h, auto& s) { connect(u, h, s); },
            [this]() { return updateConnectionStatus(); },
            [this](ScreenId id) { screen_manager.requestTransition(id); },
            [this] { return this->window.toogleFullScreen(); },
            [this] { return this->window.isFullScreen(); }),
        screen_manager(ctx),
        global_keybindings(ctx),
        responses(nullptr),
        requests(nullptr),
        protocol(std::nullopt),
        server_connector(nullptr) {
    ctx.should_keep_running = true;

    this->loadPreloadedResources();
    this->loadSettings();
    this->setGlobalKeyBindings();

    last_ticks = SDL_GetTicks();
}

void Application::setStartScreen(ScreenId screen_id) {
    screen_manager.requestTransition(screen_id);
}

void Application::run() {
    while (ctx.should_keep_running) {
        const uint32_t frame_start = SDL_GetTicks();

        if (receiver && receiver->wasDisconnected()) {
            this->handleDisconnection();
        }

        screen_manager.update();

        event_pumper.pumpEvents(ctx, screen_manager.getActualScreen(), global_keybindings);

        // tiempo que paso desde el ultimo frame, en segundos
        const float delta_time = (frame_start - last_ticks) / FrameTiming::MS_PER_SECOND_F;
        last_ticks = frame_start;

        window.clear();

        auto asResponseHandler = screen_manager.getActualScreen().asResponseHandler();
        if (asResponseHandler) {
            std::shared_ptr<IParseable> response;
            while (!screen_manager.hasPendingTransition() && responses &&
                   responses->try_pop(response)) {
                const auto parsed_response = dynamic_pointer_cast<const IResponse>(response);
                // si llego algo que no es una respuesta, lo ignoramos en vez de desreferenciar null
                if (parsed_response)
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
        if (frame_time < FrameTiming::FRAME_TARGET_TIME) {
            SDL_Delay(FrameTiming::FRAME_TARGET_TIME - frame_time);
        }
    }

    this->saveSettings();
    this->shutdownNetworkThreads();
}

void Application::saveSettings() {
    if (this->settings_path == "")
        return;

    const auto& volumes = this->ctx.sounds.getVolumes();
    const bool full_screen = this->window.isFullScreen();
    const bool nametags = this->ctx.name_tag_setting;

    std::ofstream f(this->settings_path);
    f << int(volumes.max_sound_effects_volume) << "\n"
      << int(volumes.music_volume) << "\n"
      << full_screen << "\n"
      << nametags << "\n";
}

void Application::loadSettings() {
    char* p = SDL_GetPrefPath("grupo_10", "stardew_valley");

    if (!p) {
        this->settings_path = "client_settings_persistance";
    } else {
        this->settings_path = std::string(p) + "client_settings_persistance";
    }
    SDL_free(p);

    int effects_volume;
    int music_volume;
    bool full_screen;
    bool nametags;

    std::ifstream f(this->settings_path);
    if (!(f >> effects_volume >> music_volume >> full_screen >> nametags))
        return;
    this->ctx.sounds.setMusicVolume(music_volume);
    this->ctx.sounds.setEffectsVolume(effects_volume);

    this->window.setFullScreen(full_screen);

    this->ctx.setNameTagSetting(nametags);
}

void Application::loadPreloadedResources() {
    auto& renderer = this->window.getRenderer();

    ctx.textures.loadAllPreloaded(renderer);
    ctx.sounds.loadAllPreloaded();

    if (TTF_Init() == -1) {
        throw std::runtime_error("TTF_Init: " + std::string(TTF_GetError()));
    }

    ctx.texts.loadFont(FontID::TITLE, Fonts::PATH, Fonts::TITLE_SIZE);
    ctx.texts.loadFont(FontID::BODY, Fonts::PATH, Fonts::BODY_SIZE);
    ctx.texts.loadFont(FontID::SLOT, Fonts::PATH, Fonts::SLOT_SIZE);
    ctx.texts.loadFont(FontID::HUD, Fonts::PATH, Fonts::HUD_SIZE);
    ctx.texts.loadFont(FontID::CHAT, Fonts::PATH, Fonts::CHAT_SIZE);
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

    this->responses = std::make_shared<Queue<std::shared_ptr<IParseable>>>(Network::QUEUE_CAPACITY);
    this->requests = std::make_shared<Queue<std::shared_ptr<IParseable>>>(Network::QUEUE_CAPACITY);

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
        ctx.connection_fail = server_connector->getError();
        server_connector.reset();
        // handleado en loading_screen
    }

    return ConnectionStatus::FAILED;
}

void Application::startNetworkThreads() {
    this->shutting_down = false;

    receiver = std::make_unique<Receiver>(protocol.value(), responses, nullptr);
    sender = std::make_unique<Sender>(protocol.value(), requests);

    receiver->start();
    sender->start();
}

void Application::shutdownNetworkThreads() {
    this->ctx.connection_status = ConnectionStatus::IDLE;

    if (server_connector) {
        server_connector->stop();
        server_connector->join();
        server_connector.reset();
    }

    if (requests) {
        try {
            requests->close();
        } catch (const std::exception&) {
            // ya estaba cerrada
        }
    }
    if (responses) {
        try {
            responses->close();
        } catch (const std::exception&) {
            // ya estaba cerrada
        }
    }

    if (receiver)
        receiver->stop();
    if (sender)
        sender->stop();

    if (protocol) {
        try {
            protocol->shutdown();
        } catch (...) {
            // ya se cerro, no hay nada que hacer
        }
    }

    if (receiver)
        receiver->join();
    if (sender)
        sender->join();

    receiver.reset();
    sender.reset();
    protocol.reset();
    requests.reset();
    responses.reset();
}

void Application::handleDisconnection() {
    this->shutdownNetworkThreads();
    this->ctx.navigate(ScreenId::SERVER_CLOSED);
}

void Application::sendRequest(std::shared_ptr<IParseable> r) {
    if (this->shutting_down)
        return;

    if (!this->requests)
        return;

    if (!this->requests->try_push(std::move(r))) {
        this->shutting_down = true;
        this->shutdownNetworkThreads();
        this->ctx.navigate(ScreenId::QUEUE_CLOSED);
    }
}
