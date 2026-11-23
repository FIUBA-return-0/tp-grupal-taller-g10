#ifndef FARM_H
#define FARM_H
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../../common/configuration_structs.h"
#include "../../common/types_temp.h"
#include "../decorations.h"
#include "../entities/animals/animal.h"
#include "../map.h"
#include "../utils/state_utils.h"

#include "crop.h"
#include "harvest.h"
using animal_id = uint16_t;
class Farm {
private:
    std::unordered_map<position_t, Crop> crops;
    std::unordered_map<position_t, std::shared_ptr<Animal>> animals;
    std::map<ItemType, AnimalConfig> animal_configs;
    std::mt19937 rng;
    uint8_t cows_amount = 0;
    uint8_t chickens_amount = 0;
    Map map;
    uint8_t& animalCount(ItemType type);
    std::shared_ptr<Animal> createAnimal(ItemType type) const;
    bool isFreeForAnimal(const position_t& pos) const;
    uint16_t randomMoveCooldown();
    void moveAnimal(const position_t& from, const position_t& to);
    Decorations decorations;

public:
    explicit Farm(const std::map<ItemType, AnimalConfig>& configs, const map_t& map_ref,
                  const editor::Catalog& catalog);

    Map* getMap();
    const map_t& getMapInfo() const;
    void fertilize(const position_t& pos);
    void plant(const position_t& pos, Crop crop);
    void water(const position_t& pos);
    Harvest harvestAt(const position_t& pos) const;
    void finishHarvest(const position_t& pos);
    DayChanges updateDay();
    // un tick de movimiento: cada animal da un paso aleatorio cuando se le vence la espera
    void updateAnimals();
    item_t getMilk(const position_t& position) const;
    void collectMilk(const position_t& position);
    void addAnimals(ItemType type, uint8_t amount);
    void removeAnimals(ItemType type, uint8_t amount);
    std::shared_ptr<Animal> getAnimal(const position_t& position) const;
    std::vector<animal_t> getAnimalsInfo() const;
    FarmAnimalCounts getAnimalCounts() const;
    bool hasCrop(const position_t& pos) const;
    bool hasAnimal(const position_t& pos) const;
    bool hasMilkableCow(const position_t& pos) const;
    std::vector<CropData> cropsData() const;
    std::vector<AnimalData> animalsData() const;
    void restoreCrop(const position_t& pos, Crop crop);
    void restoreAnimal(const AnimalData& data);
    std::vector<CropGrowth> getCropsInfo() const;
    std::vector<position_t> getFertilizedTiles() const;
    std::vector<std::pair<position_t, TileId>> soilState() const;
    std::unordered_map<position_t, std::vector<dropped_item_t>> getDrops() const;
    void getState(FullState& full_state) const;
    position_t move(Player& player, int16_t x, int16_t y);
    bool can_fertilize(position_t pos) const;
    bool can_plant(position_t pos) const;
    void restoreFertilized(const std::vector<position_t>& data);
    void dropItem(position_t position, dropped_item_t item);
    std::unordered_map<position_t, animal_id> animal_ids;
    animal_id next_animal_id = 0;
    std::vector<DecorationData> decorationsData() const;
    void restoreDecorations(const std::map<ItemType, DecorationConfig>& configs,
                            const std::vector<DecorationData>& saved, IdGenerator& ids);
    void placeDecoration(const DecorationConfig& config, const position_t& pos, uint32_t id,
                         std::vector<position_t> occupied, const std::string& owner);
    void ensureRemovable(const position_t& pos, const std::string& username) const;
    bool isNextToBedOf(const std::string& username, const position_t& pos) const;
    std::optional<position_t> spotNextToBedOf(const std::string& username) const;
    ItemType removeDecoration(const position_t& pos);
    bool hasDecoration(const position_t& pos) const;
    ItemType decorationAt(const position_t& pos) const;
    bool hasChest(const position_t& pos) const;
    Chest& chestAt(const position_t& pos);
};

#endif
