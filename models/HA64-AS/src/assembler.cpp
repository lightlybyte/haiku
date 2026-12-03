
#include "ha64/assembler.hpp"
#include "ha64/diagnostics.hpp"
#include "ha64/isa.hpp"

#include <sstream>
#include <algorithm>
#include <cctype>

namespace ha64
{

    AssemblyResult Assembler::assemble(
        const std::string &source,
        const std::string &filename,
        const AssemblerOptions &)
    {
        AssemblyResult result;
        std::istringstream input(source);

        std::string line;
        unsigned line_number = 0;

        while (std::getline(input, line))
        {
            ++line_number;

            // Remove comments.
            const auto comment = line.find(';');
            if (comment != std::string::npos)
                line.erase(comment);

            // Ignore whitespace-only lines.
            const auto first = line.find_first_not_of(" \t\r\n");
            if (first == std::string::npos)
                continue;

            // This is a deliberate validation stub.
            // The real lexer/parser and two-pass assembler follow.
            const auto end = line.find_first_of(" \t");
            std::string mnemonic = line.substr(0, end);

            std::transform(
                mnemonic.begin(),
                mnemonic.end(),
                mnemonic.begin(),
                [](unsigned char c)
                {
                    return static_cast<char>(std::toupper(c));
                });

            if (mnemonic.back() == ':')
                continue;

            if (mnemonic[0] == '.')
                continue;

            if (!find_instruction(mnemonic))
            {
                report({Severity::Error,
                        filename,
                        line_number,
                        "instruction has no approved HA64 encoding: " + mnemonic});
            }
        }

        // No instruction encodings are approved in the initial scaffold.
        // Do not generate fake machine code.
        result.success = false;
        return result;
    }

}
