
#pragma once

#include "types.hpp"
#include <string>

namespace ha64
{

    class Disassembler
    {
    public:
        std::string disassemble(
            const Bytecode &code,
            u64 base_address = 0);
    };

}
