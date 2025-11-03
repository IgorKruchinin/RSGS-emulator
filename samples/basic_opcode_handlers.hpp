#pragma once

#include <span>
#include "../cpu_state.hpp"
#include "../flags.hpp"
#include <cstdint>


void add(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    int32_t a = cpu_context.get_register(args[0]);
    int32_t b = cpu_context.get_register(args[1]);
    int32_t result = a + b;
    std::cout << result << std::endl;

    cpu_context.set_register(args[0], result);

    cpu_context.set_flag(CPU_state::ZF, result == 0);
    cpu_context.set_flag(CPU_state::SF, result < 0);
    cpu_context.set_flag(CPU_state::OF, (a > 0 && b > 0 && result < 0) || (a < 0 && b < 0 && result > 0));
    cpu_context.set_flag(CPU_state::CF, (uint32_t)a + (uint32_t)b < (uint32_t)a);
}

void adda(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    int32_t a = cpu_context.get_register(args[0]);
    int32_t b = args[1];
    int32_t result = a + b;
    std::cout << result << std::endl;

    cpu_context.set_register(args[0], result);

    cpu_context.set_flag(CPU_state::ZF, result == 0);
    cpu_context.set_flag(CPU_state::SF, result < 0);
    cpu_context.set_flag(CPU_state::OF, (a > 0 && b > 0 && result < 0) || (a < 0 && b < 0 && result > 0));
    cpu_context.set_flag(CPU_state::CF, (uint32_t)a + (uint32_t)b < (uint32_t)a);
}

void sub(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    int32_t a = cpu_context.get_register(args[0]);
    int32_t b = cpu_context.get_register(args[1]);
    int32_t result = a - b;
    std::cout << result << std::endl;

    cpu_context.set_register(args[0], result);

    cpu_context.set_flag(CPU_state::ZF, result == 0);
    cpu_context.set_flag(CPU_state::SF, result < 0);
    cpu_context.set_flag(CPU_state::OF, (a > 0 && b > 0 && result < 0) || (a < 0 && b < 0 && result > 0));
    cpu_context.set_flag(CPU_state::CF, (uint32_t)a + (uint32_t)b < (uint32_t)a);
}

void suba(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    int32_t a = cpu_context.get_register(args[0]);
    int32_t b = args[1];
    int32_t result = a - b;
    std::cout << result << std::endl;

    cpu_context.set_register(args[0], result);

    cpu_context.set_flag(CPU_state::ZF, result == 0);
    cpu_context.set_flag(CPU_state::SF, result < 0);
    cpu_context.set_flag(CPU_state::OF, (a > 0 && b > 0 && result < 0) || (a < 0 && b < 0 && result > 0));
    cpu_context.set_flag(CPU_state::CF, (uint32_t)a + (uint32_t)b < (uint32_t)a);
}

void inc(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    cpu_context.set_register(args[0], cpu_context.get_register(args[0]) + 1);
}

void interrupt(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    uint32_t num = args[0];
    cpu_context.send_interrupt(num);
}

void mov(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    cpu_context.set_register(args[0], args[1]);
}

void movmar(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) { // mov to memory address-argument value-register
    memory.set(args[0], cpu_context.get_register(args[1]));
}
void movmrr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) { // mov to memory address-register value-register
    memory.set(cpu_context.get_register(args[0]), cpu_context.get_register(args[1]));
}
void movmra(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) { // mov to memory address-register value-argument
    memory.set(cpu_context.get_register(args[0]), args[1]);
}
void movmaa(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) { // mov to memory address-argument value-argument
    memory.set(args[0], args[1]);
}

void movmrmr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) { // mov to memory address-register value-memory, source address stored in register
    memory.set(cpu_context.get_register(args[0]), memory.get(cpu_context.get_register(args[1])));
}

void movmrmrr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) { // mov to memory address-register value-register, source address stored in register
    memory.set(cpu_context.get_register(args[0]), cpu_context.get_register(args[1]));
}

void jmp(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    cpu_context.set_addr(args[0]);
}
void jmpr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    cpu_context.set_addr(cpu_context.get_register(args[0]));
}
void whr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    cpu_context.set_register(args[0], cpu_context.get_addr());
}
void jzr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    if (cpu_context.get_flag(CPU_state::ZF)) {
        cpu_context.set_addr(cpu_context.get_register(args[0]));
    }
}

void jz(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    if (cpu_context.get_flag(CPU_state::ZF)) {
        cpu_context.set_addr(args[0]);
    }
}

void jnz(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    if (!cpu_context.get_flag(CPU_state::ZF)) {
        cpu_context.set_addr(args[0]);
    }
}

void jnzr(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    if (!cpu_context.get_flag(CPU_state::ZF)) {
        cpu_context.set_addr(cpu_context.get_register(args[0]));
    }
}

void cmp(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    int32_t a = cpu_context.get_register(args[0]);
    int32_t b = cpu_context.get_register(args[1]);
    int32_t result = a - b;

    cpu_context.set_flag(CPU_state::ZF, result == 0);
    cpu_context.set_flag(CPU_state::SF, result < 0);
    cpu_context.set_flag(CPU_state::OF, (a > 0 && b < 0 && result < 0) || (a < 0 && b > 0 && result > 0));
    cpu_context.set_flag(CPU_state::CF, (uint32_t)a < (uint32_t)b);
}

void hlt(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {}

void draw_line(CPU_state &cpu_context, Memory &memory, std::span<uint32_t> args) {
    for (uint32_t addr = args[0]; addr < (args[0] + 640); ++addr) {
        memory.set(addr, args[1]);
        memory.set(addr + 640, args[1]);
        memory.set(addr + 640 + 640, args[1]);
        memory.set(addr + 640 + 640 + 640, args[1]);
        memory.set(addr + 640 + 640 + 640 + 640, args[1]);
        memory.set(addr + 640 + 640 + 640 + 640 + 640, args[1]);
    }
}

