#include <iostream>

#include "../common/libs/socket.h"

#include "application.h"
#include "client_protocol.h"

int main() {
    Application application;

    application.run();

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


    return 0;
}
