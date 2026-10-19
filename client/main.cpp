#include "application.h"

int main() {
    try {
        Application application;
        application.run();
        return EXIT_SUCCESS;

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return EXIT_FAILURE;
    }
}
