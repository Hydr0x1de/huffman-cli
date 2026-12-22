#include "huffman.hpp"

#include <cstdint>
#include <iostream>

static bool read_byte(std::istream &in, uint8_t &byte) {
    char c;
    if (!in.get(c))
        return false;
    byte = static_cast<uint8_t>(c);
    return true;
}

static void write_byte(std::ostream &out, uint8_t byte) {
    out.put(static_cast<char>(byte));
}

void encode(std::istream &in, std::ostream &out) {
}

void decode(std::istream &in, std::ostream &out) {
}
