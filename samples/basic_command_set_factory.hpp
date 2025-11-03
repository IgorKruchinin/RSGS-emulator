#pragma once
#include "../cpu.hpp"
#include "../command_set.hpp"
#include "basic_opcode_handlers.hpp"
#include "../predefs.hpp"
#include <cstdint>

class Basic_Command_Set_Factory {
public:
    static Command_set* make_basic_command_set() {
        Command_set *cs = new Command_set();
        cs->add_opcode(0x0001, Opcode("ADD", 2, add));
        cs->add_opcode(0x0002, Opcode("MOV", 2, mov));
        cs->add_opcode(0x0003, Opcode("JMP", 1, jmp));
        cs->add_opcode(0x0004, Opcode("MOVMAA", 2, movmaa));
        cs->add_opcode(0x0005, Opcode("MOVMAR", 2, movmar));
        cs->add_opcode(0x0006, Opcode("MOVMRA", 2, movmra));
        cs->add_opcode(0x0007, Opcode("MOVMRR", 2, movmrr));
        cs->add_opcode(0x0008, Opcode("JZ", 1, jz));
        cs->add_opcode(0x0009, Opcode("DRAW_LINE", 2, draw_line));
        cs->add_opcode(0x000A, Opcode("MOVMRMR", 2, movmrmr));
        cs->add_opcode(0x000B, Opcode("INC", 1, inc));
        cs->add_opcode(0x000C, Opcode("CMP", 2, cmp));
        cs->add_opcode(0x000D, Opcode("JNZ", 1, jnz));
        cs->add_opcode(0x000E, Opcode("SUB", 2, sub));
        cs->add_opcode(0x000F, Opcode("MOVMRMRR", 2, movmrmrr));
        cs->add_opcode(0x0010, Opcode("ADDA", 2, adda));
        cs->add_opcode(0x0011, Opcode("SUBA", 2, suba));
        cs->add_opcode(0xFFFF, Opcode("HLT", 0, hlt));
        return cs;
    }
};
