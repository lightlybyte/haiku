
#include "ha64/assembler.hpp"
#include "ha64/disassembler.hpp"
#include "ha64/vm.hpp"

#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

using namespace ha64;

static Bytecode read_binary(const std::string &path)
{
    std::ifstream file(path, std::ios::binary);

    if (!file)
        throw std::runtime_error("cannot open: " + path);

    return Bytecode(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>());
}

static std::string read_text(const std::string &path)
{
    std::ifstream file(path);

    if (!file)
        throw std::runtime_error("cannot open: " + path);

    return std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>());
}

static void write_binary(
    const std::string &path,
    const Bytecode &data)
{
    std::ofstream file(path, std::ios::binary);

    if (!file)
        throw std::runtime_error("cannot write: " + path);

    file.write(
        reinterpret_cast<const char *>(data.data()),
        static_cast<std::streamsize>(data.size()));
}

static void usage()
{
    std::cout << "HA64 Toolchain\n"
                 "\n"
                 "Usage:\n"
                 "  ha64 as <input.hai|input.haiku>\n"
                 "  ha64 dis <input.hab> [base-address]\n"
                 "  ha64 run <input.hab> [memory-size]\n"
                 "\n";
}

int main(int argc, char **argv)
{
    try
    {
        if (argc < 3)
        {
            usage();
            return 1;
        }

        const std::string command = argv[1];
        const std::string input = argv[2];

        if (command == "as")
        {
            Assembler assembler;

            const auto source = read_text(input);

            auto result = assembler.assemble(
                source,
                input,
                AssemblerOptions{});

            if (!result.success)
                return 1;

            return 0;
        }

        if (command == "dis")
        {
            const auto binary = read_binary(input);

            u64 base = 0;
            if (argc >= 4)
                base = std::stoull(argv[3], nullptr, 0);

            Disassembler disassembler;
            std::cout << disassembler.disassemble(binary, base);

            return 0;
        }

        if (command == "run")
        {
            const auto binary = read_binary(input);

            std::size_t memory_size = 1024 * 1024;
            if (argc >= 4)
                memory_size = std::stoull(argv[3], nullptr, 0);

            VM vm(memory_size);

            if (!vm.load(binary))
            {
                std::cerr << "VM: program does not fit in memory\n";
                return 1;
            }

            vm.run();
            return 0;
        }

        usage();
        return 1;
    }
    catch (const std::exception &error)
    {
        std::cerr << "HA64: " << error.what() << '\n';
        return 1;
    }
}
