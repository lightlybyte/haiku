
#pragma once

#include <cstdint>
#include <vector>
#include <stdexcept>

namespace ha64
{

    enum class MemoryFault
    {
        Unmapped,
        Misaligned,
        PermissionDenied
    };

    class MemoryException : public std::runtime_error
    {
    public:
        MemoryException(MemoryFault fault, const char *message)
            : std::runtime_error(message), fault_(fault) {}

        MemoryFault fault() const noexcept
        {
            return fault_;
        }

    private:
        MemoryFault fault_;
    };

    class Memory
    {
    public:
        explicit Memory(std::uint64_t size);

        std::uint8_t read8(std::uint64_t address) const;
        std::uint16_t read16(std::uint64_t address) const;
        std::uint32_t read32(std::uint64_t address) const;
        std::uint64_t read64(std::uint64_t address) const;

        void write8(std::uint64_t address, std::uint8_t value);
        void write16(std::uint64_t address, std::uint16_t value);
        void write32(std::uint64_t address, std::uint32_t value);
        void write64(std::uint64_t address, std::uint64_t value);

        std::uint64_t size() const noexcept;
        std::uint8_t *data() noexcept;

    private:
        void check(std::uint64_t address, std::uint64_t width) const;

        std::vector<std::uint8_t> bytes_;
    };

}
