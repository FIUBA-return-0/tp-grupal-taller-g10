#ifndef CONTEXT_H
#define CONTEXT_H

#include <memory>
#include <string>

#include "../../common/character_appearance.h"
#include "../../common/libs/queue.h"
#include "../../common/parseable.h"
#include "../../common/utils/response_parser.h"
#include "../network/connection_fails_catalog.h"
#include "../network/connection_status.h"
#include "../render/sprite_maps/item_map.h"
#include "../resources/audio/sound_id.h"
#include "../resources/audio/sound_manager.h"
#include "../resources/fonts/text_manager.h"
#include "../resources/graphics/texture_manager.h"
#include "../ui/screens/screen_id.h"

class Context {
public:
    Context(const Context&) = delete;
    Context& operator=(const Context&) = delete;

    TextureManager textures;
    TextManager texts;
    SDL2pp::Mixer mixer;
    SoundManager sounds;
    ItemMap item_map;
    bool should_keep_running;
    std::string my_username;
    std::string party_name;
    std::string party_code;
    CharacterAppearance my_appearance{};
    ConnectionStatus connection_status;

    std::function<void(std::shared_ptr<IParseable>)> send;  // no bloqueante
    std::function<void(const std::string&, const std::string&, const std::string&)> connect;
    std::function<ConnectionStatus()> updateConnectionStatus;
    std::function<void(ScreenId)> navigate;
    std::function<bool()> toogle_fullscreen;
    std::function<bool()> get_fullscreen_status;

    static constexpr int AUDIO_CHANNELS = 2;       // estereo
    static constexpr int AUDIO_CHUNK_SIZE = 4096;  // bytes por bloque de audio

    bool name_tag_setting = true;

    ConnectionFailsCatalog connection_fail = ConnectionFailsCatalog::DEFAULT;

    Context(std::function<void(std::shared_ptr<IParseable>)> send,
            std::function<void(const std::string&, const std::string&, const std::string&)> connect,
            std::function<ConnectionStatus()> updateConnectionStatus,
            std::function<void(ScreenId)> navigate, std::function<bool()> toogle_fullscreen,
            std::function<bool()> get_fullscreen_status):
            mixer(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, AUDIO_CHANNELS, AUDIO_CHUNK_SIZE),
            sounds(mixer),
            connection_status(ConnectionStatus::IDLE),
            send(send),
            connect(connect),
            updateConnectionStatus(updateConnectionStatus),
            navigate(navigate),
            toogle_fullscreen(toogle_fullscreen),
            get_fullscreen_status(get_fullscreen_status) {
        should_keep_running = true;
    }

    void setNameTagSetting(bool state) { this->name_tag_setting = state; }
};

#endif
