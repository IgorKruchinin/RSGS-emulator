#include "../cpu.hpp"
#include "../memory.hpp"
#include "../Memory_Loader.hpp"
#include "../predefs.hpp"

#include "../samples/basic_cpu_factory.hpp"
#include <iostream>

int main() {
    Memory mem(1024);
    Command_set cs;
    CPU_state context(REG_NUM);
    CPU* cpu = Basic_CPU_Factory::make_basic_cpu(mem, cs, context);
    std::ifstream in("bin_file.bin", std::ios::binary);
    Memory_Loader::preload_file(mem, in, 0x0000);
    cpu->start(0x0);
    return 0;
}
