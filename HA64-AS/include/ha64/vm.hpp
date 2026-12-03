
#pragma once

#include "registers.hpp"
#include "types.hpp"

#include <vector>

namespace ha64
{

    struct CPUState
    {
        RegisterState registers;
        u64 pc = 0;
        u8 privilege_level = 2;
        bool halted = false;
    };

    class VM
    {
    public:
        explicit VM(std::size_t memory_size = 1024 * 1024);

        bool load(const Bytecode &program, u64 address = 0);
        bool step();
        void run(u64 instruction_limit = 1'000'000);

        const CPUState &state() const;

    private:
        CPUState cpu_;
        Bytecode memory_;

        u32 fetch32(u64 address) const;
    };

}
