#pragma once
#include "../cpu.hpp"
#include "../command_set.hpp"
#include "basic_opcode_handlers.hpp"
#include "../predefs.hpp"
#include <cstdint>

class Basic_CPU_Factory {
public:
    static CPU* make_basic_cpu(Memory &memory, Command_set &cs, CPU_state &cpu_context) {
        return new CPU(memory, cs, cpu_context);
    }
};
