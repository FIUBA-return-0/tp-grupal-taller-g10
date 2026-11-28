#include "sound_manager.h"

SoundManager::SoundManager(SDL2pp::Mixer& mixer): mixer(mixer) {}

void SoundManager::loadSound(SoundID id, const std::string& path) { chunks.try_emplace(id, path); }

void SoundManager::play(SoundID id, int loops) {
    auto it = chunks.find(id);
    if (it == chunks.end())
        return;

    try {
        const int channel = mixer.PlayChannel(-1, it->second, loops);
        // los canales se reusan -> si antes algo sono bajo, dejamos al max otra vez
        mixer.SetVolume(channel, MIX_MAX_VOLUME);
    } catch (const SDL2pp::Exception&) {}
}

void SoundManager::playAtVolume(SoundID id, float volume) {
    auto it = chunks.find(id);
    if (it == chunks.end())
        return;

    try {
        const int channel = mixer.PlayChannel(-1, it->second, 0);
        mixer.SetVolume(channel, static_cast<int>(volume * MIX_MAX_VOLUME));
    } catch (const SDL2pp::Exception&) {}
}

void SoundManager::playMusic(const std::string& path, int volume) {
    music.emplace(SDL2pp::Music(path));
    mixer.SetMusicVolume(volume);
    mixer.PlayMusic(*music, -1);
}

void SoundManager::loadAllPreloaded() {
    for (const auto& s: SOUND_CATALOG) {
        this->loadSound(s.id, s.path);
    }
}
