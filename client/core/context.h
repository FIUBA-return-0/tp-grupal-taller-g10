#ifndef CONTEXT_H
#define CONTEXT_H

#include "../render/texture_manager.h"

class Context {
public:
    TextureManager textures;
    bool should_keep_running;
};

#endif
