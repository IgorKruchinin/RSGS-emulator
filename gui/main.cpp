#include "gui.hpp"
#include "../cpu.hpp"
#include "../memory.hpp"
#include "../samples/basic_cpu_factory.hpp"
#include "../samples/basic_command_set_factory.hpp"
#include "../command_set.hpp"
#include "../cpu_state.hpp"

int main() {
    Command_set *cs = Basic_Command_Set_Factory::make_basic_command_set();
    CPU_state cpu_context(52, 256);
    Memory memory(4096);
    CPU *cpu = Basic_CPU_Factory::make_basic_cpu(memory, *cs, cpu_context);
    std::ifstream in1("firmware.bin", std::ios::binary);
    Memory_Loader::preload_file(memory, in1, 0x0);
    std::ifstream in2("bin_file.bin", std::ios::binary);
    Memory_Loader::preload_file(memory, in2, 1024);
    GUIEmulator emulator(cpu, memory);
    if (!emulator.init()) return 1;
    emulator.run();
    delete cpu;
    delete cs;
    return 0;
}
