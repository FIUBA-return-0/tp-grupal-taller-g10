#ifndef PARTY_STORE_H
#define PARTY_STORE_H

#include <optional>
#include <string>
#include <vector>

#include "utils/toml_parser.h"

#include "persistence_structs.h"

class PartyStore: public TOMLParser {
public:
    explicit PartyStore(const std::string& code, const std::string& dir = "parties");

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
    BundlesData loadBundles() const;
    PlayerData loadPlayer(const toml::table& t) const;
};

#endif
