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

std::vector<ShopItemData> ShopController::prepareSellCatalog(
        const std::unordered_map<ItemType, item_t>& catalog) const {
    std::vector<ShopItemData> items;

    for (const auto& [type, product]: catalog) {
        if (type == ItemType::NONE || !product.buy_price || *product.buy_price == 0)
            continue;

        const auto sprite = item_map.getSprite(type, product.quality);
        if (!sprite)
            continue;

        items.push_back(
                {type, item_map.getName(type), std::to_string(*product.buy_price), *sprite});
    }

    return items;
}

std::optional<uint8_t> ShopController::findSlotWith(ItemType item) const {
    const auto& hotbar = game_state.getHotbar();

    for (std::size_t i = 0; i < hotbar.size(); ++i) {
        if (hotbar[i].type == item && hotbar[i].quantity.value_or(1) > 0)
            return static_cast<uint8_t>(i);
    }
    return std::nullopt;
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
    const auto buys = prepareSellCatalog(npc_catalog);

    view.setCatalog(products);
    view.setSellCatalog(buys);
    update();

    if (products.empty())
        view.showMessage("Click an item at the bottom left to sell it.");
    else if (buys.empty())
        view.showMessage("Click an item to buy it.");
    else
        view.showMessage("Click to buy. Click an item at the bottom left to sell.");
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

void ShopController::sell(ItemType item) {
    if (!active_npc || npc_catalog.empty())
        return;

    const auto product = npc_catalog.find(item);
    if (product == npc_catalog.end() || product->second.buy_price.value_or(0) == 0) {
        view.showMessage("This NPC does not buy this item");
        return;
    }

    // Animal sales use the shared farm; the server ignores the inventory slot.
    uint8_t slot = 0;
    if (product->second.category == ItemCategory::Animal) {
        if (game_state.getFarmAnimalCount(item) == 0) {
            view.showMessage("There are no animals of this type in the farm");
            return;
        }
    } else {
        const auto inventory_slot = findSlotWith(item);
        if (!inventory_slot) {
            view.showMessage("You don't have this item");
            return;
        }
        slot = *inventory_slot;
    }

    if (!sendRequest(std::make_shared<SellItemRequest>(username, *active_npc, slot, item, 1)))
        view.showMessage("Unable to sell item");
}

void ShopController::update() {
    if (!active_npc)
        return;

    std::unordered_set<ItemType> available_items;
    for (const auto& [type, product]: npc_catalog) {
        const bool available = product.category == ItemCategory::Animal ?
                                       game_state.getFarmAnimalCount(type) > 0 :
                                       findSlotWith(type).has_value();
        if (available)
            available_items.insert(type);
    }

    view.updateAvailable(available_items);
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
