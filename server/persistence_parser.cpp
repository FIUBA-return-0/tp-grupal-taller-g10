#include "persistence_parser.h"

PersistenceParser::PersistenceParser(): TOMLParser("persistence.toml") {}

std::unordered_map<std::string, std::string> PersistenceParser::parseExistingParties() const {
    return parseMap<std::string>("existing_parties");
}
