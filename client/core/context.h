#ifndef CONTEXT_H
#define CONTEXT_H

#include <memory>
#include <string>

#include "../../common/libs/queue.h"
#include "../../common/parseable.h"
#include "../../common/utils/response_parser.h"
#include "../render/item_texture_map.h"
#include "../render/text_manager.h"
#include "../render/texture_manager.h"
#include "../ui/screens/screen_id.h"

class Context {
public:
    TextureManager textures;
    TextManager texts;
    ItemTextureMap item_textures;
    bool should_keep_running;
    std::string my_username;

    std::function<bool(std::shared_ptr<IParseable>)> send;  // no bloqueante
    std::function<void(const std::string&, const std::string&, const std::string&)> connect;
    std::function<void(ScreenId)> navigate;

    Context(std::function<bool(std::shared_ptr<IParseable>)> send,
            std::function<void(const std::string&, const std::string&, const std::string&)> connect,
            std::function<void(ScreenId)> navigate):
            send(send), connect(connect), navigate(navigate) {
        should_keep_running = true;
    }
};

#endif
