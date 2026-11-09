#ifndef TOML_PARSER_H
#define TOML_PARSER_H
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include <toml++/toml.hpp>

class TOMLParser {
public:
    explicit TOMLParser(const std::string& path);

protected:
    std::string path;
    toml::table tbl;

    template <typename T>
    T require(const std::string& path) const {
        auto value = tbl.at_path(path).template value<T>();
        if (!value) {
            throw std::runtime_error("Falta '" + path +
                                     "' o tiene un tipo inválido en config.toml");
        }
        return *value;
    }

    template <typename T>
    T requireInRange(const std::string& path, T min_excl, T max_excl) const {
        const T value = require<T>(path);
        if (value <= min_excl || value >= max_excl) {
            throw std::runtime_error("'" + path + "' fuera de rango en config.toml");
        }
        return value;
    }

    template <typename T>
    std::unordered_map<std::string, T> parseMap(const std::string& path) const {
        const auto* table = tbl.at_path(path).as_table();
        if (!table) {
            throw std::runtime_error("Falta '" + path + "' o no es una tabla en config.toml");
        }

        std::unordered_map<std::string, T> result;
        for (const auto& [key, node]: *table) {
            const auto value = node.value<T>();
            if (!value) {
                throw std::runtime_error("'" + path + "." + std::string(key.str()) +
                                         "' tiene un tipo inválido");
            }
            result.emplace(std::string(key.str()), *value);
        }
        return result;
    }

    std::vector<std::string> parseStringArray(const std::string& path) const;
    std::optional<int> optionalInt(const std::string& path) const;
};

#endif
