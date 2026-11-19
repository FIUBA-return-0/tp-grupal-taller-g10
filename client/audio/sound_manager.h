#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <string>
#include <unordered_map>

#include <SDL2pp/Chunk.hh>
#include <SDL2pp/Mixer.hh>

#include "sound_catalog.h"
#include "sound_id.h"

class SoundManager {
private:
    SDL2pp::Mixer& mixer;
    std::unordered_map<SoundID, SDL2pp::Chunk> chunks;

public:
    explicit SoundManager(SDL2pp::Mixer& mixer);

    void loadSound(SoundID id, const std::string& path);
    void play(SoundID id, int loops = 0);
    void loadAllPreloaded();
};

#endif
