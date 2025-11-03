#pragma once

#include <unordered_map>
#include <span>
#include <functional>
#include <cstdint>
#include "opcode.hpp"
#include "cpu_state.hpp"

class Command_set {
    std::unordered_map<uint32_t, Opcode> opcodes;
    Opcode &find_opcode(uint32_t opcode_num) {
        auto it = opcodes.find(opcode_num);
        if (it == opcodes.end()) {
            throw std::runtime_error("Opcode not found");
        }
        return (*it).second;
    }
public:
    void add_opcode(uint32_t opcode_num, Opcode opcode) {
        opcodes.insert({opcode_num, opcode});
    }
    void execute(uint32_t opcode_num, CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
        find_opcode(opcode_num).execute(cpu_context, memory, args);
    }
    size_t get_opcode_args_count(uint32_t opcode_num) {
        return find_opcode(opcode_num).get_args_num();
    }
    const std::unordered_map<uint32_t, std::string> get_opcodes() const {
        std::unordered_map<uint32_t, std::string> opcode_to_name;
        for (const auto & [number, op] : opcodes) {
            opcode_to_name.insert({number, op.get_name()});
        }
        return opcode_to_name;
    }
    const std::unordered_map<std::string, uint32_t> get_opcode_names() const {
        std::unordered_map<std::string, uint32_t> name_to_opcode;
        for (const auto & [number, op] : opcodes) {
            name_to_opcode.insert({op.get_name(), number});
        }
        return name_to_opcode;
    }
};
