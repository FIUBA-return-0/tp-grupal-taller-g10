#include "shop_controller.h"

#include <utility>

#include "../../../common/libs/queue.h"
#include "../../../common/requests/buy_item_request.h"
#include "../../../common/requests/get_catalog_request.h"
#include "../../../common/requests/npc_interact_request.h"
#include "../../../common/requests/sell_item_request.h"

ShopController::ShopController(ShopView& view, const GameState& game_state, const ItemMap& item_map,
                               const std::string& username,
                               std::function<bool(std::shared_ptr<IParseable>)> send_request,
                               std::function<void()> on_open, std::function<void()> on_close):
        view(view),
        game_state(game_state),
        item_map(item_map),
        username(username),
        send_request(std::move(send_request)),
        on_open(std::move(on_open)),
        on_close(std::move(on_close)) {}


std::vector<ShopItemData> ShopController::prepareCatalog(
        const std::unordered_map<ItemType, item_t>& catalog) const {
    std::vector<ShopItemData> items;

    for (const auto& [type, product]: catalog) {
        if (type == ItemType::NONE || !product.sell_price || *product.sell_price == 0)
            continue;

        const auto sprite = item_map.getSprite(type, product.quality);
        if (!sprite)
            continue;

        items.push_back(
                {type, item_map.getName(type), std::to_string(*product.sell_price), *sprite});
    }

    return items;
}

bool ShopController::sendRequest(std::shared_ptr<IParseable> request) {
    try {
        //! call_back que coloca la request en la cola Sender
        return send_request(std::move(request));
    } catch (const ClosedQueue&) {
        return false;
    }
}

void ShopController::requestInteraction(NPCType npc) {
    requested_npc.reset();

    auto request = std::make_shared<NPCInteractRequest>(username, npc);
    if (sendRequest(std::move(request)))
        requested_npc = npc;
}

void ShopController::handleInteraction(const NPCInteractResponse& response) {
    if (!requested_npc || *requested_npc != response.npc)
        return;

    requested_npc.reset();

    if (response.commands.contains("consultar-catalogo"))
        open(response.npc);
}

void ShopController::open(NPCType npc) {
    active_npc = npc;
    npc_catalog.clear();

    view.showLoading(npc_map.getPortrait(npc));
    view.setVisible(true);
    //! call_back para avisarle a la game screen que la tienda se abrio (foco a la tienda)
    on_open();

    auto request = std::make_shared<GetCatalogRequest>(username, npc);
    if (!sendRequest(std::move(request)))
        view.showMessage("Unable to request catalog");
}

void ShopController::handleCatalog(const GetCatalogResponse& response) {
    if (!active_npc || *active_npc != response.npc)
        return;

    npc_catalog = response.catalog;

    const auto products = prepareCatalog(npc_catalog);
    view.setCatalog(products);
    view.showMessage("Click to buy or right-click in hotbar to sell.");
}

void ShopController::handleStatus(const StatusResponse& response) {
    if (!active_npc)
        return;

    view.showMessage(response.getMessage());
}

void ShopController::buy(ItemType item) {
    if (!active_npc)
        return;

    auto request = std::make_shared<BuyItemRequest>(username, *active_npc, item, 1);
    if (!sendRequest(std::move(request)))
        view.showMessage("Unable to buy item");
}

void ShopController::sellSlot(uint8_t slot) {
    const auto& hotbar = game_state.getHotbar();

    if (!active_npc || npc_catalog.empty() || slot >= hotbar.size())
        return;

    const auto& item = hotbar[slot];
    if (item.type == ItemType::NONE || item.quantity.value_or(0) == 0)
        return;

    const auto product = npc_catalog.find(item.type);

    if (product == npc_catalog.end() || product->second.buy_price.value_or(0) == 0) {
        view.showMessage("This NPC does not buy this item");
        return;
    }

    if (!sendRequest(std::make_shared<SellItemRequest>(username, *active_npc, slot, item.type, 1)))
        view.showMessage("Unable to sell item");
}

void ShopController::close() {
    const bool was_visible = view.isVisible();

    requested_npc.reset();
    active_npc.reset();
    npc_catalog.clear();
    view.setVisible(false);

    if (was_visible)
        on_close();
}
