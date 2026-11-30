#include "text_manager.h"

#include <string>

#include "common/paths.h"

void TextManager::loadFont(FontID id, const std::string& path, int size) {
    fonts.try_emplace(id, paths::data(path), size);
}

SDL2pp::Texture& TextManager::getText(SDL2pp::Renderer& renderer, FontID id,
                                      const SDL2pp::Color& color, const std::string& text) {
    const std::string key = toKey(id, color, text);

    auto it = cache.find(key);

    if (it == cache.end()) {
        SDL2pp::Surface surface = fonts.at(id).RenderText_Blended(text, color);
        auto result = cache.try_emplace(key, SDL2pp::Texture(renderer, surface));
        it = result.first;
    }
    return it->second;
}

std::string TextManager::toKey(FontID id, const SDL2pp::Color& color, const std::string& text) {
    return std::to_string(static_cast<int>(id)) + "|" + std::to_string(color.r) + "|" +
           std::to_string(color.g) + "|" + std::to_string(color.b) + "|" + std::to_string(color.a) +
           "|" + text;
}

Dimention TextManager::getTextSize(FontID id, const std::string& text) const {
    auto it = fonts.find(id);
    if (it == fonts.end()) {
        return {0, 0};
    }

    int w, h;
    TTF_SizeUTF8(it->second.Get(), text.c_str(), &w, &h);

    return {w, h};
}

SDL2pp::Surface TextManager::renderLine(FontID id, const SDL2pp::Color& color,
                                        const std::string& text) {
    return fonts.at(id).RenderText_Blended(text, color);
}

SDL2pp::Surface TextManager::renderWrapped(FontID id, const SDL2pp::Color& color,
                                           const std::string& text, int max_width) {
    SDL_Surface* surface = TTF_RenderText_Blended_Wrapped(fonts.at(id).Get(), text.c_str(), color,
                                                          static_cast<Uint32>(max_width));

    return SDL2pp::Surface(surface);
}
