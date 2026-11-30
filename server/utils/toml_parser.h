#ifndef TOML_PARSER_H
#define TOML_PARSER_H

#include <optional>
#include <stdexcept>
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
    T require(const std::string& path) const;

    template <typename T>
    T requireInRange(const std::string& path, T min_excl, T max_excl) const {
        const T value = require<T>(path);
        if (value <= min_excl || value >= max_excl) {
            throw std::runtime_error("'" + path + "' fuera de rango en " + this->path);
        }
        return value;
    }

    template <typename T>
    T requireKey(const std::string& table_path, const std::string& key) const {
        auto value = tbl.at_path(table_path)[key].template value<T>();
        if (!value) {
            throw std::runtime_error("Falta '" + key + "' en '" + table_path +
                                     "' o tiene un tipo inválido en " + this->path);
        }
        return *value;
    }

    template <typename T>
    std::optional<T> optionalValue(const std::string& path) const {
        if (!tbl.at_path(path)) {
            return std::nullopt;
        }
        return require<T>(path);
    }

    template <typename T>
    std::vector<T> parseArray(const std::string& path) const {
        const auto* arr = tbl.at_path(path).as_array();
        if (!arr) {
            throw std::runtime_error("Falta '" + path + "' o no es un array en " + this->path);
        }

        std::vector<T> result;
        result.reserve(arr->size());
        for (const auto& node: *arr) {
            auto v = node.template value<T>();
            if (!v) {
                throw std::runtime_error("'" + path + "' contiene un elemento de tipo inválido");
            }
            result.push_back(*v);
        }
        return result;
    }

    template <typename T>
    std::unordered_map<std::string, T> parseMap(const std::string& path) const {
        const auto* table = tbl.at_path(path).as_table();
        if (!table) {
            throw std::runtime_error("Falta '" + path + "' o no es una tabla en " + this->path);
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

    template <typename E>
    static E parseEnum(const std::string& s, const std::unordered_map<std::string, E>& table,
                       const std::string& what) {
        auto it = table.find(s);
        if (it == table.end()) {
            throw std::runtime_error(what + " inválido en config.toml: '" + s + "'");
        }
        return it->second;
    }

    [[nodiscard]] std::vector<std::string> parseStringArray(const std::string& path) const;
    [[nodiscard]] std::optional<int> optionalInt(const std::string& path) const;
};
template <typename T>
T TOMLParser::require(const std::string& path) const {
    auto value = tbl.at_path(path).template value<T>();
    if (!value) {
        throw std::runtime_error("Falta '" + path + "' o tiene un tipo inválido en " + this->path);
    }
    return *value;
}

#endif
