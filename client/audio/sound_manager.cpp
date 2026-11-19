#include "sound_manager.h"

SoundManager::SoundManager(SDL2pp::Mixer& mixer): mixer(mixer) {}

void SoundManager::loadSound(SoundID id, const std::string& path) { chunks.try_emplace(id, path); }

void SoundManager::play(SoundID id, int loops) {
    auto it = chunks.find(id);
    if (it == chunks.end())
        return;

    mixer.PlayChannel(-1, it->second, loops);
}

void SoundManager::loadAllPreloaded() {
    for (const auto& s: SOUND_CATALOG) {
        this->loadSound(s.id, s.path);
    }
}
