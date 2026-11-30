#include "world_sounds.h"

#include <algorithm>
#include <cmath>

WorldSounds::WorldSounds(SoundManager& sound_manager, const GameState& game_state):
        sound_manager(sound_manager), game_state(game_state) {}

void WorldSounds::setListener(WorldAssetPosition pos) { listener = pos; }

void WorldSounds::playMapMusic() {
    const std::optional<std::string>& map_name = game_state.getCurrentMapName();

    const bool in_dungeon = map_name.has_value() && map_name->starts_with("dungeon");

    sound_manager.playPlaylist(
            in_dungeon ? std::vector{MusicID::DUNGEON, MusicID::DUNGEON_2, MusicID::DUNGEON_3} :
                         std::vector{MusicID::FARM, MusicID::FARM_2, MusicID::FARM_3},
            MUSIC_VOLUME);
}

void WorldSounds::keepMusicPlaying() {
    if (!sound_manager.isMusicPlaying())
        sound_manager.playNextTrack();
}

float WorldSounds::volumeFor(WorldAssetPosition source) const {
    const float dx = source.x - listener.x;
    const float dy = source.y - listener.y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    return std::max(0.0f, 1.0f - distance / HEARING_RADIUS);
}

void WorldSounds::playFrom(SoundID id, WorldAssetPosition source, float base_volume) {
    const float volume = base_volume * volumeFor(source);

    // muy lejos no lo reproducimos, asi no ocupa un canal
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
        case ActionType::PLANT:
            return SoundID::PLANT;
        case ActionType::HARVEST:
            return SoundID::HARVEST;
        case ActionType::MILK_COW:
            return SoundID::MILK;
        case ActionType::PLACE_DECORATION:
        case ActionType::REMOVE_DECORATION:
            return SoundID::PLACE_OBJECT;
        case ActionType::OPEN_CHEST:
            return SoundID::CHEST;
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

SoundID WorldSounds::soundForStep(const std::string& tile) {
    if (tile.starts_with("house_wood_floor") || tile.starts_with("house"))
        return SoundID::WOOD_STEPS;
    if (tile.starts_with("mine") || tile.starts_with("floor"))
        return SoundID::STONE_STEPS;
    if (tile.starts_with("desert") || tile.starts_with("sand"))
        return SoundID::SAND_STEPS;
    return SoundID::GRASS_STEPS;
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
    playFrom(stepSoundAt(source), source, STEPS_VOLUME);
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

SoundID WorldSounds::stepSoundAt(WorldAssetPosition source) const {
    const MapModel* map = game_state.getCurrentMap();
    if (!map)
        return SoundID::GRASS_STEPS;

    const int tile_x = static_cast<int>(source.x) / UIConstants::TILE_WIDTH;
    const int tile_y = static_cast<int>(source.y) / UIConstants::TILE_HEIGHT - 1;

    // fuera del mapa sonido por defecto
    if (tile_y < 0 || tile_y >= static_cast<int>(map->tiles.size()) || tile_x < 0 ||
        tile_x >= static_cast<int>(map->tiles[tile_y].size()))
        return SoundID::GRASS_STEPS;

    return soundForStep(map->tiles[tile_y][tile_x]);
}
