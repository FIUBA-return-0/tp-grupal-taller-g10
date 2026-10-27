#include <iostream>
#include <string>

#include "common/libs/socket.h"
#include "core/application.h"
#include "network/client_protocol.h"

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Uso: ./client <usuario> <create|join> <hostname> <servname>" << std::endl;
        return 1;
    }
    Application application(argv[1], std::string(argv[2]) == "create", argv[3], argv[4]);
    application.run();
    return 0;
}
