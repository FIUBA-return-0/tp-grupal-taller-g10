#include "screen_manager.h"

ScreenManager::ScreenManager(Context& ctx): ctx(ctx) {}

std::unique_ptr<Screen> ScreenManager::create(ScreenId id) {
    switch (id) {
        case ScreenId::CONNECTION_SCREEN:
            return std::make_unique<ConnectionScreen>(ctx);
        case ScreenId::SERVER_CLOSED:
            return std::make_unique<ServerClosedScreen>(ctx);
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

    this->actual_screen = create(*pending_transition);
    pending_transition.reset();
}

Screen& ScreenManager::getActualScreen() { return *(this->actual_screen); }
