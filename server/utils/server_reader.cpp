#include "server_reader.h"

#include <iostream>
#include <string>

#include "server/constants.h"


void ServerReader::wait_exit_command() {
    std::string line;

    while (std::getline(std::cin, line) && line != QUIT_COMMAND) {}
}
