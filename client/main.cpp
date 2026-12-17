#include <iostream>
#include <string>

#include "app/application.h"
#include "common/libs/socket.h"

namespace Args {
// ./client <usuario> <host> <puerto> para no tener que ingresar a la pantalla de conexion
constexpr int DIRECT_CONNECT_COUNT = 4;
constexpr int USERNAME = 1;
constexpr int HOST = 2;
constexpr int PORT = 3;
}  // namespace Args

int main(int argc, const char* argv[]) {
    Application application;

    if (argc == Args::DIRECT_CONNECT_COUNT) {
        application.connect(argv[Args::USERNAME], argv[Args::HOST], argv[Args::PORT]);
    } else {
        application.setStartScreen(ScreenId::CONNECTION_SCREEN);
    }
    try {
        application.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
