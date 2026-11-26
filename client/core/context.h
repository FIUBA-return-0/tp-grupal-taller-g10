#ifndef CONTEXT_H
#define CONTEXT_H

#include <memory>
#include <string>

#include "../../common/character_appearance.h"
#include "../../common/libs/queue.h"
#include "../../common/parseable.h"
#include "../../common/utils/response_parser.h"
#include "../audio/sound_id.h"
#include "../audio/sound_manager.h"
#include "../network/connection_status.h"
#include "../render/item_map.h"
#include "../render/text_manager.h"
#include "../render/texture_manager.h"
#include "../ui/screens/screen_id.h"

class Context {
public:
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

    std::function<bool(std::shared_ptr<IParseable>)> send;  // no bloqueante
    std::function<void(const std::string&, const std::string&, const std::string&)> connect;
    std::function<ConnectionStatus()> updateConnectionStatus;
    std::function<void(ScreenId)> navigate;

    Context(std::function<bool(std::shared_ptr<IParseable>)> send,
            std::function<void(const std::string&, const std::string&, const std::string&)> connect,
            std::function<ConnectionStatus()> updateConnectionStatus,
            std::function<void(ScreenId)> navigate):
            mixer(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, 2, 4096),
            sounds(mixer),
            connection_status(ConnectionStatus::IDLE),
            send(send),
            connect(connect),
            updateConnectionStatus(updateConnectionStatus),
            navigate(navigate) {
        should_keep_running = true;
    }
};

#endif
