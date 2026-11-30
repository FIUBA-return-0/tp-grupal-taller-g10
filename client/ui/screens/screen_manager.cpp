#include "screen_manager.h"

ScreenManager::ScreenManager(Context& ctx): ctx(ctx) {}

std::unique_ptr<Screen> ScreenManager::create(ScreenId id) {
    switch (id) {
        case ScreenId::CONNECTION_SCREEN:
            return std::make_unique<ConnectionScreen>(ctx);
        case ScreenId::SERVER_CLOSED:
            return std::make_unique<ServerErrorScreen>(
                    ctx, "Connection lost: could not reach the server.", true);
        case ScreenId::QUEUE_CLOSED:
            return std::make_unique<ServerErrorScreen>(
                    ctx,
                    "Connection closed: the server was too busy to keep up with your messages.",
                    true);
        case ScreenId::PARTY_KICKED:
            return std::make_unique<ServerErrorScreen>(
                    ctx, "Kicked from the game: your message queue was full.", false);
        case ScreenId::PARTY_FULL:
            return std::make_unique<ServerErrorScreen>(
                    ctx, "Couldn't join: the game is already full.", false);
        case ScreenId::LOADING_SCREEN:
            return std::make_unique<LoadingScreen>(ctx);
        case ScreenId::MAIN_MENU:
            return std::make_unique<MainMenu>(ctx);
        case ScreenId::CREATE_CUSTOMIZATION_SCREEN:
            return std::make_unique<CustomizationScreen>(ctx, true);
        case ScreenId::ASK_FARM_CODE_SCREEN:
            return std::make_unique<AskFarmCodeScreen>(ctx);
        case ScreenId::JOIN_CUSTOMIZATION_SCREEN:
            return std::make_unique<CustomizationScreen>(ctx, false);
        case ScreenId::GAME_SCREEN:
            return std::make_unique<GameScreen>(ctx);
    }
    throw std::runtime_error("ScreenId desconocido");
}

void ScreenManager::requestTransition(ScreenId target_screen) {
    this->pending_transition = target_screen;
}

bool ScreenManager::hasPendingTransition() const { return pending_transition.has_value(); }

void ScreenManager::update() {
    if (!pending_transition)
        return;

    const ScreenId target = *pending_transition;
    pending_transition.reset();
    this->actual_screen = create(target);
}

Screen& ScreenManager::getActualScreen() { return *(this->actual_screen); }
