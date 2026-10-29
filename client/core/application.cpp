#include "application.h"

#include "../../common/opcodes.h"
#include "../../common/requests/create_request.h"
#include "../../common/requests/join_request.h"
#include "../../common/responses/move_response.h"
#include "../../common/utils/response_parser.h"

Application::Application(const std::string& username, bool create_party,
                         const std::string& hostname, const std::string& servname):
        sdl(SDL_INIT_VIDEO),
        window("Stardew Valley", 500, 500),
        game_state(username),
        protocol(Socket(hostname.c_str(), servname.c_str()), ResponseParser::fromProtocol),
        responses(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        requests(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        receiver(protocol, responses, nullptr),
        sender(protocol, requests) {
    auto& renderer = this->window.getRenderer();

    sprites.load(renderer, TextureID::PLAYER_INMOBILE, "assets/player_INMOBILE.png", 28, 56, 1);
    sprites.load(renderer, TextureID::PLAYER_DOWN, "assets/player_DOWN.png", 32, 56, 4);
    sprites.load(renderer, TextureID::PLAYER_UP, "assets/player_UP.png", 28, 56, 4);
    sprites.load(renderer, TextureID::PLAYER_LEFT, "assets/player_LEFT.png", 30, 56, 4);
    sprites.load(renderer, TextureID::PLAYER_RIGHT, "assets/player_RIGHT.png", 30, 54, 4);

    player_views.emplace(username,
                         PlayerView(username, TextureID::PLAYER_INMOBILE, {username, 1, 1}));
    last_ticks = SDL_GetTicks();

    receiver.start();
    sender.start();

    // TODO harcodeado
    if (create_party) {
        std::cout << "create" << std::endl;
        requests->push(std::make_shared<CreateRequest>(CreateRequest{"hola", username}));
    } else {
        requests->push(std::make_shared<JoinRequest>(JoinRequest{"hola", username}));
    }
}

void Application::updateViews() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);

        if (it == player_views.end()) {
            player_views.emplace(id,
                                 PlayerView(id, TextureID::PLAYER_INMOBILE, {id, dto.x, dto.y}));
        } else {
            it->second.updateFromDTO(dto);
        }
    }
}
// cppcheck-suppress shadowMember
void Application::handleResponse(GameState& game_state, const IParseable& response) {
    int opcode = response.getOpcode();

    if (opcode == Opcode::MOVE) {
        auto move = dynamic_cast<const MoveResponse*>(&response);
        constexpr int CELL_SIZE = 50;
        const PlayerDTO dto{move->getUsername(), static_cast<uint16_t>(move->posX() * CELL_SIZE),
                            static_cast<uint16_t>(move->posY() * CELL_SIZE)};

        game_state.updatePlayer(dto);
    }
}

void Application::run() {
    const uint8_t TARGET_FPS = 120;
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;
    auto main_menu = std::make_unique<MainMenu>();

    while (event_pumper.shouldKeepRunning()) {
        const uint32_t frame_start = SDL_GetTicks();

        event_pumper.pumpEvents(*main_menu);

        // tiempo que paso desde el ultimo frame, en segundos
        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        std::shared_ptr<IParseable> response;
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
