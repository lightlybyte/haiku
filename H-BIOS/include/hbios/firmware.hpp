#pragma once

#include "hbios/boot_image.hpp"
#include "hbios/platform.hpp"
#include "hbios/types.hpp"

#include <cstdint>
#include <span>

namespace hbios
{

    enum class BootError
    {
        None,
        InvalidImage,
        InvalidMemoryMap,
        TooManyMemoryRegions,
        TooManyDevices,
        KernelOutsideUsableRam,
        BootInfoOutsideUsableRam,
        KernelOverlapsBootInfo,
        MemoryWriteFailed,
        MemoryZeroFailed,
        BootInfoWriteFailed,
        KernelTransferFailed
    };

    struct BootResult
    {
        BootError error{BootError::None};
        ImageError image_error{ImageError::None};
        std::uint64_t entry_point{};
        std::uint64_t boot_info_address{};

        explicit operator bool() const
        {
            return error == BootError::None;
        }
    };

    class Firmware
    {
    public:
        explicit Firmware(Platform &platform);

        BootResult boot(
            std::span<const std::uint8_t> image,
            const char *boot_arguments = "");

    private:
        Platform &platform_;

        static bool range_inside(
            std::uint64_t address,
            std::uint64_t length,
            const MemoryRegion &region);

        static bool ranges_overlap(
            std::uint64_t a,
            std::uint64_t a_length,
            std::uint64_t b,
            std::uint64_t b_length);

        static bool valid_memory_map(
            const std::vector<MemoryRegion> &regions);

        static bool copy_boot_arguments(
            char *destination,
            std::size_t capacity,
            const char *source);
    };

    const char *boot_error_string(BootError error);

} // namespace hbios