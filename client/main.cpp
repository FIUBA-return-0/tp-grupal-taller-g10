#include <exception>
#include <iostream>

#include "common/utils/bufferConstructor.h"
#include "common/utils/serializer.h"


int main() {
    //  20 facundo => 0x01 14 66 61 63 75 6E 64 6F

    uint8_t edad = 23;
    uint8_t altura = 190;
    std::string nombre = "facundo";
    BufferConstructor buff(9);
    buff.write_byte(edad);               // 0
    buff.write_byte(altura);             // 1
    buff.write_uint16(nombre.length());  // 2 3
    buff.write_variable_byte(nombre);    // 4

    auto tira = buff.get_buffer();

    for (const char& t: tira) {
        std::printf("0x%02X\n", t);
    }
    std::cout << "deserializando numeros" << std::endl;
    auto largo_de_nombre = Serializer::deserialize_uint16(&tira[2]);
    std::cout << largo_de_nombre;
    auto aux = Serializer::deserialize_variable_char(&tira[4], largo_de_nombre);
    std::cout << aux.data();
}
