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
#include "../decoratable.h"
#include "../entities/animals/animal.h"
#include "../map.h"
#include "../utils/state_utils.h"

#include "crop.h"
#include "harvest.h"
using animal_id = uint16_t;
class Farm: public Decoratable {
private:
    std::unordered_map<position_t, Crop> crops;
    std::unordered_map<position_t, std::shared_ptr<Animal>> animals;
    std::map<ItemType, AnimalConfig> animal_configs;
    std::mt19937 rng;
    uint8_t cows_amount = 0;
    uint8_t chickens_amount = 0;
    Map map;
    uint8_t& animalCount(ItemType type);
    [[nodiscard]] std::shared_ptr<Animal> createAnimal(ItemType type) const;
    [[nodiscard]] bool isFreeForAnimal(const position_t& pos) const;
    uint16_t randomMoveCooldown();
    void moveAnimal(const position_t& from, const position_t& to);
    void restoreCrop(const position_t& pos, Crop crop);
    void restoreAnimal(const AnimalData& data);

protected:
    Map& decoratedMap() override;
    [[nodiscard]] const Map& decoratedMap() const override;
    [[nodiscard]] std::vector<position_t> occupiedByOthers() const override;

public:
    Farm(const Farm&) = delete;
    Farm& operator=(const Farm&) = delete;
    explicit Farm(const std::map<ItemType, AnimalConfig>& configs, const map_t& map_ref,
                  const editor::Catalog& catalog);

    Map* getMap();
    [[nodiscard]] const Map* getMap() const;
    [[nodiscard]] const map_t& getMapInfo() const;
    void fertilize(const position_t& pos);
    void plant(const position_t& pos, Crop crop);
    void water(const position_t& pos);
    [[nodiscard]] Harvest harvestAt(const position_t& pos) const;
    void finishHarvest(const position_t& pos);
    DayChanges updateDay();
    void updateAnimals();
    [[nodiscard]] item_t getMilk(const position_t& position) const;
    void collectMilk(const position_t& position);
    void addAnimals(ItemType type, uint8_t amount);
    void removeAnimals(ItemType type, uint8_t amount);
    [[nodiscard]] std::shared_ptr<Animal> getAnimal(const position_t& position) const;
    [[nodiscard]] std::vector<animal_t> getAnimalsInfo() const;
    [[nodiscard]] FarmAnimalCounts getAnimalCounts() const;
    [[nodiscard]] bool hasCrop(const position_t& pos) const;
    [[nodiscard]] bool hasAnimal(const position_t& pos) const;
    [[nodiscard]] bool hasMilkableCow(const position_t& pos) const;
    [[nodiscard]] FarmData data() const;
    void restore(const FarmData& saved, const GameConfig& config, IdGenerator& ids);
    [[nodiscard]] std::vector<CropGrowth> getCropsInfo() const;
    [[nodiscard]] std::vector<std::pair<position_t, TileId>> soilState() const;
    void getState(FullState& full_state) const;
    position_t move(Player& player, int16_t x, int16_t y);
    [[nodiscard]] bool can_fertilize(position_t pos) const;
    [[nodiscard]] bool can_plant(position_t pos) const;
    void dropItem(const position_t& position, const dropped_item_t& item);
    std::unordered_map<position_t, animal_id> animal_ids;
    animal_id next_animal_id = 0;
};

#endif
