#include "buffer_constructor.h"

#include <iostream>
#include <utility>

#include "serializer.h"

BufferConstructor::BufferConstructor(const size_t sz) {
    if (sz > 0) {
        try {
            buffer.reserve(sz);
        } catch (const std::bad_alloc& e) {
            std::cerr << e.what() << std::endl;
        }
    }
}

void BufferConstructor::writeByte(const int8_t value) {
    buffer.push_back(static_cast<char>(value));
}


void BufferConstructor::writeInt16(const int16_t value) {
    char aux[2];
    Serializer::serializeInt16(value, aux);
    buffer.insert(buffer.end(), aux, aux + 2);
}

void BufferConstructor::writeUInt32(const uint32_t value) {
    char aux[4];
    Serializer::serializeUInt32(value, aux);
    buffer.insert(buffer.end(), aux, aux + 4);
}

void BufferConstructor::writeString(const std::string& value) {
    writeInt16(value.size());
    buffer.insert(buffer.end(), value.begin(), value.end());
}
void BufferConstructor::writeVector(const std::vector<char>& value) {
    buffer.insert(buffer.end(), value.begin(), value.end());
}

std::vector<char> BufferConstructor::getBuffer() { return std::move(buffer); }
