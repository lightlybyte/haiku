
#pragma once

#include "types.hpp"

#include <string>
#include <optional>

namespace ha64
{

    struct AssemblerOptions
    {
        bool emit_flat = true;
        bool emit_elf = true;
    };

    struct AssemblyResult
    {
        bool success = false;
        Bytecode flat_binary;
    };

    class Assembler
    {
    public:
        AssemblyResult assemble(
            const std::string &source,
            const std::string &filename,
            const AssemblerOptions &options);
    };

}
