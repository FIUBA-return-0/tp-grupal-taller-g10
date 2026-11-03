#include <iostream>
#include <string>

#include "common/libs/socket.h"
#include "core/application.h"

int main(int argc, const char* argv[]) {
    Application application;

    if (argc == 4) {
        application.connect(argv[1], argv[2], argv[3]);
    } else {
        application.setStartScreen(ScreenId::CONNECTION_SCREEN);
    }

    application.run();
    return 0;
}
