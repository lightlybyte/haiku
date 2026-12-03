
#pragma once

#include "types.hpp"
#include <array>
#include <string>
#include <optional>

namespace ha64
{

    enum class RegisterBank
    {
        GPR,
        FPR,
        Vector,
        Predicate,
        Graphics
    };

    struct Register
    {
        RegisterBank bank;
        u8 index;
    };

    std::optional<Register> parse_register(const std::string &name);
    std::string register_name(Register reg);

    struct RegisterState
    {
        std::array<u64, 32> gpr{};
        std::array<u64, 32> fpr{};
        std::array<std::array<u64, 4>, 32> vector{};
        std::array<bool, 16> predicate{};
        std::array<u64, 16> graphics{};

        u64 read_gpr(u8 index) const;
        void write_gpr(u8 index, u64 value);
    };

}
