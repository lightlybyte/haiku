
#include "ha64/memory.hpp"

namespace ha64
{

    Memory::Memory(std::uint64_t size)
        : bytes_(static_cast<std::size_t>(size), 0) {}

    void Memory::check(
        std::uint64_t address,
        std::uint64_t width) const
    {
        if (address > bytes_.size() ||
            width > bytes_.size() - address)
        {
            throw MemoryException(
                MemoryFault::Unmapped,
                "Memory access outside RAM");
        }
    }

    std::uint8_t Memory::read8(std::uint64_t a) const
    {
        check(a, 1);
        return bytes_[a];
    }

    std::uint16_t Memory::read16(std::uint64_t a) const
    {
        check(a, 2);
        if (a & 1)
            throw MemoryException(
                MemoryFault::Misaligned,
                "Misaligned halfword read");

        return std::uint16_t(bytes_[a]) |
               (std::uint16_t(bytes_[a + 1]) << 8);
    }

    std::uint32_t Memory::read32(std::uint64_t a) const
    {
        check(a, 4);
        if (a & 3)
            throw MemoryException(
                MemoryFault::Misaligned,
                "Misaligned word read");

        std::uint32_t result = 0;

        for (unsigned i = 0; i < 4; ++i)
            result |= std::uint32_t(bytes_[a + i]) << (i * 8);

        return result;
    }

    std::uint64_t Memory::read64(std::uint64_t a) const
    {
        check(a, 8);
        if (a & 7)
            throw MemoryException(
                MemoryFault::Misaligned,
                "Misaligned doubleword read");

        std::uint64_t result = 0;

        for (unsigned i = 0; i < 8; ++i)
            result |= std::uint64_t(bytes_[a + i]) << (i * 8);

        return result;
    }

    void Memory::write8(std::uint64_t a, std::uint8_t v)
    {
        check(a, 1);
        bytes_[a] = v;
    }

    void Memory::write16(std::uint64_t a, std::uint16_t v)
    {
        check(a, 2);
        if (a & 1)
            throw MemoryException(
                MemoryFault::Misaligned,
                "Misaligned halfword write");

        for (unsigned i = 0; i < 2; ++i)
            bytes_[a + i] = std::uint8_t(v >> (i * 8));
    }

    void Memory::write32(std::uint64_t a, std::uint32_t v)
    {
        check(a, 4);
        if (a & 3)
            throw MemoryException(
                MemoryFault::Misaligned,
                "Misaligned word write");

        for (unsigned i = 0; i < 4; ++i)
            bytes_[a + i] = std::uint8_t(v >> (i * 8));
    }

    void Memory::write64(std::uint64_t a, std::uint64_t v)
    {
        check(a, 8);
        if (a & 7)
            throw MemoryException(
                MemoryFault::Misaligned,
                "Misaligned doubleword write");

        for (unsigned i = 0; i < 8; ++i)
            bytes_[a + i] = std::uint8_t(v >> (i * 8));
    }

    std::uint64_t Memory::size() const noexcept
    {
        return bytes_.size();
    }

    std::uint8_t *Memory::data() noexcept
    {
        return bytes_.data();
    }

}
