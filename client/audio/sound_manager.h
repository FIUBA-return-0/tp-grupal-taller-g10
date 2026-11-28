#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <optional>
#include <string>
#include <unordered_map>

#include <SDL2pp/Chunk.hh>
#include <SDL2pp/Exception.hh>
#include <SDL2pp/Mixer.hh>
#include <SDL2pp/Music.hh>

#include "sound_catalog.h"
#include "sound_id.h"

class SoundManager {
private:
    SDL2pp::Mixer& mixer;
    std::unordered_map<SoundID, SDL2pp::Chunk> chunks;
    std::optional<SDL2pp::Music> music;

public:
    explicit SoundManager(SDL2pp::Mixer& mixer);

    void loadSound(SoundID id, const std::string& path);
    void play(SoundID id, int loops = 0);

    // 0 = no se escucha, 1 = lo mas fuerte
    void playAtVolume(SoundID id, float volume);
    void loadAllPreloaded();
    void playMusic(const std::string& path, int volume);
};

#endif
