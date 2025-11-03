#include <iostream>
#include <span>
#include <sstream>
#include <vector>
#include <fstream>
#include "../command_set.hpp"
#include "../samples/basic_command_set_factory.hpp"

std::tuple<std::string, std::vector<uint32_t>> tokenize(std::string str_in) {
    std::stringstream ss(str_in);
    std::string mnemonic;
    ss >> mnemonic;
    std::vector<uint32_t> args;
    std::string token;

    while (ss >> token) {
        if (token[0] == 'r') {
            args.push_back(std::stoi(token.substr(1)));
        } else {
            args.push_back(std::stoi(token));
        }
    }
    return {mnemonic, args};

}

int main(int argc, char const **argv) {
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " [input_filename].asm " << "[output_filename]" << std::endl;
        return 0;
    }
    std::ifstream in(argv[1]);
    std::ofstream out(argv[2], std::ios::binary);
    Command_set *command_set = Basic_Command_Set_Factory::make_basic_command_set();
    const std::unordered_map<std::string, uint32_t> name_to_opcode = command_set->get_opcode_names();
    if (!in || !out) {
        std::cerr << "Error in opening file!" << std::endl;
        return 1;
    }
    std::string line;
    while (std::getline(in, line)) {
        auto [mnemonic, args] = tokenize(line);
        auto it = name_to_opcode.find(mnemonic);
        if (it == name_to_opcode.end()) {
            std::cerr << "Unknown command: " << mnemonic << std::endl;
            std::cerr << "Assembling interrupted" << std::endl;
            break;
        }
        uint32_t opcode_num = it->second;
        out.write(reinterpret_cast<const char *>(&opcode_num), sizeof(opcode_num));
        for (auto arg : args) {
            out.write(reinterpret_cast<const char *>(&arg), sizeof(arg));
        }

    }
    delete command_set;
    return 0;
}
