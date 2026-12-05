
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using i64 = std::int64_t;

// Constants defined with .equ directive.
// Maps constant name to its resolved i64 value.
static std::map<std::string, i64> equ_constants;

// Track which constants are absolute (resolvable at assembly time)
// vs external (require linker resolution).
static std::set<std::string> equ_absolute;

static std::string lower(std::string s)
{
    for (char &c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

static std::string trim(const std::string &s)
{
    const auto a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos)
        return "";
    return s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

static i64 integer(std::string s)
{
    s = trim(s);
    bool negative = false;

    if (!s.empty() && (s[0] == '-' || s[0] == '+'))
    {
        negative = s[0] == '-';
        s.erase(s.begin());
    }

    int base = 10;
    if (s.size() > 2 && s[0] == '0' &&
        (s[1] == 'x' || s[1] == 'X'))
    {
        base = 16;
        s = s.substr(2);
    }
    else if (s.size() > 2 && s[0] == '0' &&
             (s[1] == 'b' || s[1] == 'B'))
    {
        base = 2;
        s = s.substr(2);
    }

    if (s.empty())
        throw std::runtime_error("invalid integer");

    std::size_t used = 0;
    unsigned long long value = std::stoull(s, &used, base);

    if (used != s.size())
        throw std::runtime_error("invalid integer: " + s);

    if (value > static_cast<unsigned long long>(INT64_MAX) +
                    (negative ? 1ULL : 0ULL))
        throw std::runtime_error("integer out of range");

    if (negative)
    {
        if (value == static_cast<unsigned long long>(INT64_MAX) + 1ULL)
            return INT64_MIN;
        return -static_cast<i64>(value);
    }

    return static_cast<i64>(value);
}

static std::vector<std::string> split(const std::string &s)
{
    std::vector<std::string> result;
    std::string current;
    int depth = 0;
    bool quoted = false;

    for (char c : s)
    {
        if (c == '"')
            quoted = !quoted;
        if (!quoted && c == '(')
            ++depth;
        if (!quoted && c == ')')
            --depth;

        if (c == ',' && !quoted && depth == 0)
        {
            result.push_back(trim(current));
            current.clear();
        }
        else
        {
            current += c;
        }
    }

    if (!trim(current).empty())
        result.push_back(trim(current));

    return result;
}

static std::string strip_comment(const std::string &input)
{
    bool quoted = false;

    for (std::size_t i = 0; i < input.size(); ++i)
    {
        if (input[i] == '"')
            quoted = !quoted;

        if (!quoted && (input[i] == ';' ||
                        (input[i] == '/' && i + 1 < input.size() &&
                         input[i + 1] == '/')))
        {
            return trim(input.substr(0, i));
        }
    }

    return trim(input);
}

static int reg(const std::string &input)
{
    const std::string s = lower(trim(input));

    static const std::map<std::string, int> aliases = {
        {"zero", 0}, {"ra", 1}, {"sp", 2}, {"tp", 3}, {"gp", 4}, {"t0", 5}, {"t1", 6}, {"t2", 7}, {"fp", 8}, {"s0", 8}, {"s1", 9}, {"a0", 10}, {"a1", 11}, {"a2", 12}, {"a3", 13}, {"a4", 14}, {"a5", 15}, {"a6", 16}, {"a7", 17}, {"s2", 18}, {"s3", 19}, {"s4", 20}, {"s5", 21}, {"s6", 22}, {"s7", 23}, {"s8", 24}, {"s9", 25}, {"s10", 26}, {"s11", 27}, {"t3", 28}, {"t4", 29}, {"t5", 30}, {"t6", 31}};

    if (aliases.count(s))
        return aliases.at(s);

    if (s.size() >= 2 && s[0] == 'x')
    {
        const i64 n = integer(s.substr(1));
        if (n >= 0 && n <= 31)
            return static_cast<int>(n);
    }

    throw std::runtime_error("invalid register: " + input);
}

struct Opcode
{
    int code;
    char format;
};

static const std::map<std::string, Opcode> OPCODES = {
    {"add", {0x00, 'R'}}, {"sub", {0x01, 'R'}}, {"and", {0x02, 'R'}}, {"or", {0x03, 'R'}}, {"xor", {0x04, 'R'}}, {"not", {0x05, 'R'}}, {"sll", {0x06, 'R'}}, {"srl", {0x07, 'R'}}, {"sra", {0x08, 'R'}}, {"slt", {0x09, 'R'}}, {"sltu", {0x0a, 'R'}},

    {"addi", {0x10, 'I'}},
    {"andi", {0x11, 'I'}},
    {"ori", {0x12, 'I'}},
    {"xori", {0x13, 'I'}},
    {"slli", {0x14, 'I'}},
    {"srli", {0x15, 'I'}},
    {"srai", {0x16, 'I'}},

    {"ld8", {0x20, 'I'}},
    {"ld16", {0x21, 'I'}},
    {"ld32", {0x22, 'I'}},
    {"ld64", {0x23, 'I'}},
    {"lds8", {0x24, 'I'}},
    {"lds16", {0x25, 'I'}},
    {"lds32", {0x26, 'I'}},

    {"st8", {0x28, 'S'}},
    {"st16", {0x29, 'S'}},
    {"st32", {0x2a, 'S'}},
    {"st64", {0x2b, 'S'}},

    {"beq", {0x30, 'B'}},
    {"bne", {0x31, 'B'}},
    {"blt", {0x32, 'B'}},
    {"bge", {0x33, 'B'}},
    {"bltu", {0x34, 'B'}},
    {"bgeu", {0x35, 'B'}},

    {"jal", {0x38, 'J'}},
    {"jalr", {0x39, 'I'}},

    {"ecall", {0x3a, 'Z'}},
    {"ebreak", {0x3b, 'Z'}},
    {"fence", {0x3c, 'Z'}},
    {"wfi", {0x3d, 'Z'}},
    {"mret", {0x3e, 'Z'}},
    {"sret", {0x3f, 'Z'}}};

static u32 encode_fields(int opcode, int a, int b, int c, i64 imm)
{
    return (u32(opcode) << 25) |
           (u32(a & 31) << 20) |
           (u32(b & 31) << 15) |
           (u32(c & 31) << 10) |
           (u32(imm) & 0x7fff);
}

static void put32(std::vector<u8> &out, u32 value)
{
    for (int i = 0; i < 4; ++i)
        out.push_back(static_cast<u8>(value >> (i * 8)));
}

static void put_value(std::vector<u8> &out, u64 value, int width)
{
    for (int i = 0; i < width; ++i)
        out.push_back(static_cast<u8>(value >> (i * 8)));
}

static u32 get32(const std::vector<u8> &data, std::size_t pos)
{
    if (pos + 4 > data.size())
        throw std::runtime_error("truncated instruction");

    return u32(data[pos]) |
           (u32(data[pos + 1]) << 8) |
           (u32(data[pos + 2]) << 16) |
           (u32(data[pos + 3]) << 24);
}

static void patch32(std::vector<u8> &data, std::size_t pos, u32 value)
{
    if (pos + 4 > data.size())
        throw std::runtime_error("relocation outside section");

    for (int i = 0; i < 4; ++i)
        data[pos + i] = static_cast<u8>(value >> (i * 8));
}

struct Section
{
    std::string name;
    std::vector<u8> bytes;
};

struct Symbol
{
    std::string name;
    std::string section;
    u64 offset = 0;
    bool global = false;
};

struct Relocation
{
    std::string section;
    std::string symbol;
    u64 offset = 0;
    i64 addend = 0;
    int type = 0; // 1 = B15, 2 = J20
};

struct Object
{
    std::vector<Section> sections;
    std::vector<Symbol> symbols;
    std::vector<Relocation> relocations;
};

static Section &get_section(Object &object, const std::string &name)
{
    for (auto &s : object.sections)
        if (s.name == name)
            return s;

    object.sections.push_back({name, {}});
    return object.sections.back();
}

static std::vector<std::string> read_lines(const fs::path &path)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("cannot open " + path.string());

    std::vector<std::string> lines;
    std::string line;

    while (std::getline(file, line))
        lines.push_back(line);

    return lines;
}

struct SourceLine
{
    int number = 0;
    std::string text;
    std::string section;
    u64 offset = 0;
};

struct PendingRelocation
{
    std::string section;
    std::string symbol;
    u64 offset = 0;
    int type = 0;
};

static std::pair<i64, std::string> parse_memory_operand(
    const std::string &text,
    const std::map<std::string, std::pair<std::string, u64>> &symbols,
    const std::string &current_section,
    bool &is_symbol)
{
    const auto left = text.find('(');
    const auto right = text.find(')');

    if (left == std::string::npos || right == std::string::npos ||
        right < left)
        throw std::runtime_error("expected offset(base)");

    const std::string offset = trim(text.substr(0, left));
    const std::string base = trim(text.substr(left + 1, right - left - 1));

    is_symbol = false;

    if (offset.empty())
        return {0, base};

    auto it = symbols.find(offset);
    if (it != symbols.end())
    {
        if (it->second.first != current_section)
            throw std::runtime_error("cross-section data address needs a relocation");
        is_symbol = true;
        return {static_cast<i64>(it->second.second), base};
    }

    return {integer(offset), base};
}

static i64 evaluate_expression(const std::string &expr,
    const std::map<std::string, std::pair<std::string, u64>> &symbols,
    const std::string &current_section)
{
    // First, try to resolve as a bare .equ constant name
    auto eq = equ_constants.find(expr);
    if (eq != equ_constants.end())
    {
        if (equ_absolute.count(expr))
            return eq->second;
        // Absolute constant - may need relocation if used in immediate
        return eq->second;
    }

    // Try integer parsing
    try
    {
        return integer(expr);
    }
    catch (...)
    {
        // Not a bare integer - may be a symbol or complex expression
    }

    // Try to find as a symbol in the current section
    auto sym_it = symbols.find(expr);
    if (sym_it != symbols.end() && sym_it->second.first == current_section)
    {
        return static_cast<i64>(sym_it->second.second);
    }

    // Try as a global symbol (cross-section)
    for (const auto &sym : symbols)
    {
        if (sym.first == expr)
        {
            return static_cast<i64>(sym.second.second);
        }
    }

    // Try as a .equ constant (may be external)
    auto eq2 = equ_constants.find(expr);
    if (eq2 != equ_constants.end())
    {
        return eq2->second;
    }

    // If we get here, the expression is unresolved
    throw std::runtime_error("unresolved expression: " + expr);
}

static void assemble(const fs::path &input, const fs::path &output)
{
    const auto lines = read_lines(input);

    std::map<std::string, u64> section_sizes;
    std::map<std::string, std::pair<std::string, u64>> symbols;
    std::set<std::string> globals;
    std::vector<SourceLine> instructions;

    std::string current = ".text";
    section_sizes[current] = 0;

    // Pass one: section sizes, labels and instruction locations.
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        std::string s = strip_comment(lines[i]);
        if (s.empty())
            continue;

        if (s.back() == ':' && s.find_first_of(" \t") == std::string::npos)
        {
            const std::string label = s.substr(0, s.size() - 1);
            if (symbols.count(label))
                throw std::runtime_error("line " + std::to_string(i + 1) +
                                         ": duplicate label " + label);

            symbols[label] = {current, section_sizes[current]};
            continue;
        }

        if (s[0] == '.')
        {
            const auto space = s.find_first_of(" \t");
            const std::string directive = lower(s.substr(0, space));
            const std::string operand = space == std::string::npos
                                            ? ""
                                            : trim(s.substr(space + 1));

            if (directive == ".text" || directive == ".data" ||
                directive == ".rodata" || directive == ".bss")
            {
                current = directive;
                section_sizes[current] += 0;
            }
            else if (directive == ".section")
            {
                if (operand.empty())
                    throw std::runtime_error("missing section name");
                current = operand;
                section_sizes[current] += 0;
            }
            else if (directive == ".global" || directive == ".globl")
            {
                for (const auto &name : split(operand))
                    globals.insert(name);
            }
            else if (directive == ".align" || directive == ".balign")
            {
                const u64 alignment = static_cast<u64>(integer(operand));
                if (!alignment || (alignment & (alignment - 1)))
                    throw std::runtime_error("alignment must be a power of two");
                section_sizes[current] =
                    (section_sizes[current] + alignment - 1) & ~(alignment - 1);
            }
            else if (directive == ".zero" || directive == ".space")
            {
                const i64 count = integer(operand);
                if (count < 0)
                    throw std::runtime_error("negative space size");
                section_sizes[current] += static_cast<u64>(count);
            }
            else if (directive == ".byte" || directive == ".half" ||
                     directive == ".hword" || directive == ".word" ||
                     directive == ".dword" || directive == ".quad")
            {
                int width = directive == ".byte" ? 1 : (directive == ".half" || directive == ".hword") ? 2
                                                   : directive == ".word"                              ? 4
                                                                                                       : 8;
                section_sizes[current] += width * split(operand).size();
            }
            else if (directive == ".ascii" || directive == ".asciz")
            {
                if (operand.size() < 2 || operand.front() != '"' ||
                    operand.back() != '"')
                    throw std::runtime_error("expected quoted string");
                section_sizes[current] += operand.size() - 2 +
                                          (directive == ".asciz" ? 1 : 0);
            }
            else if (directive == ".equ")
            {
                const auto parts = split(operand);
                if (parts.size() != 2)
                    throw std::runtime_error("line " + std::to_string(i + 1) +
                                             ": .equ expects NAME, VALUE");
                if (equ_constants.count(parts[0]))
                    throw std::runtime_error("line " + std::to_string(i + 1) +
                                             ": duplicate constant " + parts[0]);
                equ_constants[parts[0]] = integer(parts[1]);
                equ_absolute.insert(parts[0]);
            }
            else
            {
                throw std::runtime_error("line " + std::to_string(i + 1) +
                                         ": unsupported directive " + directive);
            }

            continue;
        }

        if (section_sizes[current] & 3)
            throw std::runtime_error("line " + std::to_string(i + 1) +
                                     ": instruction is not four-byte aligned");

        instructions.push_back({static_cast<int>(i + 1), s, current, section_sizes[current]});

        section_sizes[current] += 4;
    }

    Object object;

    for (const auto &entry : section_sizes)
        get_section(object, entry.first).bytes.resize(static_cast<std::size_t>(entry.second), 0);

    for (const auto &entry : symbols)
    {
        object.symbols.push_back({entry.first, entry.second.first, entry.second.second,
                                  globals.count(entry.first) != 0});
    }

    for (const auto &name : globals)
    {
        if (!symbols.count(name))
            object.symbols.push_back({name, "UND", 0, true});
    }

    std::map<std::string, u64> cursors;
    current = ".text";

    // Pass two: emit data and machine instructions.
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        std::string s = strip_comment(lines[i]);
        if (s.empty())
            continue;

        if (s.back() == ':' && s.find_first_of(" \t") == std::string::npos)
            continue;

        if (s[0] == '.')
        {
            const auto space = s.find_first_of(" \t");
            const std::string directive = lower(s.substr(0, space));
            const std::string operand = space == std::string::npos
                                            ? ""
                                            : trim(s.substr(space + 1));

            if (directive == ".text" || directive == ".data" ||
                directive == ".rodata" || directive == ".bss")
            {
                current = directive;
                continue;
            }

            if (directive == ".section")
            {
                current = operand;
                continue;
            }

            if (directive == ".global" || directive == ".globl")
                continue;
            if (directive == ".equ")
                continue;

            auto &bytes = get_section(object, current).bytes;
            u64 &cursor = cursors[current];

            if (directive == ".align" || directive == ".balign")
            {
                const u64 alignment = static_cast<u64>(integer(operand));
                cursor = (cursor + alignment - 1) & ~(alignment - 1);
                continue;
            }

            if (directive == ".zero" || directive == ".space")
            {
                cursor += static_cast<u64>(integer(operand));
                continue;
            }

            if (directive == ".ascii" || directive == ".asciz")
            {
                for (std::size_t n = 1; n + 1 < operand.size(); ++n)
                    bytes.at(static_cast<std::size_t>(cursor++)) =
                        static_cast<u8>(operand[n]);

                if (directive == ".asciz")
                    bytes.at(static_cast<std::size_t>(cursor++)) = 0;
                continue;
            }

            const int width = directive == ".byte" ? 1 : (directive == ".half" || directive == ".hword") ? 2
                                                     : directive == ".word"                              ? 4
                                                                                                         : 8;

            for (const auto &value : split(operand))
            {
                const u64 v = static_cast<u64>(integer(value));
                for (int n = 0; n < width; ++n)
                    bytes.at(static_cast<std::size_t>(cursor++)) =
                        static_cast<u8>(v >> (n * 8));
            }

            continue;
        }

        const auto found = std::find_if(
            instructions.begin(), instructions.end(),
            [&](const SourceLine &line)
            {
                return line.number == static_cast<int>(i + 1);
            });

        if (found == instructions.end())
            throw std::runtime_error("internal source-pass mismatch");

        const std::string sec = found->section;
        const std::size_t pos = static_cast<std::size_t>(found->offset);
        auto &bytes = get_section(object, sec).bytes;

        const auto space = s.find_first_of(" \t");
        const std::string mnemonic = lower(s.substr(0, space));
        const std::string operand_text = space == std::string::npos
                                             ? ""
                                             : trim(s.substr(space + 1));

        auto opcode_it = OPCODES.find(mnemonic);
        if (opcode_it == OPCODES.end())
            throw std::runtime_error("line " + std::to_string(i + 1) +
                                     ": unknown instruction " + mnemonic);

        const Opcode op = opcode_it->second;
        const auto args = split(operand_text);

        auto symbol_value = [&](const std::string &value, int relocation_type,
                                u32 &word) -> i64
        {
            auto it = symbols.find(value);

            if (it == symbols.end())
            {
                try
                {
                    return integer(value);
                }
                catch (...)
                {
                    object.relocations.push_back({sec, value, static_cast<u64>(pos), 0, relocation_type});
                    return 0;
                }
            }

            if (it->second.first != sec)
                throw std::runtime_error("cross-section local symbol reference: " + value);

            return static_cast<i64>(it->second.second);
        };

        int rd = 0, rs1 = 0, rs2 = 0;
        i64 imm = 0;
        u32 word = 0;

        if (op.format == 'R')
        {
            if (mnemonic == "not")
            {
                if (args.size() != 2)
                    throw std::runtime_error("NOT expects rd, rs1");
                rd = reg(args[0]);
                rs1 = reg(args[1]);
            }
            else
            {
                if (args.size() != 3)
                    throw std::runtime_error(mnemonic + " expects rd, rs1, rs2");
                rd = reg(args[0]);
                rs1 = reg(args[1]);
                rs2 = reg(args[2]);
            }

            word = encode_fields(op.code, rd, rs1, rs2, 0);
        }
        else if (op.format == 'I' && mnemonic == "jalr")
        {
            if (args.size() != 2)
                throw std::runtime_error("JALR expects rd, offset(rs1)");

            rd = reg(args[0]);
            bool symbolic = false;
            auto mem = parse_memory_operand(
                args[1], symbols, sec, symbolic);
            rs1 = reg(mem.second);
            imm = mem.first;

            if (symbolic)
                throw std::runtime_error("symbolic JALR offsets are not supported");

            if (imm < -16384 || imm > 16383)
                throw std::runtime_error("JALR immediate outside signed 15-bit range");

            word = encode_fields(op.code, rd, rs1, 0, imm);
        }
        else if (op.format == 'I' &&
                 op.code >= 0x10 && op.code <= 0x16)
        {
            if (args.size() != 3)
                throw std::runtime_error(mnemonic + " expects rd, rs1, immediate");

            rd = reg(args[0]);
            rs1 = reg(args[1]);

            try
            {
                // First try to evaluate the expression, which resolves .equ constants
                imm = evaluate_expression(args[2], symbols, sec);
            }
            catch (...)
            {
                throw std::runtime_error("immediate must be a numeric constant");
            }

            if (op.code >= 0x11 && op.code <= 0x13)
            {
                if (imm < 0 || imm > 32767)
                    throw std::runtime_error("logical immediate must be 0..32767");
            }
            else if (op.code >= 0x14)
            {
                if (imm < 0 || imm > 63)
                    throw std::runtime_error("shift immediate must be 0..63");
            }
            else if (imm < -16384 || imm > 16383)
            {
                throw std::runtime_error("ADDI immediate outside signed 15-bit range");
            }

            word = encode_fields(op.code, rd, rs1, 0, imm);
        }
        else if (op.format == 'I')
        {
            if (args.size() != 2)
                throw std::runtime_error(mnemonic + " expects rd, offset(rs1)");

            rd = reg(args[0]);
            bool symbolic = false;
            auto mem = parse_memory_operand(args[1], symbols, sec, symbolic);
            rs1 = reg(mem.second);
            imm = mem.first;

            if (symbolic)
                throw std::runtime_error("symbolic load offsets are not supported");

            if (imm < -16384 || imm > 16383)
                throw std::runtime_error("load offset outside signed 15-bit range");

            word = encode_fields(op.code, rd, rs1, 0, imm);
        }
        else if (op.format == 'S')
        {
            if (args.size() != 2)
                throw std::runtime_error(mnemonic + " expects rs2, offset(rs1)");

            rs2 = reg(args[0]);
            bool symbolic = false;
            auto mem = parse_memory_operand(args[1], symbols, sec, symbolic);
            rs1 = reg(mem.second);
            imm = mem.first;

            if (symbolic)
                throw std::runtime_error("symbolic store offsets are not supported");

            if (imm < -16384 || imm > 16383)
                throw std::runtime_error("store offset outside signed 15-bit range");

            word = (u32(op.code) << 25) |
                   (u32(rs1) << 20) |
                   (u32(rs2) << 15) |
                   (u32(imm) & 0x7fff);
        }
        else if (op.format == 'B')
        {
            if (args.size() != 3)
                throw std::runtime_error(mnemonic + " expects rs1, rs2, target");

            rs1 = reg(args[0]);
            rs2 = reg(args[1]);

            auto it = symbols.find(args[2]);

            if (it == symbols.end())
            {
                object.relocations.push_back({sec, args[2], static_cast<u64>(pos), 0, 1});
            }
            else
            {
                if (it->second.first != sec)
                    throw std::runtime_error("branch target must be in the same section");

                imm = static_cast<i64>(it->second.second) -
                      static_cast<i64>(pos);

                if ((imm & 3) || imm < -16384 || imm > 16383)
                    throw std::runtime_error("branch displacement out of range or unaligned");
            }

            word = (u32(op.code) << 25) |
                   (u32(rs1) << 20) |
                   (u32(rs2) << 15) |
                   (u32(imm) & 0x7fff);
        }
        else if (op.format == 'J')
        {
            if (args.size() != 2)
                throw std::runtime_error("JAL expects rd, target");

            rd = reg(args[0]);
            auto it = symbols.find(args[1]);

            if (it == symbols.end())
            {
                object.relocations.push_back({sec, args[1], static_cast<u64>(pos), 0, 2});
            }
            else
            {
                if (it->second.first != sec)
                    throw std::runtime_error("JAL target must be in the same section");

                imm = static_cast<i64>(it->second.second) -
                      static_cast<i64>(pos);

                if ((imm & 3) || imm < -(1 << 19) ||
                    imm > ((1 << 19) - 1))
                    throw std::runtime_error("JAL displacement out of range or unaligned");
            }

            word = (u32(op.code) << 25) |
                   (u32(rd) << 20) |
                   (u32(imm) & 0xfffff);
        }
        else if (op.format == 'Z')
        {
            if (!args.empty())
                throw std::runtime_error(mnemonic + " takes no operands");
            word = u32(op.code) << 25;
        }

        patch32(bytes, pos, word);
    }

    // HAO1: simple, deterministic, line-oriented relocatable object format.
    std::ofstream out(output);
    if (!out)
        throw std::runtime_error("cannot create object file");

    out << "HAO1\n";

    for (const auto &s : object.sections)
    {
        out << "SECTION " << std::quoted(s.name) << " "
            << s.bytes.size() << "\n";
        out << "BYTES ";
        for (u8 b : s.bytes)
            out << std::hex << std::setw(2) << std::setfill('0')
                << static_cast<unsigned>(b);
        out << std::dec << "\n";
    }

    for (const auto &s : object.symbols)
    {
        out << "SYMBOL " << std::quoted(s.name) << " "
            << std::quoted(s.section) << " " << s.offset << " "
            << (s.global ? 1 : 0) << "\n";
    }

    for (const auto &r : object.relocations)
    {
        out << "RELOC " << std::quoted(r.section) << " "
            << std::quoted(r.symbol) << " " << r.offset << " "
            << r.type << " " << r.addend << "\n";
    }

    out << "END\n";
}

static Object read_object(const fs::path &path)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("cannot open object " + path.string());

    std::string line;
    if (!std::getline(in, line) || line != "HAO1")
        throw std::runtime_error("invalid HAO1 object: " + path.string());

    Object object;
    Section *current = nullptr;

    while (std::getline(in, line))
    {
        std::istringstream stream(line);
        std::string tag;
        stream >> tag;

        if (tag == "END")
            break;

        if (tag == "SECTION")
        {
            std::string name;
            u64 size;
            stream >> std::quoted(name) >> size;
            object.sections.push_back({name, {}});
            current = &object.sections.back();
            current->bytes.reserve(static_cast<std::size_t>(size));
        }
        else if (tag == "BYTES")
        {
            std::string hex;
            stream >> hex;
            if (!current)
                throw std::runtime_error("BYTES without SECTION");
            if (hex.size() % 2)
                throw std::runtime_error("invalid object byte string");

            for (std::size_t i = 0; i < hex.size(); i += 2)
                current->bytes.push_back(static_cast<u8>(
                    std::stoul(hex.substr(i, 2), nullptr, 16)));
        }
        else if (tag == "SYMBOL")
        {
            Symbol s;
            int global;
            stream >> std::quoted(s.name) >> std::quoted(s.section) >> s.offset >> global;
            s.global = global != 0;
            object.symbols.push_back(s);
        }
        else if (tag == "RELOC")
        {
            Relocation r;
            stream >> std::quoted(r.section) >> std::quoted(r.symbol) >> r.offset >> r.type >> r.addend;
            object.relocations.push_back(r);
        }
        else if (!tag.empty())
        {
            throw std::runtime_error("unknown object record: " + tag);
        }
    }

    for (const auto &s : object.sections)
    {
        (void)s;
    }

    return object;
}

static std::vector<std::string> SECTION_ORDER = {
    ".text", ".rodata", ".data", ".bss"};

struct LinkedObject
{
    Object object;
    std::map<std::string, u64> section_offsets;
};

static void link_objects(
    const std::vector<fs::path> &inputs,
    const fs::path &output,
    const fs::path &script)
{
    if (inputs.empty())
        throw std::runtime_error("no input object files");

    std::vector<LinkedObject> objects;

    for (const auto &path : inputs)
    {
        LinkedObject item;
        item.object = read_object(path);
        objects.push_back(std::move(item));
    }

    Object merged;
    std::map<std::string, std::pair<std::string, u64>> globals;

    // Establish deterministic section ordering.
    std::set<std::string> section_names;
    for (const auto &item : objects)
        for (const auto &s : item.object.sections)
            section_names.insert(s.name);

    std::vector<std::string> ordered;
    for (const auto &name : SECTION_ORDER)
        if (section_names.erase(name))
            ordered.push_back(name);

    for (const auto &name : section_names)
        ordered.push_back(name);

    // Concatenate each input object's matching sections.
    for (const auto &name : ordered)
    {
        Section &destination = get_section(merged, name);

        for (auto &item : objects)
        {
            for (const auto &source : item.object.sections)
            {
                if (source.name != name)
                    continue;

                item.section_offsets[name] = destination.bytes.size();

                destination.bytes.insert(
                    destination.bytes.end(),
                    source.bytes.begin(),
                    source.bytes.end());
            }

            if (!item.section_offsets.count(name))
                item.section_offsets[name] = 0;
        }
    }

    // Collect global definitions.
    for (const auto &item : objects)
    {
        for (const auto &symbol : item.object.symbols)
        {
            if (!symbol.global || symbol.section == "UND")
                continue;

            if (globals.count(symbol.name))
                throw std::runtime_error(
                    "duplicate global symbol: " + symbol.name);

            globals[symbol.name] = {
                symbol.section,
                item.section_offsets.at(symbol.section) + symbol.offset};
        }
    }

    // Calculate section addresses in the final image.
    std::map<std::string, u64> section_bases;
    u64 image_size = 0;

    for (const auto &s : merged.sections)
    {
        section_bases[s.name] = image_size;
        image_size += s.bytes.size();
    }

    // Apply relocations.
    for (const auto &item : objects)
    {
        for (const auto &reloc : item.object.relocations)
        {
            auto symbol = globals.find(reloc.symbol);

            if (symbol == globals.end())
                throw std::runtime_error(
                    "undefined external symbol: " + reloc.symbol);

            const u64 target =
                section_bases.at(symbol->second.first) +
                symbol->second.second +
                static_cast<u64>(reloc.addend);

            const u64 patch_offset =
                item.section_offsets.at(reloc.section) + reloc.offset;

            Section &destination = get_section(merged, reloc.section);

            const i64 displacement =
                static_cast<i64>(target) -
                static_cast<i64>(section_bases.at(reloc.section) +
                                 patch_offset);

            u32 word = get32(destination.bytes,
                             static_cast<std::size_t>(patch_offset));

            if ((displacement & 3) != 0)
                throw std::runtime_error("unaligned relocation target");

            if (reloc.type == 1)
            {
                if (displacement < -16384 || displacement > 16383)
                    throw std::runtime_error("B-type relocation out of range");

                word = (word & ~0x7fffu) |
                       (static_cast<u32>(displacement) & 0x7fff);
            }
            else if (reloc.type == 2)
            {
                if (displacement < -(1 << 19) ||
                    displacement > ((1 << 19) - 1))
                    throw std::runtime_error("J-type relocation out of range");

                word = (word & ~0xfffffu) |
                       (static_cast<u32>(displacement) & 0xfffff);
            }
            else
            {
                throw std::runtime_error("unknown relocation type");
            }

            patch32(destination.bytes,
                    static_cast<std::size_t>(patch_offset), word);
        }
    }

    u64 load_base = 0;
    std::string entry_name = "_start";

    if (!script.empty())
    {
        std::ifstream file(script);
        if (!file)
            throw std::runtime_error("cannot open linker script");

        std::string line;
        while (std::getline(file, line))
        {
            line = trim(line);

            if (line.empty() || line[0] == '#')
                continue;

            const auto equals = line.find('=');
            if (equals == std::string::npos)
                throw std::runtime_error(
                    "linker script syntax: KEY = VALUE");

            const std::string key = lower(trim(line.substr(0, equals)));
            const std::string value = trim(line.substr(equals + 1));

            if (key == "base")
                load_base = static_cast<u64>(integer(value));
            else if (key == "entry")
                entry_name = value;
            else
                throw std::runtime_error("unknown linker script key: " + key);
        }
    }

    auto entry = globals.find(entry_name);
    if (entry == globals.end())
        throw std::runtime_error(
            "entry symbol is not defined globally: " + entry_name);

    const u64 entry_offset =
        section_bases.at(entry->second.first) +
        entry->second.second;

    if (entry_offset & 3)
        throw std::runtime_error("entry point is not four-byte aligned");

    std::vector<u8> image;
    image.reserve(static_cast<std::size_t>(image_size));

    for (const auto &s : merged.sections)
        image.insert(image.end(), s.bytes.begin(), s.bytes.end());

    std::ofstream out(output, std::ios::binary);
    if (!out)
        throw std::runtime_error("cannot create executable image");

    // HAE1 header:
    // magic[4], load_base[8], entry_offset[8], image_size[8].
    out.write("HAE1", 4);

    auto write64 = [&](u64 value)
    {
        for (int i = 0; i < 8; ++i)
            out.put(static_cast<char>(value >> (i * 8)));
    };

    write64(load_base);
    write64(entry_offset);
    write64(image_size);

    if (!image.empty())
        out.write(
            reinterpret_cast<const char *>(image.data()),
            static_cast<std::streamsize>(image.size()));
}

static void copy_image(
    const fs::path &input,
    const fs::path &output,
    const std::string &format)
{
    std::ifstream in(input, std::ios::binary);
    if (!in)
        throw std::runtime_error("cannot open input image");

    std::vector<u8> data(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>());

    if (data.size() < 28 ||
        std::string(data.begin(), data.begin() + 4) != "HAE1")
        throw std::runtime_error("input is not a valid HAE1 image");

    auto read64 = [&](std::size_t offset) -> u64
    {
        u64 value = 0;
        for (int i = 0; i < 8; ++i)
            value |= u64(data[offset + i]) << (i * 8);
        return value;
    };

    const u64 image_size = read64(20);

    if (image_size != data.size() - 28)
        throw std::runtime_error("HAE1 image size does not match its header");

    std::ofstream out(output, std::ios::binary);
    if (!out)
        throw std::runtime_error("cannot create output file");

    if (format == "binary" || format == "bin")
    {
        out.write(
            reinterpret_cast<const char *>(data.data() + 28),
            static_cast<std::streamsize>(image_size));
    }
    else if (format == "hae1")
    {
        out.write(
            reinterpret_cast<const char *>(data.data()),
            static_cast<std::streamsize>(data.size()));
    }
    else
    {
        throw std::runtime_error("unsupported objcopy format: " + format);
    }
}

static std::string register_name(int n)
{
    return "X" + std::to_string(n);
}

static i64 sign_extend(u32 value, int bits)
{
    const u32 sign = u32(1) << (bits - 1);
    const u32 mask = (u32(1) << bits) - 1;
    value &= mask;
    return static_cast<i64>((value ^ sign) - sign);
}

static std::string decode_instruction(u32 word)
{
    const int opcode = static_cast<int>(word >> 25);
    const int rd = static_cast<int>((word >> 20) & 31);
    const int rs1 = static_cast<int>((word >> 15) & 31);
    const int rs2 = static_cast<int>((word >> 10) & 31);

    const i64 imm15 = sign_extend(word, 15);
    const i64 imm20 = sign_extend(word, 20);

    std::string mnemonic;

    for (const auto &item : OPCODES)
    {
        if (item.second.code == opcode)
        {
            mnemonic = item.first;
            break;
        }
    }

    if (mnemonic.empty())
        return "ILLEGAL";

    const char format = OPCODES.at(mnemonic).format;
    std::ostringstream out;
    out << mnemonic;

    if (format == 'R')
    {
        if ((word & 0x3ff) != 0)
            return "ILLEGAL";

        if (mnemonic == "not")
        {
            if (rs2 != 0)
                return "ILLEGAL";

            out << " " << register_name(rd)
                << ", " << register_name(rs1);
        }
        else
        {
            out << " " << register_name(rd)
                << ", " << register_name(rs1)
                << ", " << register_name(rs2);
        }
    }
    else if (format == 'I')
    {
        if (opcode >= 0x10 && opcode <= 0x13)
        {
            out << " " << register_name(rd)
                << ", " << register_name(rs1)
                << ", " << (word & 0x7fff);
        }
        else if (opcode >= 0x14 && opcode <= 0x16)
        {
            if ((word & 0x7fc0) != 0)
                return "ILLEGAL";

            out << " " << register_name(rd)
                << ", " << register_name(rs1)
                << ", " << (word & 63);
        }
        else
        {
            out << " " << register_name(rd)
                << ", " << imm15
                << "(" << register_name(rs1) << ")";
        }
    }
    else if (format == 'S')
    {
        out << " " << register_name(rs2)
            << ", " << imm15
            << "(" << register_name((word >> 20) & 31) << ")";
    }
    else if (format == 'B')
    {
        if ((imm15 & 3) != 0)
            return "ILLEGAL";

        out << " " << register_name((word >> 20) & 31)
            << ", " << register_name((word >> 15) & 31)
            << ", " << imm15;
    }
    else if (format == 'J')
    {
        if ((imm20 & 3) != 0)
            return "ILLEGAL";

        out << " " << register_name(rd) << ", " << imm20;
    }
    else if (format == 'Z')
    {
        if ((word & 0x1ffffff) != 0)
            return "ILLEGAL";
    }

    return out.str();
}

static void disassemble(
    const fs::path &input,
    bool raw,
    u64 base)
{
    std::ifstream in(input, std::ios::binary);
    if (!in)
        throw std::runtime_error("cannot open input");

    std::vector<u8> data(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>());

    std::size_t start = 0;

    if (!raw)
    {
        if (data.size() < 28 ||
            std::string(data.begin(), data.begin() + 4) != "HAE1")
            throw std::runtime_error(
                "expected HAE1 executable; use -b for raw binary");

        u64 load_base = 0;
        for (int i = 0; i < 8; ++i)
            load_base |= u64(data[4 + i]) << (i * 8);

        base += load_base;
        start = 28;
    }

    std::size_t offset = start;

    while (offset + 4 <= data.size())
    {
        const u32 word = get32(data, offset);
        const u64 address = base + (offset - start);

        std::cout << std::hex << std::setw(16)
                  << std::setfill('0') << address
                  << "  " << std::setw(8) << word
                  << "  ";

        const int major = static_cast<int>(word >> 25);

        if (major == 0x7f)
        {
            std::cout << "ILLEGAL_EXTENDED";
            if (offset + 8 <= data.size())
            {
                const u32 payload = get32(data, offset + 4);
                std::cout << " payload=0x"
                          << std::setw(8) << payload;
                offset += 8;
            }
            else
            {
                std::cout << " TRUNCATED";
                offset += 4;
            }
        }
        else
        {
            std::cout << decode_instruction(word);
            offset += 4;
        }

        std::cout << "\n";
    }

    if (offset != data.size())
        std::cerr << "warning: trailing bytes are not a complete instruction\n";
}

static std::string argument_value(
    int &index,
    int argc,
    char **argv,
    const std::string &option)
{
    if (index + 1 >= argc)
        throw std::runtime_error("missing value after " + option);

    return argv[++index];
}

static void print_help(const std::string &tool)
{
    if (tool == "ha64-as")
    {
        std::cout << "HA64 assembler\n"
                     "Usage: ha64-as [options] input.hai\n"
                     "  -f FORMAT       Object format (hao)\n"
                     "  -o FILE         Output object file\n"
                     "  -h, --help      Show help\n";
    }
    else if (tool == "ha64-ld")
    {
        std::cout << "HA64 linker\n"
                     "Usage: ha64-ld [options] object.o...\n"
                     "  -T FILE         Linker script\n"
                     "  -o FILE         Output executable\n"
                     "  -h, --help      Show help\n";
    }
    else if (tool == "ha64-objcopy")
    {
        std::cout << "HA64 object copier\n"
                     "Usage: ha64-objcopy -O FORMAT input output\n"
                     "  -O FORMAT       binary or hae1\n";
    }
    else
    {
        std::cout << "HA64 disassembler\n"
                     "Usage: ha64-disas [options] input\n"
                     "  -b              Input is raw binary\n"
                     "  --base ADDRESS  Display base address\n";
    }
}

int main(int argc, char **argv)
{
    try
    {
        std::string tool = lower(
            fs::path(argv[0]).stem().string());

        if (argc < 2)
        {
            print_help(tool);
            return 2;
        }

        std::string output;
        std::string format = "hao";
        fs::path script;
        std::vector<fs::path> inputs;
        bool raw = false;
        u64 base = 0;

        for (int i = 1; i < argc; ++i)
        {
            const std::string arg = argv[i];

            if (arg == "-h" || arg == "--help")
            {
                print_help(tool);
                return 0;
            }
            else if (arg == "-o" || arg == "--output")
            {
                output = argument_value(i, argc, argv, arg);
            }
            else if (arg == "-f" || arg == "--format")
            {
                format = lower(argument_value(i, argc, argv, arg));
            }
            else if (arg == "-T" || arg == "--script")
            {
                script = argument_value(i, argc, argv, arg);
            }
            else if (arg == "-O")
            {
                format = lower(argument_value(i, argc, argv, arg));
            }
            else if (arg == "-b" || arg == "--binary")
            {
                raw = true;
            }
            else if (arg == "--base")
            {
                base = static_cast<u64>(
                    integer(argument_value(i, argc, argv, arg)));
            }
            else if (arg == "-I" || arg == "-D")
            {
                // Accepted NASM-style options are deliberately not
                // silently ignored: preprocessing is not implemented yet.
                throw std::runtime_error(
                    arg + " preprocessing support is not implemented");
            }
            else if (!arg.empty() && arg[0] == '-')
            {
                throw std::runtime_error("unknown option: " + arg);
            }
            else
            {
                inputs.emplace_back(arg);
            }
        }

        if (tool == "ha64-as")
        {
            if (inputs.size() != 1 || output.empty())
                throw std::runtime_error(
                    "usage: ha64-as -f hao -o output.o input.hai");

            if (format != "hao")
                throw std::runtime_error("only the hao object format is supported");

            assemble(inputs[0], output);
        }
        else if (tool == "ha64-ld")
        {
            if (inputs.empty() || output.empty())
                throw std::runtime_error(
                    "usage: ha64-ld [-T script] -o output.hae objects...");

            link_objects(inputs, output, script);
        }
        else if (tool == "ha64-objcopy")
        {
            if (inputs.size() != 2)
                throw std::runtime_error(
                    "usage: ha64-objcopy -O binary input.hae output.bin");

            copy_image(inputs[0], inputs[1], format);
        }
        else if (tool == "ha64-disas")
        {
            if (inputs.size() != 1)
                throw std::runtime_error(
                    "usage: ha64-disas [-b] [--base address] input");

            disassemble(inputs[0], raw, base);
        }
        else
        {
            throw std::runtime_error("unknown tool name: " + tool);
        }

        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "ha64: error: " << error.what() << "\n";
        return 1;
    }
}
