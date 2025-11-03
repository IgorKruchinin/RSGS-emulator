#pragma once

#include <vector>
#include "utility.hpp"
#include <cstdint>
#include <stdexcept>

class Memory {
    struct Buf {
        size_t size = 0;
        uint32_t address_begin;
        uint32_t **buf = nullptr;
        Buf(int size, uint32_t address_begin, uint32_t **buf) {
            this->buf = buf;
            this->address_begin = address_begin;
            this->size = int2size(size);
        }
        uint32_t begin() {
            return address_begin;
        }
        uint32_t end() {
            return address_begin + size;
        }
    };
    uint32_t *memory = nullptr;
    size_t mem_size = 0;
    std::vector<Buf> buffers;
public:
    Memory(int size) {
        mem_size = int2size(size);
        memory = new uint32_t[mem_size];
    }
    uint32_t get(uint32_t address) {
        if (address >= full_size()) throw std::out_of_range("address is higher than memory size");
        if (get_buf(address) == nullptr) throw;
        return (*get_buf(address))[address];
    }
    void set(uint32_t address, uint32_t value) {
        if (get_buf(address) == nullptr) throw;
        set_buf(address, value);
    }
    uint32_t full_size() {
        if (buffers.size() == 0) return (uint32_t)mem_size;
        return buffers[buffers.size() - 1].end();
    }
    uint32_t memory_size() {
        return (uint32_t)mem_size;
    }
    uint32_t attach_buf(int size, uint32_t **buf) {
        if (buf == nullptr) throw;
        uint32_t base_address = full_size();
        buffers.emplace_back(size, base_address, buf);
        return base_address;
    }
    uint32_t **get_buf(uint32_t address) {
        if (address < mem_size) {
            return &memory;
        } else {
            for (auto &buf : buffers) {
                if (address > buf.begin() && address < buf.end()) {
                    return buf.buf;
                }
            }
            throw std::out_of_range("Out of bounds");
        }


    }
    void set_buf(uint32_t address, uint32_t value) {
        if (address < mem_size) {
            memory[address] = value;
        } else {
            for (auto &buf : buffers) {
                if (address > buf.begin() && address < buf.end()) {
                    (*(buf.buf))[address - buf.begin()] = value;
                    return;
                }
            }
            throw std::out_of_range("Out of bounds");
        }
    }
    ~Memory() {
        if (memory != nullptr) {
            delete[] memory;
        }
    }
};
