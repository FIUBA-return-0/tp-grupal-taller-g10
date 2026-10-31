#ifndef IMAGE_H
#define IMAGE_H

#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"

#include "ui_component.h"

class Image: public UIComponent {
private:
    TextureID texture_id;
    TextureManager& textures;

public:
    Image(int x, int y, int width, int height, TextureID texture_id, TextureManager& textures);

    void setTextureID(TextureID new_texture_id);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
