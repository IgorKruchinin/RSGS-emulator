#pragma once

#include "memory.hpp"
#include "command_set.hpp"
#include "cpu_state.hpp"
#include "predefs.hpp"
#include <cstdint>
#include <chrono>
#include <thread>

#include <iostream>

template <typename REGTYPE, typename FLAGSTYPE, typename ADDRTYPE>
class CPU {
private:
    Command_set &command_set;
    CPU_state &cpu_state;
    Memory &memory;
    uint32_t get_data() {
        uint32_t addr = cpu_state.get_addr();
        uint32_t data = memory.get(addr);
        cpu_state.set_addr(addr + 1); // Адресовать мы можем только ячейки по 32 бита, каждый следующий n+1 адрес - новая 32-битная ячейка
        return data;
    }
public:
    CPU(Memory &memory, Command_set &command_set, CPU_state &cpu_state) : memory(memory), command_set(command_set), cpu_state(cpu_state) {}
    void start(uint32_t start_addr) {
        cpu_state.set_addr(start_addr);
        uint32_t opcode = 0x00;
        do {
            if (cpu_state.is_executing()) {
                opcode = get_data();
                size_t arg_num = command_set.get_opcode_args_count(opcode);
                std::vector<uint32_t> args;
                for (size_t i = 0; i < arg_num; ++i) {
                    uint32_t arg = get_data();
                    args.push_back(arg);
                }
                command_set.execute(opcode, cpu_state, memory, args);
                //using namespace std::chrono_literals;
                //std::this_thread::sleep_for(1ns);
            }
        } while (opcode != 0xFFFF);
    }
    void send_interrupt(uint32_t int_number) {
        cpu_state.send_interrupt(int_number);
    }
};
