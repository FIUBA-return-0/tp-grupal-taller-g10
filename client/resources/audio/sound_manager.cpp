#include "sound_manager.h"

#include "common/paths.h"

SoundManager::SoundManager(SDL2pp::Mixer& mixer): mixer(mixer) {}

void SoundManager::loadSound(SoundID id, const std::string& path) {
    chunks.try_emplace(id, paths::data(path));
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

void SoundManager::playPlaylist(const std::vector<MusicID>& tracks, int volume) {
    mixer.SetMusicVolume(volume);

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
