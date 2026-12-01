#ifndef PARTY_STORE_H
#define PARTY_STORE_H

#include <optional>
#include <string>
#include <vector>

#include "common/paths.h"
#include "utils/toml_parser.h"

#include "constants.h"
#include "persistence_structs.h"

class PartyStore: public TOMLParser {
public:
    PartyStore(const PartyStore&) = delete;
    PartyStore& operator=(const PartyStore&) = delete;
    explicit PartyStore(const std::string& code, const std::string& dir = paths::data(PARTIES_DIR));

    void save(const PartyData& data);

    std::optional<PartyData> load() const;

private:
    static std::string preparePath(const std::string& code, const std::string& dir);

    static toml::table positionToTable(const position_t& pos);
    static position_t positionFromTable(const toml::table* t);
    static toml::table itemToTable(const item_t& item);
    static item_t itemFromTable(const toml::table& t);
    static toml::table bundlesToTable(const BundlesData& b);
    static toml::array decorationsToArray(const std::vector<DecorationData>& decorations);
    static std::vector<DecorationData> decorationsFromArray(const toml::array* array);
    [[nodiscard]] BundlesData loadBundles() const;

    // ida y vuelta de cada struct del snapshot; save() y load() solo los juntan por seccion
    static toml::table playerToTable(const PlayerData& p);
    static PlayerData playerFromTable(const toml::table& t);
    static toml::table cropToTable(const CropData& c);
    static CropData cropFromTable(const toml::table& t);
    static toml::table animalToTable(const AnimalData& a);
    static AnimalData animalFromTable(const toml::table& t);
    static toml::table dropToTable(const DropData& d);
    // nullopt si el drop esta incompleto o vacio
    static std::optional<DropData> dropFromTable(const toml::table& t);
    static toml::table npcToTable(const NPCData& n);
    static NPCData npcFromTable(const toml::table& t);
    static toml::table houseToTable(const HouseData& h);
    static HouseData houseFromTable(const toml::table& t);
};

#endif
