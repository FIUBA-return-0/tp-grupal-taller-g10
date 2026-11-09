#include "toml_parser.h"

#include <stdexcept>

TOMLParser::TOMLParser(const std::string& path): path(path), tbl(toml::parse_file(path)) {}

std::vector<std::string> TOMLParser::parseStringArray(const std::string& path) const {
    const auto* arr = tbl.at_path(path).as_array();
    if (!arr) {
        throw std::runtime_error("Falta '" + path + "' o no es un array en config.toml");
    }

    std::vector<std::string> result;
    for (const auto& node: *arr) {
        auto s = node.value<std::string>();
        if (!s) {
            throw std::runtime_error("'" + path + "' debe contener solo strings");
        }
        result.push_back(*s);
    }
    return result;
}

std::optional<int> TOMLParser::optionalInt(const std::string& path) const {
    if (!tbl.at_path(path)) {
        return std::nullopt;
    }
    return require<int>(path);
}
