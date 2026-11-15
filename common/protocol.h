#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <functional>
#include <memory>
#include <string>

#include "libs/socket.h"

#include "parseable.h"


class Protocol;
/*
 * Para hacerlo lo mas general posible, le tengo que pasar al protocolo la funcion que va a usar
 * para parsear un mensaje cuando lo lea del skt:
 * el cliente va a leer y parsearlo como una response * el servidor va a leer y parsearlo como una
 * request
 * es una funcion que recibe opcode y protocolo y devuelve un shared ptr de parseables.
 */
using Parser = std::function<std::shared_ptr<IParseable>(uint8_t opcode, Protocol& protocol)>;

class Protocol {
private:
    Socket skt;
    Parser parser;

public:
    Protocol(Socket skt, Parser parser);

    void send(IParseable& msg);
    std::shared_ptr<IParseable> recv();

    void shutdown();
    char readByte();
    int16_t readInt16();
    uint32_t readUInt32();
    void writeUInt32(uint32_t value);
    std::string readString();
};

#endif
