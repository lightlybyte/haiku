
#include "ha64/disassembler.hpp"

#include <sstream>
#include <iomanip>

namespace ha64
{

    std::string Disassembler::disassemble(
        const Bytecode &code,
        u64 base_address)
    {
        std::ostringstream output;

        for (std::size_t offset = 0; offset + 3 < code.size(); offset += 4)
        {
            const u32 word =
                static_cast<u32>(code[offset]) |
                (static_cast<u32>(code[offset + 1]) << 8) |
                (static_cast<u32>(code[offset + 2]) << 16) |
                (static_cast<u32>(code[offset + 3]) << 24);

            output
                << std::hex
                << std::setfill('0')
                << std::setw(16)
                << (base_address + offset)
                << "  "
                << std::setw(8)
                << word
                << "  "
                << ".word 0x"
                << std::setw(8)
                << word
                << '\n';
        }

        if (code.size() % 4 != 0)
        {
            output << "; trailing bytes: "
                   << (code.size() % 4)
                   << '\n';
        }

        return output.str();
    }

}
