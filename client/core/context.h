#ifndef CONTEXT_H
#define CONTEXT_H

#include <memory>

#include "../../common/libs/queue.h"
#include "../../common/utils/response_parser.h"
#include "../render/text_manager.h"
#include "../render/texture_manager.h"

class Context {
public:
    TextureManager textures;
    TextManager texts;
    bool should_keep_running;

    std::shared_ptr<Queue<std::shared_ptr<IParseable>>>& requests;

    explicit Context(std::shared_ptr<Queue<std::shared_ptr<IParseable>>>& requests):
            requests(requests) {}
};

#endif
