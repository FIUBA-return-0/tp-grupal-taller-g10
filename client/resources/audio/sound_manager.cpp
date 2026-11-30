#include "sound_manager.h"

#include "common/paths.h"

namespace Volume {
constexpr int MIN_PERCENT = 0;
constexpr int MAX_PERCENT = 100;
constexpr uint8_t DEFAULT_EFFECTS = 100;
constexpr uint8_t DEFAULT_MUSIC = 70;
}  // namespace Volume

SoundManager::SoundManager(SDL2pp::Mixer& mixer):
        mixer(mixer), current_setting({Volume::DEFAULT_EFFECTS, Volume::DEFAULT_MUSIC}) {}

void SoundManager::loadSound(SoundID id, const std::string& path) {
    auto [it, inserted] = chunks.try_emplace(id, paths::data(path));
    it->second.SetVolume(toMixerVolume(current_setting.max_sound_effects_volume));
}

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

void SoundManager::playPlaylist(const std::vector<MusicID>& tracks) {
    mixer.SetMusicVolume(current_setting.music_volume);

    if (tracks.empty() || tracks == playlist)
        return;

    playlist = tracks;
    playlist_index = 0;
    startTrack(playlist.at(playlist_index));
}

void SoundManager::playNextTrack() {
    playlist_index = (playlist_index + 1) % playlist.size();
    startTrack(playlist.at(playlist_index));
}

bool SoundManager::isMusicPlaying() const { return mixer.IsMusicPlaying(); }

void SoundManager::startTrack(MusicID id) {
    auto it = musics.find(id);
    if (it == musics.end())
        return;

    try {
        mixer.PlayMusic(it->second, 1);
    } catch (const SDL2pp::Exception&) {}
}

void SoundManager::loadAllPreloaded() {
    for (const auto& s: SOUND_CATALOG) {
        this->loadSound(s.id, s.path);
    }

    for (const auto& m: MUSIC_CATALOG) {
        musics.try_emplace(m.id, paths::data(m.path));
    }
}

uint8_t SoundManager::setMusicVolume(int percent) {
    current_setting.music_volume = std::clamp(percent, Volume::MIN_PERCENT, Volume::MAX_PERCENT);
    mixer.SetMusicVolume(toMixerVolume(current_setting.music_volume));

    return this->current_setting.music_volume;
}

uint8_t SoundManager::setEffectsVolume(int percent) {
    current_setting.max_sound_effects_volume =
            std::clamp(percent, Volume::MIN_PERCENT, Volume::MAX_PERCENT);
    const int v = toMixerVolume(current_setting.max_sound_effects_volume);
    for (auto& [id, chunk]: chunks) chunk.SetVolume(v);

    return this->current_setting.max_sound_effects_volume;
}

SettedVolumes SoundManager::getVolumes() const { return current_setting; }

// SDL_mixer usa volumes de 0 a MIX_MAX_VOLUME (128); nosotros guardamos porcentajes
int SoundManager::toMixerVolume(int percent) {
    return percent * MIX_MAX_VOLUME / Volume::MAX_PERCENT;
}
