
#pragma once

#include "instruction.hpp"

#include <optional>
#include <string>
#include <vector>

namespace ha64
{

    struct InstructionDefinition
    {
        std::string mnemonic;
        InstructionFormat format;
        u8 length;
        u8 operand_count;
        bool formally_defined;
    };

    // The table is populated only with instructions whose encodings
    // have been formally approved in the HA64 specification.

    const std::vector<InstructionDefinition> &instruction_set();

    const InstructionDefinition *
    find_instruction(const std::string &mnemonic);

}
