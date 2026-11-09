#include "server_reader.h"

#include <iostream>
#include <string>


void ServerReader::wait_exit_command() {
    std::string line;

    while (std::getline(std::cin, line) && line != "q") {}
}
