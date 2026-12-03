
#include "ha64/vm.hpp"

#include <iostream>
#include <stdexcept>
#include <algorithm>

namespace ha64
{

    VM::VM(std::size_t memory_size)
        : memory_(memory_size, 0) {}

    bool VM::load(const Bytecode &program, u64 address)
    {
        if (address > memory_.size())
            return false;

        if (program.size() > memory_.size() - address)
            return false;

        std::copy(
            program.begin(),
            program.end(),
            memory_.begin() + static_cast<std::size_t>(address));

        cpu_.pc = address;
        cpu_.halted = false;

        return true;
    }

    u32 VM::fetch32(u64 address) const
    {
        if (address > memory_.size() ||
            memory_.size() - address < 4)
        {
            throw std::runtime_error("instruction fetch out of bounds");
        }

        return static_cast<u32>(memory_[address]) |
               (static_cast<u32>(memory_[address + 1]) << 8) |
               (static_cast<u32>(memory_[address + 2]) << 16) |
               (static_cast<u32>(memory_[address + 3]) << 24);
    }

    bool VM::step()
    {
        if (cpu_.halted)
            return false;

        const u32 word = fetch32(cpu_.pc);

        // Execution is intentionally disabled until the decoder
        // and instruction semantics are formally specified.
        (void)word;

        throw std::runtime_error(
            "HA64 VM: unsupported or unimplemented instruction");
    }

    void VM::run(u64 instruction_limit)
    {
        for (u64 i = 0; i < instruction_limit && !cpu_.halted; ++i)
        {
            if (!step())
                break;
        }
    }

    const CPUState &VM::state() const
    {
        return cpu_;
    }

}
