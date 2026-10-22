#include <iostream>
#include <string>

#include "../common/libs/socket.h"

#include "application.h"
#include "client_protocol.h"

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Uso: ./client <usuario> <create|join> <hostname> <servname>" << std::endl;
        return 1;
    }
    Application application(argv[1], std::string(argv[2]) == "create", argv[3], argv[4]);
    application.run();
    return 0;
}

/*Socket skt = Socket("localhost", "8080");
    ClientProtocol protocol = ClientProtocol(std::move(skt));
    CreateRequest req = CreateRequest{"hola", "gero"};
    protocol.send_request(req);
    Response res = protocol.receive_response();
    if (auto* create_res = std::get_if<CreateResponse>(&res)) {
        std::cout << create_res->status + 5 << std::endl;
    } else {
        std::cerr << "Respuesta inesperada" << std::endl;
    }*/
