#include "buffer_constructor.h"

#include <iostream>
#include <utility>

#include "serializer.h"

BufferConstructor::BufferConstructor(size_t sz) {
    if (sz > 0) {
        try {
            buffer.reserve(sz);
        } catch (const std::bad_alloc& e) {
            std::cerr << e.what() << std::endl;
        }
    }
}

void BufferConstructor::write_byte(int8_t value) { buffer.push_back(static_cast<char>(value)); }

void BufferConstructor::write_byte(uint8_t value) { buffer.push_back(static_cast<char>(value)); }

void BufferConstructor::write_int16(int16_t value) {
    char aux[2];
    Serializer::serialize_int16(value, aux);
    buffer.insert(buffer.end(), aux, aux + 2);
}

void BufferConstructor::write_uint16(uint16_t value) {
    char aux[2];
    Serializer::serialize_uint16(value, aux);
    buffer.insert(buffer.end(), aux, aux + 2);
}

void BufferConstructor::write_string(const std::string& value) {
    buffer.insert(buffer.end(), value.begin(), value.end());
}

void BufferConstructor::write_bytes(const std::vector<char>& values) {
    buffer.insert(buffer.end(), values.begin(), values.end());
}

void BufferConstructor::write_bytes(const std::vector<uint8_t>& values) {
    buffer.insert(buffer.end(), values.begin(), values.end());
}

std::vector<char> BufferConstructor::get_buffer() { return std::move(buffer); }
