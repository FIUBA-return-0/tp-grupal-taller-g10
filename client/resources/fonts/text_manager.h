#ifndef TEXT_MANAGER_H
#define TEXT_MANAGER_H

#include <string>
#include <unordered_map>

#include <SDL2/SDL_ttf.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../ui/dimention.h"

#include "text_style.h"

class TextManager {

private:
    std::unordered_map<FontID, SDL2pp::Font> fonts;
    std::unordered_map<std::string, SDL2pp::Texture> cache;

    static std::string toKey(FontID id, const SDL2pp::Color& color, const std::string& text);

public:
    TextManager(const TextManager&) = delete;
    TextManager& operator=(const TextManager&) = delete;

    TextManager() = default;

    void loadFont(FontID id, const std::string& path, int size);

    SDL2pp::Texture& getText(SDL2pp::Renderer& renderer, FontID id, const SDL2pp::Color& color,
                             const std::string& text);

    Dimention getTextSize(FontID id, const std::string& text) const;

    SDL2pp::Surface renderLine(FontID id, const SDL2pp::Color& color, const std::string& text);

    SDL2pp::Surface renderWrapped(FontID id, const SDL2pp::Color& color, const std::string& text,
                                  int max_width);
};

#endif
