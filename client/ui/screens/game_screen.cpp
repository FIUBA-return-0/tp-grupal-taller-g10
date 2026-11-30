#include "game_screen.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <utility>

#include "../../../common/libs/queue.h"
#include "../../../common/requests/gift_answer_request.h"
#include "../../../common/requests/leave_bed_request.h"
#include "../../../common/requests/quit_party_request.h"
#include "../../../common/requests/send_message_request.h"
#include "../../input/cheats/commands/all_bundles_cheat.h"
#include "../../input/cheats/commands/bundle_cheat.h"
#include "../../input/cheats/commands/energy_cheat.h"
#include "../../input/cheats/commands/gold_cheat.h"
#include "../../input/cheats/commands/hp_cheat.h"
#include "../../input/commands/callback_command.h"
#include "../../input/commands/key_down_command.h"
#include "../../input/key_action.h"
#include "../../network/inventory_dto.h"
#include "../components/linear_layout.h"
#include "../components/panel.h"
#include "../constants.h"

namespace {
constexpr int BOTTOM_MARGIN = 20;
constexpr int RIGHT_MARGIN = 20;
constexpr int LEFT_MARGIN = 20;
constexpr int TOP_MARGIN = 20;

constexpr int CLOCK_X = UIConstants::SCREEN_WIDTH - ClockView::WIDTH - RIGHT_MARGIN;
constexpr int CLOCK_Y = TOP_MARGIN;

constexpr int SHOP_Y = CLOCK_Y + ClockView::HEIGHT + 24;

constexpr int CHEST_GAP = 12;

constexpr int BAR_WIDTH = 48;
constexpr int BAR_HEIGHT = 228;
constexpr int BAR_GAP = 10;

constexpr int ENERGY_BAR_X = UIConstants::SCREEN_WIDTH - BAR_WIDTH - RIGHT_MARGIN;
constexpr int HEALTH_BAR_X = ENERGY_BAR_X - BAR_WIDTH - BAR_GAP;
constexpr int BARS_Y = UIConstants::SCREEN_HEIGHT - BAR_HEIGHT - BOTTOM_MARGIN;

constexpr uint8_t VOLUMES_STEP = 10;

constexpr const char* SLEEP_MESSAGE = "I'm going to sleep, can you go to sleep too?";
constexpr const char* FAINTED_MESSAGE = "I passed out!";
}  // namespace

GameScreen::GameScreen(Context& ctx):
        Screen(ctx),
        game_state(),
        chat_p(nullptr),
        chat_notice_p(nullptr),
        shop_p(nullptr),
        chest_p(nullptr),
        response_visitor(game_state),
        gift_offer(ctx.textures, ctx.texts, ctx.sounds, ctx.item_map,
                   [this](bool accepted) {
                       this->ctx.send(std::make_shared<GiftAnswerRequest>(this->ctx.my_username,
                                                                          accepted));
                   }),
        response_ui_visitor(
                waiting_quit_response, gift_offer, [this] { returnToMainMenu(); },
                [this] { this->ctx.navigate(ScreenId::PARTY_KICKED); }),
        keybinder(this->ctx),
        movement_input_handler([this](int8_t diff_x, int8_t diff_y) {
            this->ctx.send(std::make_shared<MoveRequest>(this->ctx.my_username, diff_x, diff_y));
        }),
        cheat_binder(this->ctx),
        focus_manager(&keybinder, &keybinder, [this] { this->movement_input_handler.stop(); }),
        world_view(
                ctx.my_username, ctx.my_appearance, game_state, this->ctx.textures, this->ctx.texts,
                this->ctx.sounds, this->catalog, ctx.item_map,
                [this](NPCType npc) { this->interactWithNPC(npc); },
                [this](std::shared_ptr<IParseable> req) { this->ctx.send(req); }, [] {},
                [this] {
                    this->minimap_overlay.tryCreateMinimap(this->game_state.getMinimapPlayers());
                },
                this->ctx.name_tag_setting),
        pause_menu(
                0, 0, ctx.textures, ctx.sounds, ctx.texts, [this] { this->closePauseMenu(); },
                [this] { this->settings_menu_controller.openOverlay(); },
                [this] { this->quitParty(); }),
        health_bar(HEALTH_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, StatusBarType::HEALTH,
                   ctx.textures),
        energy_bar(ENERGY_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, StatusBarType::ENERGY,
                   ctx.textures),
        status_bar_controller(game_state, health_bar, energy_bar),
        clock_view(CLOCK_X, CLOCK_Y, ctx.textures, ctx.texts),
        clock_controller(game_state, clock_view),
        pass_day_overlay(
                0, 0, ctx.textures, ctx.sounds, ctx.texts,
                [this] {
                    this->ctx.send(std::make_shared<SleepRequest>(this->ctx.my_username));
                    this->ctx.send(std::make_shared<SendMessageRequest>(this->ctx.my_username,
                                                                        SLEEP_MESSAGE, ""));
                },
                [this] {
                    this->ctx.send(std::make_shared<LeaveBedRequest>(this->ctx.my_username));
                }),
        pass_day_controller(game_state, pass_day_overlay, focus_manager,
                            [this] {
                                this->ctx.send(std::make_shared<SendMessageRequest>(
                                        this->ctx.my_username, FAINTED_MESSAGE, ""));
                            }),
        view_bundle_button(
                UIConstants::SCREEN_WIDTH / 2 - 250 / 2, UIConstants::SCREEN_HEIGHT - 88 - 20 - 100,
                250, 100, ctx.textures, TextureID::BUTTON_REPAIR,
                [this] { this->bundle_view_controller.hideButtonAndShowBundle(); }, ctx.sounds),
        bundle_view_controller(
                focus_manager, ctx.textures, ctx.texts, ctx.sounds, ctx.item_map, this->bundle_view,
                this->view_bundle_button,
                [this](BundleType type) {
                    this->ctx.send(std::make_shared<DonateRequest>(this->ctx.my_username, type));
                }),
        game_over_overlay(
                0, 0, ctx.textures, ctx.sounds,
                [this] { this->game_over_controller.closeOverlay(); },
                [this] { this->quitParty(); }),
        game_over_controller(game_state, game_over_overlay, focus_manager),
        minimap_overlay(0, 0, ctx.textures, ctx.texts, ctx.sounds, world_view.getMaps(),
                        [this] { this->minimap_controller.closeOverlay(); }),
        minimap_controller(game_state, minimap_overlay, focus_manager),
        settings_menu(
                0, 0, ctx.textures, ctx.sounds, ctx.texts,
                [this] { this->settings_menu_controller.closeOverlay(); },
                [this] {
                    const int v = this->ctx.sounds.getVolumes().music_volume;
                    return this->ctx.sounds.setMusicVolume(v - VOLUMES_STEP);
                },
                [this] {
                    const int v = this->ctx.sounds.getVolumes().music_volume;
                    return this->ctx.sounds.setMusicVolume(v + VOLUMES_STEP);
                },
                [this] {
                    const int v = this->ctx.sounds.getVolumes().max_sound_effects_volume;
                    return this->ctx.sounds.setEffectsVolume(v - VOLUMES_STEP);
                },
                [this] {
                    const int v = this->ctx.sounds.getVolumes().max_sound_effects_volume;
                    return this->ctx.sounds.setEffectsVolume(v + VOLUMES_STEP);
                },
                [this] { return this->ctx.toogle_fullscreen(); },
                [this] {
                    this->ctx.name_tag_setting = !this->ctx.name_tag_setting;
                    return this->ctx.name_tag_setting;
                },
                [this] { return this->ctx.sounds.getVolumes(); },
                [this] { return this->ctx.get_fullscreen_status(); },
                [this] { return this->ctx.name_tag_setting; }),
        settings_menu_controller(settings_menu, focus_manager, &pause_menu, &pause_menu,
                                 &pause_menu) {

    configureControls();
    configureCheats();
    createPanels();

    focus_manager.transitionToDefault();

    this->view_bundle_button.setVisible(false);
    response_ui_visitor.setBundleViewController(this->bundle_view_controller);
    response_ui_visitor.setGameOverController(this->game_over_controller);
}

void GameScreen::configureControls() {
    this->keybinder.registerCommand(SDL_SCANCODE_T, KeyAction::DOWN,
                                    std::make_unique<CallbackCommand>([this] { toggleChat(); }));
    this->keybinder.registerCommand(SDL_SCANCODE_ESCAPE, KeyAction::DOWN,
                                    std::make_unique<CallbackCommand>([this] { openPauseMenu(); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_M, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this] { this->minimap_controller.openOverlay(); }));

    this->keybinder.registerCommand(
            SDL_SCANCODE_1, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(0); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_2, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(1); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_3, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(2); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_4, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(3); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_5, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(4); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_6, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(5); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_7, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(6); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_8, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(7); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_9, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(8); }));
}

void GameScreen::configureCheats() {
    cheat_binder.registerCheat("hp", std::make_unique<HPCheat>());
    cheat_binder.registerCheat("energy", std::make_unique<EnergyCheat>());
    cheat_binder.registerCheat("gold", std::make_unique<GoldCheat>());
    cheat_binder.registerCheat("bundle", std::make_unique<BundleCheat>());
    cheat_binder.registerCheat("bundles", std::make_unique<AllBundlesCheat>());
}

void GameScreen::createPanels() {
    addHotbarPanel();
    addChatPanel();
    addShopPanel();
    addChestPanel();
}

void GameScreen::sendSelectSlotRequest(uint8_t selected_slot) {
    ctx.send(std::make_unique<SelectSlotRequest>(ctx.my_username, selected_slot));
}

bool GameScreen::handleMouseWheel(const SDL_MouseWheelEvent& wheel) {
    if (!focus_manager.isDefaultFocus())
        return false;

    int dir = wheel.y;
    if (wheel.direction == SDL_MOUSEWHEEL_FLIPPED)
        dir = -dir;
    if (dir == 0)
        return false;

    const int step = dir > 0 ? -1 : 1;
    const int current = this->game_state.getSelectedSlot();
    const int next = (current + step + INVENTORY_SLOTS) % INVENTORY_SLOTS;

    this->sendSelectSlotRequest(static_cast<uint8_t>(next));
    return true;
}

void GameScreen::addHotbarPanel() {
    auto hotbar = std::make_unique<InventoryHotbar>(
            0, 0, ctx.textures, ctx.item_map,
            [this](uint8_t slot) { chest_controller->putInChest(slot); });

    auto panel = std::make_unique<LinearLayout>(
            0, UIConstants::SCREEN_HEIGHT - hotbar->getHeight() - BOTTOM_MARGIN,
            UIConstants::SCREEN_WIDTH, hotbar->getHeight(), Axis::ROW, GapMode::EVENLY);

    this->hotbar_p = hotbar.get();
    panel->addComponent(std::move(hotbar));

    this->addPanel(std::move(panel));
}

void GameScreen::addChatPanel() {
    constexpr int CHAT_X = LEFT_MARGIN;
    constexpr int CHAT_Y = UIConstants::SCREEN_HEIGHT - ChatView::HEIGHT - BOTTOM_MARGIN;
    constexpr int NOTICE_WIDTH = 89 * 3;
    constexpr int NOTICE_HEIGHT = 17 * 3;

    auto panel = std::make_unique<Panel>(CHAT_X, CHAT_Y, ChatView::WIDTH, ChatView::HEIGHT);

    auto chat = std::make_unique<ChatView>(
            CHAT_X, CHAT_Y, ctx.textures, ctx.texts,
            [this](const std::string& text) { return chat_controller->sendMessage(text); },
            [this] { this->closeChat(); });

    chat->setVisible(false);
    this->chat_p = chat.get();

    auto notice = std::make_unique<Image>(CHAT_X, CHAT_Y + ChatView::HISTORY_HEIGHT - NOTICE_HEIGHT,
                                          NOTICE_WIDTH, NOTICE_HEIGHT, TextureID::ICON_CHAT,
                                          ctx.textures);
    notice->setVisible(false);
    this->chat_notice_p = notice.get();

    chat_controller = std::make_unique<ChatController>(
            *chat_p, ctx.my_username, ctx.send, [this] { onChatOpened(); },
            [this] { onChatClosed(); },
            [this](const std::string& text) { return cheat_binder.execute(text); },
            [this](bool unread) { chat_notice_p->setVisible(unread); });

    response_ui_visitor.setChatController(*chat_controller);

    panel->addComponent(std::move(chat));
    panel->addComponent(std::move(notice));
    this->addPanel(std::move(panel));
}

void GameScreen::addShopPanel() {
    auto shop = std::make_unique<ShopView>(
            0, 0, ctx.textures, ctx.texts, ctx.sounds,
            [this](ItemType item) { shop_controller->buy(item); },
            [this](ItemType item) { shop_controller->sell(item); }, [this] { closeShop(); });
    shop->setPosition((UIConstants::SCREEN_WIDTH - shop->getWidth()) / 2, SHOP_Y);
    shop_p = shop.get();

    shop_controller = std::make_unique<ShopController>(
            *shop_p, game_state, ctx.item_map, ctx.my_username, ctx.send,
            [this] { onShopOpened(); }, [this] { onShopClosed(); });
    response_ui_visitor.setShopController(*shop_controller);

    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);
    panel->addComponent(std::move(shop));
    addPanel(std::move(panel));
}

void GameScreen::addChestPanel() {
    const int CHEST_X = (UIConstants::SCREEN_WIDTH - ChestView::WIDTH) / 2;
    const int CHEST_Y = UIConstants::SCREEN_HEIGHT - BOTTOM_MARGIN - hotbar_p->getHeight() -
                        CHEST_GAP - ChestView::HEIGHT;

    auto chest = std::make_unique<ChestView>(
            CHEST_X, CHEST_Y, ctx.textures, ctx.item_map, *hotbar_p,
            [this](uint8_t index) { chest_controller->takeFromChest(index); },
            [this] { closeChest(); });

    chest->setVisible(false);
    chest_p = chest.get();

    chest_controller = std::make_unique<ChestController>(
            *chest_p, ctx.my_username, ctx.send, [this] { onChestOpened(); },
            [this] { onChestClosed(); });
    response_ui_visitor.setChestController(*chest_controller);

    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);
    panel->addComponent(std::move(chest));
    addPanel(std::move(panel));
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    this->world_view.draw(renderer);
    Screen::draw(renderer);

    this->clock_view.draw(renderer);
    this->health_bar.draw(renderer);
    this->energy_bar.draw(renderer);

    view_bundle_button.draw(renderer);
    if (bundle_view)
        this->bundle_view->draw(renderer);

    this->minimap_overlay.draw(renderer);

    this->pause_menu.draw(renderer);
    this->settings_menu.draw(renderer);
    this->pass_day_overlay.draw(renderer);
    this->gift_offer.draw(renderer);
    this->game_over_overlay.draw(renderer);
}

void GameScreen::updateHotbar() {
    InventoryDTO dto;

    auto hotbar = this->game_state.getHotbar();
    for (std::size_t i = 0; i < INVENTORY_SLOTS; i++) {
        dto.slots[i].quality = hotbar[i].quality;
        dto.slots[i].type = hotbar[i].type;

        if (hotbar[i].quantity.has_value())
            dto.slots[i].quantity = hotbar[i].quantity.value();
        else
            dto.slots[i].quantity = 1;
    }

    this->hotbar_p->updateSlots(dto, this->game_state.getSelectedSlot());
}

IUpdatable* GameScreen::asUpdatable() { return this; }

void GameScreen::update(float delta_time) {
    this->world_view.update(delta_time);
    gift_offer.update(delta_time);
    this->updateHotbar();
    this->shop_controller->update();

    this->status_bar_controller.updateStatusBar();
    this->clock_controller.updateClock();
    this->pass_day_controller.reconcilePassDayOverlay();
}

IResponseHandler* GameScreen::asResponseHandler() { return this; }

void GameScreen::handleResponse(const IResponse& response) {
    if (const auto* party = dynamic_cast<const PartyResponse*>(&response))
        ctx.party_code = party->getPartyCode();

    response.accept(response_visitor);
    const bool had_gift = gift_offer.isVisible();
    response.accept(response_ui_visitor);
    if (!had_gift && gift_offer.isVisible())
        movement_input_handler.stop();
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    if (waiting_quit_response)
        return true;

    if (gift_offer.handleEvent(event))
        return true;

    if (focus_manager.handleEvent(event))
        return true;

    if (this->view_bundle_button.handleEvent(event))
        return true;

    if (this->world_view.handleEvent(event))
        return true;

    if (event.type == SDL_KEYUP || focus_manager.isDefaultFocus())
        if (this->movement_input_handler.handleEvent(event))
            return true;

    if (event.type == SDL_MOUSEWHEEL && this->handleMouseWheel(event.wheel))
        return true;

    return false;
}

void GameScreen::interactWithNPC(NPCType npc) { shop_controller->requestInteraction(npc); }

void GameScreen::onShopOpened() {
    if (chat_p->isVisible())
        closeChat();

    focus_manager.transitionFocus(shop_p, shop_p);
}

void GameScreen::onShopClosed() { focus_manager.transitionFocus(&keybinder, &keybinder); }

void GameScreen::closeShop() { shop_controller->close(); }

void GameScreen::onChestOpened() {
    movement_input_handler.stop();

    if (chat_p->isVisible())
        closeChat();
    closeShop();

    focus_manager.transitionFocus(chest_p, chest_p);
}

void GameScreen::onChestClosed() { focus_manager.transitionFocus(&keybinder, &keybinder); }

void GameScreen::closeChest() { chest_controller->close(); }

void GameScreen::quitParty() {
    if (waiting_quit_response)
        return;

    ctx.send(std::make_shared<QuitPartyRequest>(ctx.my_username));
    waiting_quit_response = true;
}

void GameScreen::returnToMainMenu() {
    if (chat_p->isVisible())
        closeChat();

    closeShop();
    closeChest();

    ctx.party_name.clear();
    ctx.party_code.clear();
    ctx.my_appearance = {};
    ctx.navigate(ScreenId::MAIN_MENU);
}

void GameScreen::onChatOpened() {
    closeShop();

    this->focus_manager.transitionFocus(chat_p, chat_p);
}

void GameScreen::onChatClosed() { this->focus_manager.transitionFocus(&keybinder, &keybinder); }

void GameScreen::closeChat() { chat_controller->close(); }

void GameScreen::toggleChat() { chat_controller->toggle(); }

void GameScreen::openPauseMenu() {
    this->pause_menu.setPartyCode(ctx.party_code);
    this->pause_menu.setVisible(true);
    this->focus_manager.transitionFocus(&pause_menu, &pause_menu);
}

void GameScreen::closePauseMenu() {
    this->pause_menu.setVisible(false);
    this->focus_manager.transitionFocus(&keybinder, &keybinder);
}
