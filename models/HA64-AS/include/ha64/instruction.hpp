
#pragma once

#include "types.hpp"
#include "registers.hpp"

#include <vector>
#include <string>

namespace ha64
{

    enum class InstructionFormat
    {
        R,
        I,
        S,
        B,
        J,
        Extended
    };

    enum class OperandType
    {
        GPR,
        FPR,
        Vector,
        Predicate,
        Graphics,
        Immediate,
        Memory,
        Label
    };

    struct Operand
    {
        OperandType type;
        i64 immediate = 0;
        Register reg{};
        std::string symbol;
    };

    struct Instruction
    {
        std::string mnemonic;
        InstructionFormat format;
        u32 word = 0;
        u64 extended_payload = 0;
        std::vector<Operand> operands;
        u8 length = 4;
    };

}
