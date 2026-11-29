#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

#include <SDL2pp/Chunk.hh>
#include <SDL2pp/Exception.hh>
#include <SDL2pp/Mixer.hh>
#include <SDL2pp/Music.hh>

#include "music_catalog.h"
#include "music_id.h"
#include "sound_catalog.h"
#include "sound_id.h"

class SoundManager {
private:
    SDL2pp::Mixer& mixer;
    std::unordered_map<SoundID, SDL2pp::Chunk> chunks;
    std::unordered_map<MusicID, SDL2pp::Music> musics;

    std::vector<MusicID> playlist;
    size_t playlist_index = 0;

    void startTrack(MusicID id);

public:
    explicit SoundManager(SDL2pp::Mixer& mixer);

    void loadSound(SoundID id, const std::string& path);
    void play(SoundID id, int loops = 0);

    void playAtVolume(SoundID id, float volume);
    void loadAllPreloaded();

    void playPlaylist(const std::vector<MusicID>& tracks, int volume);

    void playNextTrack();

    bool isMusicPlaying() const;
};

#endif
