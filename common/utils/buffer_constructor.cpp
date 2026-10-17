#include "buffer_constructor.h"

#include <iostream>
#include <string>
#include <utility>

#include "serializer.h"

BufferConstructor::BufferConstructor(size_t sz) {
    try {
        buffer.reserve(sz);
    } catch (const std::bad_alloc& e) {
        // despues creamos un error aca.
        std::cout << e.what() << std::endl;
    }
}

void BufferConstructor::write_byte(const uint8_t value) { buffer.push_back(value); }

void BufferConstructor::write_uint16(const uint16_t value) {
    char aux[2];
    Serializer::serialize_uint16(value, aux);
    buffer.insert(buffer.end(), aux, aux + 2);
}

void BufferConstructor::write_variable_byte(const std::vector<uint16_t>& values) {
    std::vector<char> aux(values.size());
    Serializer::serialize_variable(values, aux.data());
    buffer.insert(buffer.end(), aux.begin(), aux.end());
}
void BufferConstructor::write_variable_byte(const std::vector<uint8_t>& values) {
    buffer.insert(buffer.end(), values.begin(), values.end());
}

std::vector<char> BufferConstructor::get_buffer() { return std::move(buffer); }

void BufferConstructor::write_variable_byte(const std::string& values) {
    buffer.insert(buffer.end(), values.begin(), values.end());
}
