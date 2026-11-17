#ifndef FARM_H
#define FARM_H

#include <cstdint>
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

#include "../common/configuration_structs.h"
#include "../common/types_temp.h"
#include "farm/animal.h"
#include "farm/crop.h"
#include "farm/harvest.h"
#include "utils/state_utils.h"

#include "map.h"

class Farm {
private:
    std::unordered_map<position_t, Crop> crops;
    std::unordered_map<position_t, std::shared_ptr<Animal>> animals;
    std::map<ItemType, AnimalConfig> animal_configs;
    std::vector<position_t> free_animal_positions;
    uint8_t cows_amount = 0;
    uint8_t chickens_amount = 0;

    uint8_t& animalCount(ItemType type);
    std::shared_ptr<Animal> createAnimal(ItemType type) const;

public:
    explicit Farm(const std::map<ItemType, AnimalConfig>& configs);

    void fertilize(const position_t& pos, Map& farm_map);
    void plant(const position_t& pos, Crop crop, Map& farm_map);
    void water(const position_t& pos, Map& farm_map);
    Harvest harvestAt(const position_t& pos) const;
    void finishHarvest(const position_t& pos, Map& farm_map);
    DayChanges updateDay(Map& farm_map);
    item_t getMilk(const position_t& position) const;
    void collectMilk(const position_t& position);
    void addAnimals(ItemType type, uint8_t amount, const Map& farm_map);
    void removeAnimals(ItemType type, uint8_t amount);
    std::shared_ptr<Animal> getAnimal(const position_t& position) const;
    std::vector<animal_t> getAnimalsInfo() const;
    bool hasCrop(const position_t& pos) const;
    bool hasAnimal(const position_t& pos) const;
    bool hasMilkableCow(const position_t& pos) const;
    std::vector<CropData> cropsData() const;
    std::vector<AnimalData> animalsData() const;
    void restoreCrop(const position_t& pos, Crop crop, Map& farm_map);
    void restoreAnimal(const AnimalData& data);
    std::vector<CropGrowth> getCropsInfo() const;
    std::vector<position_t> getFertilizedTiles(const Map& farm_map) const;
    using animal_id = uint16_t;
    std::unordered_map<position_t, animal_id> animal_ids;
    animal_id next_animal_id = 0;
};

#endif
