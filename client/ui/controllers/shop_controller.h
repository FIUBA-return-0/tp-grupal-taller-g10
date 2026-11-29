#ifndef SHOP_CONTROLLER_H
#define SHOP_CONTROLLER_H

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "../../../common/parseable.h"
#include "../../../common/responses/get_catalog_response.h"
#include "../../../common/responses/npc_interact_response.h"
#include "../../../common/responses/status_response.h"
#include "../../../common/types_temp.h"
#include "../../render/sprite_maps/item_map.h"
#include "../../render/sprite_maps/npcs_map.h"
#include "../../state/game_state.h"
#include "../hud/shop_item_data.h"
#include "../hud/shop_view.h"

class ShopController {
private:
    ShopView& view;
    const GameState& game_state;
    const ItemMap& item_map;
    NPCsMap npc_map;
    const std::string& username;

    std::function<bool(std::shared_ptr<IParseable>)> send_request;
    std::function<void()> on_open;
    std::function<void()> on_close;

    std::optional<NPCType> requested_npc;
    std::optional<NPCType> active_npc;
    std::unordered_map<ItemType, item_t> npc_catalog;

    std::vector<ShopItemData> prepareCatalog(
            const std::unordered_map<ItemType, item_t>& catalog) const;

    std::vector<ShopItemData> prepareSellCatalog(
            const std::unordered_map<ItemType, item_t>& catalog) const;

    std::optional<uint8_t> findSlotWith(ItemType item) const;

    bool sendRequest(std::shared_ptr<IParseable> request);

    void open(NPCType npc);

public:
    ShopController(ShopView& view, const GameState& game_state, const ItemMap& item_map,
                   const std::string& username,
                   std::function<bool(std::shared_ptr<IParseable>)> send_request,
                   std::function<void()> on_open, std::function<void()> on_close);

    void requestInteraction(NPCType npc);

    void handleInteraction(const NPCInteractResponse& response);

    void handleCatalog(const GetCatalogResponse& response);

    void handleStatus(const StatusResponse& response);

    void buy(ItemType item);

    void sell(ItemType item);

    void update();

    void close();
};

#endif
