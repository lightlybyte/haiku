
#include "ha64/isa.hpp"

namespace ha64
{

    const std::vector<InstructionDefinition> &instruction_set()
    {
        static const std::vector<InstructionDefinition> definitions = {
            // Add an instruction here only after its encoding,
            // operands and execution semantics are specified.
        };

        return definitions;
    }

    const InstructionDefinition *
    find_instruction(const std::string &mnemonic)
    {
        for (const auto &instruction : instruction_set())
        {
            if (instruction.mnemonic == mnemonic)
                return &instruction;
        }

        return nullptr;
    }

}
