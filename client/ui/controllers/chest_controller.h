#ifndef CHEST_CONTROLLER_H
#define CHEST_CONTROLLER_H

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "../../../common/parseable.h"
#include "../../../common/responses/chest_content_response.h"
#include "../hud/chest_view.h"

class ChestController {
private:
    ChestView& view;
    const std::string& username;
    std::function<bool(std::shared_ptr<IParseable>)> send_request;
    std::function<void()> on_open;
    std::function<void()> on_close;

    bool is_open = false;

public:
    ChestController(ChestView& view, const std::string& username,
                    std::function<bool(std::shared_ptr<IParseable>)> send_request,
                    std::function<void()> on_open, std::function<void()> on_close);

    void handleContent(const ChestContentResponse& response);

    void takeFromChest(uint8_t chest_index);

    void putInChest(uint8_t hotbar_slot);

    void close();
};

#endif
