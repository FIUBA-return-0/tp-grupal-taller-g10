#include "sound_manager.h"

SoundManager::SoundManager(SDL2pp::Mixer& mixer): mixer(mixer) {}

void SoundManager::loadSound(SoundID id, const std::string& path) { chunks.try_emplace(id, path); }

void SoundManager::play(SoundID id, int loops) {
    auto it = chunks.find(id);
    if (it == chunks.end())
        return;

    try {
        const int channel = mixer.PlayChannel(-1, it->second, loops);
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

void SoundManager::playMusic(MusicID id, int volume) {
    mixer.SetMusicVolume(volume);

    if (current_music == id)
        return;

    auto it = musics.find(id);
    if (it == musics.end())
        return;

    try {
        mixer.PlayMusic(it->second, -1);
        current_music = id;
    } catch (const SDL2pp::Exception&) {}
}

void SoundManager::loadAllPreloaded() {
    for (const auto& s: SOUND_CATALOG) {
        this->loadSound(s.id, s.path);
    }

    for (const auto& m: MUSIC_CATALOG) {
        musics.try_emplace(m.id, m.path);
    }
}
