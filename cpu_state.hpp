#pragma once

#include <cstdint>
#include "utility.hpp"
#include "flags.hpp"

template <typename REGTYPE, typename FLAGSTYPE, typename ADDRTYPE>
class CPU_state {
private:
    REGTYPE *registers;
    size_t regs_number = 0;
    ADDRTYPE addr = 0;
    FLAGSTYPE flags = 0;
    uint32_t *interrupts;
    bool executing = true;
    size_t interrupts_number = 0;
    bool interrupts_enabled = true;
public:
    enum Flag {
        ZF = 1 << 0, // Сдвиг единицы на 0 знаков влево, т е 0b0001
        SF = 1 << 1, // 0b0010
        OF = 1 << 2, // 0b0100
        CF = 1 << 3 // 0b1000
    };
    enum Registers {
      SP = 1 << 0
    };
    CPU_state(int regs_number, int interrupts_number) {
        this->regs_number = int2size(regs_number);
        registers = new REGTYPE[this->regs_number]();
        this->interrupts_number = int2size(interrupts_number);
        interrupts = new uint32_t[this->interrupts_number]();
    }
    REGTYPE get_register(int number) {
        size_t reg_number = int2size(number);
        if (reg_number >= int2size(regs_number)) {
            throw std::out_of_range("Register number out of bounds");
        }
        return registers[reg_number];

    }
    void set_register(int number, REGTYPE reg_value) {
        size_t reg_number = int2size(number);
        if (reg_number >= regs_number) {
            throw std::out_of_range("Register number out of bounds");
        }
        registers[reg_number] = reg_value;
    }
    ADDRTYPE get_addr() {
        return addr;

    }
    void set_addr(ADDRTYPE addr_value) {
        addr = addr_value;
    }

    void send_interrupt(uint32_t int_number) {
        if (int_number >= interrupts_number) {
            throw std::runtime_error("Interruption number is greater then all interruptions count");
        }
        if (interrupts_enabled) {
            executing = false;
            // Сохраняем состояние - пока не реализовал
            addr = interrupts[int_number];
            executing = true;
        }
    }

    void set_interrupt_handler(uint32_t int_number, uint32_t handler_addr) {
        if (int_number >= interrupts_number) {
            throw std::runtime_error("Interruption number is greater then all interruptions count");
        }
        interrupts[int_number] = handler_addr;
    }

    uint32_t get_interrupt_address(uint32_t int_number) {
        if (int_number >= interrupts_number) {
            throw std::runtime_error("Interruption number is greater then all interruptions count");
        }
        return interrupts[int_number];
    }

    void set_flag(Flag flag, bool value) {
        if (value) flags |= flag; // т е побитово прибавляем к флаговому регистру флаг, value мы только проверяем, ставить флаг, или сбрасывать
        else flags &= ~flag;
    }
    bool get_flag(Flag flag) const {
        return flags & flag; // находим пересечение flags с тем, что во Flag flag
    }
    bool is_executing() const {
        return executing;
    }
    ~CPU_state() {
        delete []registers;
        delete []interrupts;
    }
};
