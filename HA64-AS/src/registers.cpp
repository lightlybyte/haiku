
#include "ha64/registers.hpp"

#include <charconv>
#include <cctype>

namespace ha64
{

    static bool parse_index(
        const std::string &text,
        std::size_t prefix_length,
        unsigned limit,
        u8 &result)
    {
        if (text.size() <= prefix_length)
            return false;

        unsigned value = 0;
        const char *begin = text.data() + prefix_length;
        const char *end = text.data() + text.size();

        auto [ptr, error] = std::from_chars(begin, end, value);

        if (error != std::errc{} || ptr != end || value >= limit)
            return false;

        result = static_cast<u8>(value);
        return true;
    }

    std::optional<Register> parse_register(const std::string &name)
    {
        if (name.empty())
            return std::nullopt;

        const char prefix =
            static_cast<char>(std::toupper(
                static_cast<unsigned char>(name[0])));

        u8 index = 0;

        switch (prefix)
        {
        case 'X':
            if (parse_index(name, 1, 32, index))
                return Register{RegisterBank::GPR, index};
            break;

        case 'F':
            if (parse_index(name, 1, 32, index))
                return Register{RegisterBank::FPR, index};
            break;

        case 'V':
            if (parse_index(name, 1, 32, index))
                return Register{RegisterBank::Vector, index};
            break;

        case 'P':
            if (parse_index(name, 1, 16, index))
                return Register{RegisterBank::Predicate, index};
            break;

        case 'G':
            if (parse_index(name, 1, 16, index))
                return Register{RegisterBank::Graphics, index};
            break;
        }

        return std::nullopt;
    }

    std::string register_name(Register reg)
    {
        char prefix = '?';

        switch (reg.bank)
        {
        case RegisterBank::GPR:
            prefix = 'X';
            break;
        case RegisterBank::FPR:
            prefix = 'F';
            break;
        case RegisterBank::Vector:
            prefix = 'V';
            break;
        case RegisterBank::Predicate:
            prefix = 'P';
            break;
        case RegisterBank::Graphics:
            prefix = 'G';
            break;
        }

        return std::string(1, prefix) + std::to_string(reg.index);
    }

    u64 RegisterState::read_gpr(u8 index) const
    {
        return index == 0 ? 0 : gpr.at(index);
    }

    void RegisterState::write_gpr(u8 index, u64 value)
    {
        if (index != 0)
            gpr.at(index) = value;
    }

}
