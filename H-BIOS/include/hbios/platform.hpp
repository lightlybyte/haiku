#pragma once

#include "hbios/types.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace hbios
{

    class Platform
    {
    public:
        virtual ~Platform() = default;

        virtual std::vector<MemoryRegion> memory_map() = 0;

        virtual std::vector<DeviceDescriptor> devices() = 0;

        virtual std::uint64_t boot_info_address() const = 0;

        virtual bool write_physical(
            std::uint64_t address,
            std::span<const std::uint8_t> bytes) = 0;

        virtual bool zero_physical(
            std::uint64_t address,
            std::uint64_t length) = 0;

        // On real hardware this should not return after a successful transfer.
        // In a hosted test implementation it can record the requested transfer.
        virtual bool enter_kernel(
            std::uint64_t entry_point,
            std::uint64_t boot_info_address) = 0;
    };

} // namespace hbios