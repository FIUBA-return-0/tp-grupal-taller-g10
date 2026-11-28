#ifndef WORLD_SOUNDS_H
#define WORLD_SOUNDS_H

#include <optional>

#include "../../../common/action_type.h"
#include "../../../common/animal_type.h"
#include "../../../common/enemy_type.h"
#include "../../audio/sound_id.h"
#include "../../audio/sound_manager.h"
#include "../../core/positions.h"
#include "../constants.h"

class WorldSounds {
private:
    static constexpr float HEARING_RADIUS = 10.0f * UIConstants::TILE_WIDTH;  // 10 tiles

    static constexpr float STEPS_VOLUME = 0.1f;
    static constexpr float ANIMAL_VOLUME = 0.4f;

    SoundManager& sound_manager;
    WorldAssetPosition listener{0.0f, 0.0f};  // donde esta el jugador propio

    // 1 si esta al lado del oyente, 0 si esta en el borde del radio o mas lejos
    float volumeFor(WorldAssetPosition source) const;

    void playFrom(SoundID id, WorldAssetPosition source, float base_volume = 1.0f);

    static std::optional<SoundID> soundForAction(ActionType action);
    static std::optional<SoundID> soundForEnemy(EnemyType type);
    static SoundID soundForAnimal(AnimalType type);

public:
    explicit WorldSounds(SoundManager& sound_manager);

    void setListener(WorldAssetPosition pos);

    // un jugador (propio u otro) hizo una accion en source
    void playerActed(ActionType action, WorldAssetPosition source);

    // al jugador propio le bajo la vida
    void playerHurt();

    // un jugador apoyo el pie en el piso
    void playerStepped(WorldAssetPosition source);

    // un enemigo ataco en source
    void enemyAttacked(EnemyType type, WorldAssetPosition source);

    // alguien levanto un drop del piso en source
    void dropPickedUp(WorldAssetPosition source);

    // un animal hizo su sonido en source
    void animalCalled(AnimalType type, WorldAssetPosition source);
};

#endif
