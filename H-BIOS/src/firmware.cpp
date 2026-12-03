#include "hbios/firmware.hpp"

#include <algorithm>
#include <cstring>
#include <limits>
#include <type_traits>

namespace hbios
{
    namespace
    {

        bool addition_overflows(std::uint64_t a, std::uint64_t b)
        {
            return b > std::numeric_limits<std::uint64_t>::max() - a;
        }

    } // namespace

    Firmware::Firmware(Platform &platform)
        : platform_(platform)
    {
    }

    bool Firmware::range_inside(
        std::uint64_t address,
        std::uint64_t length,
        const MemoryRegion &region)
    {
        if (length == 0 || region.length == 0)
        {
            return false;
        }

        if (addition_overflows(address, length) ||
            addition_overflows(region.base, region.length))
        {
            return false;
        }

        const std::uint64_t end = address + length;
        const std::uint64_t region_end = region.base + region.length;

        return address >= region.base && end <= region_end;
    }

    bool Firmware::ranges_overlap(
        std::uint64_t a,
        std::uint64_t a_length,
        std::uint64_t b,
        std::uint64_t b_length)
    {
        if (a_length == 0 || b_length == 0 ||
            addition_overflows(a, a_length) ||
            addition_overflows(b, b_length))
        {
            return true;
        }

        return a < b + b_length && b < a + a_length;
    }

    bool Firmware::valid_memory_map(
        const std::vector<MemoryRegion> &regions)
    {
        if (regions.empty() || regions.size() > MAX_MEMORY_REGIONS)
        {
            return false;
        }

        for (std::size_t i = 0; i < regions.size(); ++i)
        {
            const auto &current = regions[i];

            if (current.length == 0 ||
                addition_overflows(current.base, current.length))
            {
                return false;
            }

            for (std::size_t j = i + 1; j < regions.size(); ++j)
            {
                const auto &other = regions[j];

                if (ranges_overlap(
                        current.base,
                        current.length,
                        other.base,
                        other.length))
                {
                    return false;
                }
            }
        }

        return true;
    }

    bool Firmware::copy_boot_arguments(
        char *destination,
        std::size_t capacity,
        const char *source)
    {
        if (!destination || capacity == 0)
        {
            return false;
        }

        if (!source)
        {
            destination[0] = '\0';
            return true;
        }

        const std::size_t length = std::strlen(source);

        if (length >= capacity)
        {
            return false;
        }

        std::memcpy(destination, source, length);
        destination[length] = '\0';

        return true;
    }

    BootResult Firmware::boot(
        std::span<const std::uint8_t> image_bytes,
        const char *boot_arguments)
    {
        BootResult result{};

        // 1. Parse and validate the image.
        const ImageParseResult parsed = parse_boot_image(image_bytes);

        if (!parsed)
        {
            result.error = BootError::InvalidImage;
            result.image_error = parsed.error;
            return result;
        }

        const BootImage &image = parsed.image;

        // 2. Obtain and validate the physical memory map.
        const std::vector<MemoryRegion> regions = platform_.memory_map();

        if (regions.size() > MAX_MEMORY_REGIONS)
        {
            result.error = BootError::TooManyMemoryRegions;
            return result;
        }

        if (!valid_memory_map(regions))
        {
            result.error = BootError::InvalidMemoryMap;
            return result;
        }

        // 3. Ensure the entire kernel allocation is usable RAM.
        bool kernel_in_ram = false;

        for (const auto &region : regions)
        {
            if (region.type == MemoryType::UsableRam &&
                range_inside(
                    image.load_address,
                    image.memory_size,
                    region))
            {
                kernel_in_ram = true;
                break;
            }
        }

        if (!kernel_in_ram)
        {
            result.error = BootError::KernelOutsideUsableRam;
            return result;
        }

        // 4. Validate the boot-information destination.
        const std::uint64_t info_address =
            platform_.boot_info_address();

        constexpr std::uint64_t info_size = sizeof(BootInfo);

        if ((info_address & 7u) != 0)
        {
            result.error = BootError::BootInfoOutsideUsableRam;
            return result;
        }

        bool info_in_ram = false;

        for (const auto &region : regions)
        {
            if (region.type == MemoryType::UsableRam &&
                range_inside(info_address, info_size, region))
            {
                info_in_ram = true;
                break;
            }
        }

        if (!info_in_ram)
        {
            result.error = BootError::BootInfoOutsideUsableRam;
            return result;
        }

        if (ranges_overlap(
                image.load_address,
                image.memory_size,
                info_address,
                info_size))
        {
            result.error = BootError::KernelOverlapsBootInfo;
            return result;
        }

        // 5. Discover devices.
        const std::vector<DeviceDescriptor> devices =
            platform_.devices();

        if (devices.size() > MAX_DEVICES)
        {
            result.error = BootError::TooManyDevices;
            return result;
        }

        // Reject malformed device ranges.
        for (const auto &device : devices)
        {
            if (device.length != 0 &&
                addition_overflows(device.base, device.length))
            {
                result.error = BootError::InvalidMemoryMap;
                return result;
            }
        }

        // 6. Copy the kernel payload to physical memory.
        if (!platform_.write_physical(
                image.load_address,
                image.payload))
        {
            result.error = BootError::MemoryWriteFailed;
            return result;
        }

        // 7. Zero the remainder of the kernel's memory allocation.
        const std::uint64_t bss_size =
            image.memory_size - image.file_size;

        if (bss_size != 0)
        {
            const std::uint64_t bss_address =
                image.load_address + image.file_size;

            if (!platform_.zero_physical(bss_address, bss_size))
            {
                result.error = BootError::MemoryZeroFailed;
                return result;
            }
        }

        // 8. Build the kernel handoff block.
        BootInfo info{};

        info.magic = BOOT_INFO_MAGIC;
        info.version = BOOT_INFO_VERSION;
        info.structure_size = sizeof(BootInfo);

        info.kernel_load_address = image.load_address;
        info.kernel_memory_size = image.memory_size;
        info.kernel_entry = image.load_address + image.entry_offset;

        info.memory_region_count =
            static_cast<std::uint32_t>(regions.size());

        info.device_count =
            static_cast<std::uint32_t>(devices.size());

        std::copy(
            regions.begin(),
            regions.end(),
            info.memory_regions.begin());

        std::copy(
            devices.begin(),
            devices.end(),
            info.devices.begin());

        if (!copy_boot_arguments(
                info.boot_arguments,
                sizeof(info.boot_arguments),
                boot_arguments))
        {
            result.error = BootError::BootInfoWriteFailed;
            return result;
        }

        // 9. Write the handoff block to physical RAM.
        const auto *info_bytes =
            reinterpret_cast<const std::uint8_t *>(&info);

        const std::span<const std::uint8_t> info_span(
            info_bytes,
            sizeof(BootInfo));

        if (!platform_.write_physical(info_address, info_span))
        {
            result.error = BootError::BootInfoWriteFailed;
            return result;
        }

        // 10. Transfer control to the HA64 kernel.
        result.entry_point = info.kernel_entry;
        result.boot_info_address = info_address;

        if (!platform_.enter_kernel(
                info.kernel_entry,
                info_address))
        {
            result.error = BootError::KernelTransferFailed;
            return result;
        }

        return result;
    }

    const char *boot_error_string(BootError error)
    {
        switch (error)
        {
        case BootError::None:
            return "no error";
        case BootError::InvalidImage:
            return "invalid boot image";
        case BootError::InvalidMemoryMap:
            return "invalid physical memory map";
        case BootError::TooManyMemoryRegions:
            return "too many memory regions";
        case BootError::TooManyDevices:
            return "too many devices";
        case BootError::KernelOutsideUsableRam:
            return "kernel allocation is not entirely inside usable RAM";
        case BootError::BootInfoOutsideUsableRam:
            return "boot information block is not inside usable RAM";
        case BootError::KernelOverlapsBootInfo:
            return "kernel allocation overlaps boot information block";
        case BootError::MemoryWriteFailed:
            return "failed to write kernel image";
        case BootError::MemoryZeroFailed:
            return "failed to zero kernel memory";
        case BootError::BootInfoWriteFailed:
            return "failed to write boot information";
        case BootError::KernelTransferFailed:
            return "platform rejected kernel transfer";
        }

        return "unknown boot error";
    }

} // namespace hbios