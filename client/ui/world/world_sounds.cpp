#include "world_sounds.h"

#include <algorithm>
#include <cmath>

WorldSounds::WorldSounds(SoundManager& sound_manager): sound_manager(sound_manager) {}

void WorldSounds::setListener(WorldAssetPosition pos) { listener = pos; }

/*
 * Interpolacion lineal de la distancia al volumen:
 *   distancia 0               -> volumen 1
 *   distancia HEARING_RADIUS  -> volumen 0
 *   en el medio, proporcional (a mitad del radio, volumen 0.5)
 */
float WorldSounds::volumeFor(WorldAssetPosition source) const {
    const float dx = source.x - listener.x;
    const float dy = source.y - listener.y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    return std::max(0.0f, 1.0f - distance / HEARING_RADIUS);
}

void WorldSounds::playFrom(SoundID id, WorldAssetPosition source, float base_volume) {
    const float volume = base_volume * volumeFor(source);

    // muy lejos: ni siquiera lo reproducimos, asi no ocupa un canal
    if (volume <= 0.0f)
        return;

    sound_manager.playAtVolume(id, volume);
}

std::optional<SoundID> WorldSounds::soundForAction(ActionType action) {
    switch (action) {
        case ActionType::FERTILIZE:
            return SoundID::SHOVEL_DIRT;
        case ActionType::WATER:
            return SoundID::WATER_CROP;
        case ActionType::ATTACK:
            return SoundID::SWORD;
        case ActionType::MINE:
            return SoundID::PICKAXE;
        default:
            return std::nullopt;  // acciones sin sonido
    }
}

std::optional<SoundID> WorldSounds::soundForEnemy(EnemyType type) {
    switch (type) {
        case EnemyType::orc:
            return SoundID::ORC;
        case EnemyType::vampire:
            return SoundID::VAMPIRE;
        case EnemyType::skeleton:
            return SoundID::SKELETON;
        case EnemyType::skull:
            return SoundID::SKULL;
        default:
            return std::nullopt;
    }
}

SoundID WorldSounds::soundForAnimal(AnimalType type) {
    return type == AnimalType::cow ? SoundID::COW : SoundID::CHICKEN;
}

void WorldSounds::playerActed(ActionType action, WorldAssetPosition source) {
    const std::optional<SoundID> sound = soundForAction(action);
    if (sound)
        playFrom(*sound, source);
}

void WorldSounds::playerHurt() { sound_manager.play(SoundID::RECEIVE_DAMAGE); }

void WorldSounds::playerStepped(WorldAssetPosition source) {
    playFrom(SoundID::STEPS, source, STEPS_VOLUME);
}

void WorldSounds::enemyAttacked(EnemyType type, WorldAssetPosition source) {
    const std::optional<SoundID> sound = soundForEnemy(type);
    if (sound)
        playFrom(*sound, source);
}

void WorldSounds::dropPickedUp(WorldAssetPosition source) { playFrom(SoundID::PICKUP, source); }

void WorldSounds::animalCalled(AnimalType type, WorldAssetPosition source) {
    playFrom(soundForAnimal(type), source, ANIMAL_VOLUME);
}
