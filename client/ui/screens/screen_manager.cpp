#include "screen_manager.h"

ScreenManager::ScreenManager(Context& ctx): ctx(ctx) {}

std::unique_ptr<Screen> ScreenManager::create(ScreenId id) {
    switch (id) {
        case ScreenId::CONNECTION_SCREEN:
            return std::make_unique<ConnectionScreen>(ctx);
        case ScreenId::LOADING_SCREEN:
            return std::make_unique<LoadingScreen>(ctx);
        case ScreenId::MAIN_MENU:
            return std::make_unique<MainMenu>(ctx);
        case ScreenId::CONFIG_NEW_GAME_SCREEN:
            return std::make_unique<ConfigNewGameScreen>(ctx);
        case ScreenId::PARTY_JOIN_SCREEN:
            return std::make_unique<PartyJoinScreen>(ctx);
        case ScreenId::GAME_SCREEN:
            return std::make_unique<GameScreen>(ctx);
    }
    throw std::runtime_error("ScreenId desconocido");
}

void ScreenManager::requestTransition(ScreenId target_screen) {
    this->pending_transition = target_screen;
}

void ScreenManager::update() {
    if (!pending_transition)
        return;

    this->actual_screen = create(*pending_transition);
    pending_transition.reset();
}

Screen& ScreenManager::getActualScreen() { return *(this->actual_screen); }
