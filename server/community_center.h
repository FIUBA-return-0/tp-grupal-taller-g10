#ifndef COMMUNITY_CENTER_H
#define COMMUNITY_CENTER_H

#include <cstdint>
#include <initializer_list>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../common/bundles.h"
#include "../common/configuration_structs.h"
#include "entities/player.h"

#include "map.h"

struct Reward {
    std::vector<item_t> items;                          // van a la hotbar del jugador
    uint16_t gold = 0;                                  // oro directo
    std::vector<std::pair<ItemType, uint8_t>> animals;  // animales para la granja
    bool market_bonus = false;                          // descuento/doble venta desde mañana
    uint8_t stats_bonus_percent = 0;  // sube la vida y energia maximas de los jugadores
};

class CommunityCenter {
public:
    CommunityCenter(const CommunityCenter&) = delete;
    CommunityCenter& operator=(const CommunityCenter&) = delete;
    CommunityCenter(const std::map<ItemType, CropConfig>& crops, const map_t& map,
                    const editor::Catalog& catalog);

    bool donate_crops_bundle(Player& player);
    bool donate_metals_bundle(Player& player);
    bool donate_animal_products_bundle(Player& player);
    bool donate_money_bundle(Player& player);

    [[nodiscard]] bool isCompleted(BundleType bundle) const;
    [[nodiscard]] bool allCompleted() const;
    // true si algun bundle cambio desde la ultima llamada (para reenviarle el progreso al cliente)
    bool consumeChanges();

    [[nodiscard]] Reward collect_crops_bundle() const;
    void logOrcKill(const uint32_t& value);
    void killedVampirePair();
    void logSkeletonKill(int level);
    void completeSkull();
    static Reward collect_metals_bundle();
    static Reward collect_animal_products_bundle();
    static Reward collect_money_bundle();
    static Reward collect_enemy_bundle();

    [[nodiscard]] Reward collect(BundleType bundle) const;
    /* tira invalid_argument si el bundle ya esta completo o el jugador no tenia nada para donar;
     devuelve true si con esta donacion se completo
     */
    bool donate(Player& player, BundleType bundle);
    [[nodiscard]] BundlesData data() const;
    // habitacion del community center en la que se dona cada bundle
    static const std::string& roomFor(BundleType bundle);
    // bundle de la habitacion con ese nombre de mapa; nullopt si no es una habitacion
    static std::optional<BundleType> bundleForRoom(const std::string& map_name);
    // lo que se necesita y lo que ya se dono de cada item del bundle, para mandarle al cliente
    [[nodiscard]] BundleInfo info(BundleType bundle) const;
    void restore(const BundlesData& saved_data);
    std::vector<Reward> fillAllBundles();
    bool fill(BundleType bundle);

    Map* getMap();
    [[nodiscard]] const Map* getMap() const;
    [[nodiscard]] const map_t& getMapInfo() const;
    void getState(FullState& full_state) const;
    position_t move(Player& player, int16_t offset_x, int16_t offset_y);


private:
    static void donateItem(Player& player, ItemType type,
                           std::initializer_list<ItemQuality> qualities, uint8_t& counter,
                           uint8_t required);

    uint8_t* cropCounterFor(ItemType type);
    uint8_t* metalCounterFor(ItemType type);
    uint8_t* animalProductCounterFor(ItemType type);
    static uint8_t metalsRequired(ItemType type);
    // suma de lo donado a todos los items del bundle, para saber si una donacion saco algo
    [[nodiscard]] uint32_t donatedAmount(BundleType bundle) const;
    static uint8_t animalProductsRequired(ItemType type);

    CropsBundle crops_bundle;
    MetalsBundle metals_bundle;
    AnimalProductsBundle animal_products_bundle;
    MoneyBundle money_bundle;
    EnemyBundle enemy_bundle;
    bool changed = false;
    std::unordered_set<ItemType> needed_crops;
    std::unordered_set<ItemType> needed_metals;
    std::unordered_set<ItemType> needed_animal_products;
    std::vector<item_t> seed_reward;
    Map map;
};

#endif
