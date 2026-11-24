#include "chest_controller.h"

#include <array>
#include <cstddef>
#include <utility>

#include "../../../common/requests/chest_close_request.h"
#include "../../../common/requests/chest_put_request.h"
#include "../../../common/requests/chest_take_request.h"
#include "../../../common/types_temp.h"
#include "../../network/inventory_dto.h"

ChestController::ChestController(ChestView& view, const std::string& username,
                                 std::function<bool(std::shared_ptr<IParseable>)> send_request,
                                 std::function<void()> on_open, std::function<void()> on_close):
        view(view),
        username(username),
        send_request(std::move(send_request)),
        on_open(std::move(on_open)),
        on_close(std::move(on_close)) {}

void ChestController::handleContent(const ChestContentResponse& response) {
    std::array<SlotDTO, CHEST_SLOTS> content{};
    for (std::size_t i = 0; i < CHEST_SLOTS; ++i) {
        const item_t& item = response.items[i];
        if (!item.quantity.has_value())
            continue;
        content[i].type = item.type;
        content[i].quality = item.quality;
        content[i].quantity = *item.quantity;
    }
    view.updateSlots(content);

    if (!is_open) {
        is_open = true;
        view.setVisible(true);
        on_open();
    }
}

void ChestController::takeFromChest(uint8_t chest_index) {
    if (!is_open)
        return;
    send_request(std::make_shared<ChestTakeRequest>(username, chest_index));
}

void ChestController::putInChest(uint8_t hotbar_slot) {
    if (!is_open)
        return;
    send_request(std::make_shared<ChestPutRequest>(username, hotbar_slot));
}

void ChestController::close() {
    if (!is_open)
        return;

    is_open = false;
    view.setVisible(false);

    send_request(std::make_shared<ChestCloseRequest>(username));
    on_close();
}
