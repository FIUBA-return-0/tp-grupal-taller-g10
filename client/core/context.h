#ifndef CONTEXT_H
#define CONTEXT_H

#include "../render/text_manager.h"
#include "../render/texture_manager.h"


class Context {
public:
    TextureManager textures;
    TextManager texts;
    bool should_keep_running;
};

#endif
