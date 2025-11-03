#pragma once

#include <functional>
#include <span>
#include <cstdint>
#include "utility.hpp"
#include "predefs.hpp"
#include "memory.hpp"
#include "cpu_state.hpp"
#ifdef IS_DEBUGGING
#include <iostream>
#endif

using Opcode_handler = std::function<void(CPU_state &cpu_context, Memory &memory, std::span<uint32_t>)>;

class Opcode {
    std::string name;
    size_t args_num = 0;
    Opcode_handler handler;
public:
    Opcode(const std::string &name, int args_num, Opcode_handler handler) {
        this->args_num = int2size(args_num);
        this->handler = handler;
        this->name = name;
    }
    size_t get_args_num() {
        return args_num;
    }
    std::string get_name() const {
        return name;
    }
    void execute(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
        handler(cpu_context, memory, args);
#ifdef IS_DEBUGGING
        std::cout << name << " called" << std::endl;
#endif
    }
};
