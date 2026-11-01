#ifndef PERSISTENCE_PARSER_H
#define PERSISTENCE_PARSER_H

#include <string>
#include <unordered_map>
#include <vector>

#include "toml_parser.h"


class PersistenceParser: public TOMLParser {
public:
    PersistenceParser();
    std::unordered_map<std::string, std::string> parseExistingParties() const;
};

#endif
