#pragma once
#include <fstream>
#include <cstdint>

class Memory_Loader {
public:
    static void preload_file(Memory &memory, std::ifstream &bin_file, uint32_t begin_address) {
        uint32_t addr = begin_address;
        uint32_t value = 0x0;
        while(bin_file.read(reinterpret_cast<char*>(&value), sizeof(value))) {
            memory.set(addr, value);
            ++addr; // Т.к. в нашем контексте адрес - индекс в массиве (индекс 32-битной ячейки) из uint32_t
        }
    }
};
