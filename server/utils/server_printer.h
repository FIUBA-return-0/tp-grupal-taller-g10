#ifndef SERVER_PRINTER_H
#define SERVER_PRINTER_H
#include <string>

class ServerPrinter {
public:
    ServerPrinter() = default;

    ServerPrinter(const ServerPrinter& other) = delete;
    ServerPrinter& operator=(const ServerPrinter& other) = delete;

    static void show_result(const std::string& message);

    static void show_acceptor_error(const std::string& message);

    static void show_handler_error(const std::string& message);

private:
    static void show_error(const std::string& message);
};

#endif
