#include "toml_parser.h"

TOMLParser::TOMLParser(const std::string& path): path(path), tbl(toml::parse_file(path)) {}

std::vector<std::string> TOMLParser::parseStringArray(const std::string& path) const {
    return parseArray<std::string>(path);
}

std::optional<int> TOMLParser::optionalInt(const std::string& path) const {
    return optionalValue<int>(path);
}
