#include "application.h"

#include "../../common/opcodes.h"
#include "../../common/requests/create_request.h"
#include "../../common/requests/join_request.h"
#include "../../common/requests/move_request.h"
#include "../../common/responses/move_response.h"
#include "../../common/responses/player_status_response.h"
#include "../../common/utils/response_parser.h"

namespace {
class GameScreen: public Screen {
public:
    explicit GameScreen(Context& ctx): Screen(ctx) {}
};
}  // namespace

Application::Application(const std::string& username, bool create_party,
                         const std::string& hostname, const std::string& servname):
        sdl(SDL_INIT_VIDEO),
        window("Stardew Valley", 800, 600),
        game_state(username),
        protocol(Socket(hostname.c_str(), servname.c_str()), ResponseParser::fromProtocol),
        responses(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        requests(std::make_shared<Queue<std::shared_ptr<IParseable>>>()),
        receiver(protocol, responses, nullptr),
        sender(protocol, requests) {
    ctx.should_keep_running = true;

    auto& renderer = this->window.getRenderer();

    ctx.textures.load(renderer, TextureID::PLAYER_STATIC, "assets/player_INMOBILE.png");
    ctx.textures.load(renderer, TextureID::PLAYER_DOWN, "assets/player_DOWN.png", 32, 56, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_UP, "assets/player_UP.png", 28, 56, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_LEFT, "assets/player_LEFT.png", 30, 56, 4);
    ctx.textures.load(renderer, TextureID::PLAYER_RIGHT, "assets/player_RIGHT.png", 30, 54, 4);

    ctx.textures.load(renderer, TextureID::MENU_BACKGROUND, "assets/main_menu.png");
    ctx.textures.load(renderer, TextureID::INPUT_BOX, "assets/input_box.png");
    ctx.textures.load(renderer, TextureID::BUTTON_NEW, "assets/button_new.png");
    ctx.textures.load(renderer, TextureID::BUTTON_LOAD, "assets/button_load.png");
    ctx.textures.load(renderer, TextureID::BUTTON_COOP, "assets/button_coop.png");
    ctx.textures.load(renderer, TextureID::BUTTON_EXIT, "assets/button_exit.png");


    player_views.emplace(username,
                         PlayerView(username, TextureID::PLAYER_STATIC, {username, 1, 1}));
    last_ticks = SDL_GetTicks();

    receiver.start();
    sender.start();

    // TODO harcodeado
    if (!create_party) {
        // join: entra directo a la partida, sin pasar por el menú
        requests->push(std::make_shared<JoinRequest>("hola", username));
        in_game = true;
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

void Application::createParty() {
    if (in_game) {
        return;
    }
    requests->push(std::make_shared<CreateRequest>("hola", game_state.my_username));
    in_game = true;
}

// cppcheck-suppress shadowMember
void Application::handleResponse(GameState& game_state, const IParseable& response) {
    if (const auto* status = dynamic_cast<const PlayerStatusResponse*>(&response)) {
        game_state.updateStatus(status->getUsername(), status->getHP(), status->getEnergy());
        return;
    }
    if (const auto* move = dynamic_cast<const MoveResponse*>(&response)) {
        constexpr int CELL_SIZE = 50;
        const PlayerDTO dto{move->getUsername(), static_cast<uint16_t>(move->posX() * CELL_SIZE),
                            static_cast<uint16_t>(move->posY() * CELL_SIZE)};
        game_state.updatePlayer(dto);
    }
}

void Application::run() {
    const uint8_t TARGET_FPS = 120;
    const uint32_t FRAME_TARGET_TIME = 1000 / TARGET_FPS;
    constexpr uint32_t MOVE_COOLDOWN_MS = 150;
    uint32_t last_move_ticks = 0;

    auto main_menu = std::make_unique<MainMenu>(ctx, [this]() { createParty(); });
    GameScreen game_screen(ctx);

    while (ctx.should_keep_running) {
        const uint32_t frame_start = SDL_GetTicks();

        // el menú no se destruye al entrar al juego: su botón está ejecutando este callback
        Screen* screen = in_game ? static_cast<Screen*>(&game_screen) : main_menu.get();
        event_pumper.pumpEvents(ctx, *screen);

        if (in_game && frame_start - last_move_ticks >= MOVE_COOLDOWN_MS) {
            int16_t dx = 0;
            int16_t dy = 0;
            if (event_pumper.isPressed(SDL_SCANCODE_W) || event_pumper.isPressed(SDL_SCANCODE_UP)) {
                dy = -1;
            } else if (event_pumper.isPressed(SDL_SCANCODE_S) ||
                       event_pumper.isPressed(SDL_SCANCODE_DOWN)) {
                dy = 1;
            } else if (event_pumper.isPressed(SDL_SCANCODE_A) ||
                       event_pumper.isPressed(SDL_SCANCODE_LEFT)) {
                dx = -1;
            } else if (event_pumper.isPressed(SDL_SCANCODE_D) ||
                       event_pumper.isPressed(SDL_SCANCODE_RIGHT)) {
                dx = 1;
            }

            if (dx != 0 || dy != 0) {
                requests->try_push(std::make_shared<MoveRequest>(game_state.my_username, dx, dy));
                last_move_ticks = frame_start;
            }
        }

        // tiempo que paso desde el ultimo frame, en segundos
        float delta_time = (frame_start - last_ticks) / 1000.0f;
        last_ticks = frame_start;

        std::shared_ptr<IParseable> response;
        while (responses->try_pop(response)) {
            handleResponse(game_state, *response);
        }

        updateViews();

        window.clear();

        if (in_game) {
            const auto& players = game_state.getPlayers();
            for (auto& [id, view]: player_views) {
                view.update(delta_time, ctx.textures);
                view.render(window.getRenderer(), ctx.textures);
                if (const auto it = players.find(id); it != players.end()) {
                    view.renderStatusBar(window.getRenderer(), ctx.textures, it->second.hp,
                                         it->second.energy);
                }
            }
        } else {
            main_menu->draw(window.getRenderer());
        }

        window.present();

        // el frame termino antes de lo esperado, delay para la diferencia
        const uint32_t frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_TARGET_TIME) {
            SDL_Delay(FRAME_TARGET_TIME - frame_time);
        }
    }
}
