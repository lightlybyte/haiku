#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace hbios
{

    inline constexpr std::uint64_t BOOT_INFO_MAGIC = 0x314F464E49423448ULL;
    inline constexpr std::uint32_t BOOT_INFO_VERSION = 1;

    inline constexpr std::size_t MAX_MEMORY_REGIONS = 32;
    inline constexpr std::size_t MAX_DEVICES = 32;

    enum class MemoryType : std::uint32_t
    {
        UsableRam = 1,
        Reserved = 2,
        Mmio = 3,
        Firmware = 4,
        Persistent = 5
    };

    enum class DeviceType : std::uint32_t
    {
        Unknown = 0,
        Uart = 1,
        Timer = 2,
        InterruptController = 3,
        Storage = 4,
        Display = 5,
        Input = 6,
        Network = 7
    };

    struct MemoryRegion
    {
        std::uint64_t base{};
        std::uint64_t length{};
        MemoryType type{};
        std::uint32_t attributes{};
    };

    struct DeviceDescriptor
    {
        char name[32]{};
        std::uint64_t base{};
        std::uint64_t length{};
        std::uint32_t interrupt{};
        DeviceType type{};
        std::uint32_t flags{};
        std::uint32_t reserved{};
    };

    struct BootInfo
    {
        std::uint64_t magic{};
        std::uint32_t version{};
        std::uint32_t structure_size{};

        std::uint64_t kernel_entry{};
        std::uint64_t kernel_load_address{};
        std::uint64_t kernel_memory_size{};

        std::uint32_t memory_region_count{};
        std::uint32_t device_count{};

        std::array<MemoryRegion, MAX_MEMORY_REGIONS> memory_regions{};
        std::array<DeviceDescriptor, MAX_DEVICES> devices{};

        char boot_arguments[128]{};
    };

    static_assert(std::is_standard_layout_v<BootInfo>);
    static_assert(std::is_trivially_copyable_v<BootInfo>);

} // namespace hbios