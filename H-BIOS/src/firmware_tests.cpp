#include "hbios/firmware.hpp"

#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <span>
#include <vector>

using namespace hbios;

namespace
{

    void put_u16(std::vector<std::uint8_t> &out,
                 std::size_t offset,
                 std::uint16_t value)
    {
        out[offset] = static_cast<std::uint8_t>(value);
        out[offset + 1] = static_cast<std::uint8_t>(value >> 8);
    }

    void put_u32(std::vector<std::uint8_t> &out,
                 std::size_t offset,
                 std::uint32_t value)
    {
        for (unsigned i = 0; i < 4; ++i)
        {
            out[offset + i] =
                static_cast<std::uint8_t>(value >> (i * 8));
        }
    }

    void put_u64(std::vector<std::uint8_t> &out,
                 std::size_t offset,
                 std::uint64_t value)
    {
        for (unsigned i = 0; i < 8; ++i)
        {
            out[offset + i] =
                static_cast<std::uint8_t>(value >> (i * 8));
        }
    }

    std::vector<std::uint8_t> make_image()
    {
        constexpr std::uint64_t load_address = 0x200000;
        constexpr std::uint64_t entry_offset = 0;
        constexpr std::uint64_t file_size = 16;
        constexpr std::uint64_t memory_size = 64;

        std::vector<std::uint8_t> image(
            BOOT_IMAGE_HEADER_SIZE + file_size,
            0);

        const std::array<std::uint8_t, 8> magic = {
            'H', 'A', '6', '4', 'I', 'M', 'G', 0};

        std::memcpy(image.data(), magic.data(), magic.size());

        put_u16(image, 8, 1); // version
        put_u16(image, 10, BOOT_IMAGE_HEADER_SIZE);
        put_u32(image, 12, 0); // flags

        put_u64(image, 16, load_address);
        put_u64(image, 24, entry_offset);
        put_u64(image, 32, file_size);
        put_u64(image, 40, memory_size);

        for (std::size_t i = 0; i < file_size; ++i)
        {
            image[BOOT_IMAGE_HEADER_SIZE + i] =
                static_cast<std::uint8_t>(0xA0 + i);
        }

        const auto payload = std::span<const std::uint8_t>(
            image.data() + BOOT_IMAGE_HEADER_SIZE,
            file_size);

        put_u32(image, 48, crc32(payload));
        put_u32(image, 52, 0);

        return image;
    }

    class MockPlatform final : public Platform
    {
    public:
        static constexpr std::uint64_t RAM_BASE = 0x100000;
        static constexpr std::uint64_t RAM_SIZE = 0x400000;
        static constexpr std::uint64_t INFO_ADDRESS = 0x180000;

        std::vector<std::uint8_t> ram =
            std::vector<std::uint8_t>(RAM_SIZE, 0xCC);

        bool transfer_called = false;
        std::uint64_t transferred_entry = 0;
        std::uint64_t transferred_info = 0;

        std::vector<MemoryRegion> memory_map() override
        {
            return {
                {RAM_BASE,
                 RAM_SIZE,
                 MemoryType::UsableRam,
                 0}};
        }

        std::vector<DeviceDescriptor> devices() override
        {
            DeviceDescriptor uart{};
            std::memcpy(uart.name, "uart0", 6);
            uart.base = 0xF0000000;
            uart.length = 0x1000;
            uart.interrupt = 4;
            uart.type = DeviceType::Uart;

            return {uart};
        }

        std::uint64_t boot_info_address() const override
        {
            return INFO_ADDRESS;
        }

        bool write_physical(
            std::uint64_t address,
            std::span<const std::uint8_t> bytes) override
        {
            if (address < RAM_BASE)
            {
                return false;
            }

            const std::uint64_t offset = address - RAM_BASE;

            if (offset > RAM_SIZE ||
                bytes.size() > RAM_SIZE - offset)
            {
                return false;
            }

            std::memcpy(
                ram.data() + offset,
                bytes.data(),
                bytes.size());

            return true;
        }

        bool zero_physical(
            std::uint64_t address,
            std::uint64_t length) override
        {
            if (address < RAM_BASE)
            {
                return false;
            }

            const std::uint64_t offset = address - RAM_BASE;

            if (offset > RAM_SIZE ||
                length > RAM_SIZE - offset)
            {
                return false;
            }

            std::memset(
                ram.data() + offset,
                0,
                static_cast<std::size_t>(length));

            return true;
        }

        bool enter_kernel(
            std::uint64_t entry_point,
            std::uint64_t boot_info_address) override
        {
            transfer_called = true;
            transferred_entry = entry_point;
            transferred_info = boot_info_address;
            return true;
        }
    };

    void test_valid_image_parses()
    {
        const auto bytes = make_image();
        const auto result = parse_boot_image(bytes);

        assert(result);
        assert(result.image.load_address == 0x200000);
        assert(result.image.entry_offset == 0);
        assert(result.image.file_size == 16);
        assert(result.image.memory_size == 64);
    }

    void test_corrupt_payload_is_rejected()
    {
        auto bytes = make_image();

        bytes[BOOT_IMAGE_HEADER_SIZE + 3] ^= 0xFF;

        const auto result = parse_boot_image(bytes);

        assert(!result);
        assert(result.error == ImageError::PayloadChecksumMismatch);
    }

    void test_invalid_entry_is_rejected()
    {
        auto bytes = make_image();

        put_u64(bytes, 24, 64);

        const auto payload = std::span<const std::uint8_t>(
            bytes.data() + BOOT_IMAGE_HEADER_SIZE,
            bytes.size() - BOOT_IMAGE_HEADER_SIZE);

        put_u32(bytes, 48, crc32(payload));

        const auto result = parse_boot_image(bytes);

        assert(!result);
        assert(result.error == ImageError::InvalidEntryPoint);
    }

    void test_successful_boot()
    {
        MockPlatform platform;
        Firmware firmware(platform);

        const auto image = make_image();

        const BootResult result = firmware.boot(
            image,
            "root=/dev/ha0 console=uart0");

        assert(result);
        assert(platform.transfer_called);

        assert(result.entry_point == 0x200000);
        assert(result.boot_info_address == MockPlatform::INFO_ADDRESS);

        const std::uint64_t kernel_offset =
            0x200000 - MockPlatform::RAM_BASE;

        for (std::size_t i = 0; i < 16; ++i)
        {
            assert(
                platform.ram[kernel_offset + i] ==
                static_cast<std::uint8_t>(0xA0 + i));
        }

        // The rest of the kernel allocation must be zeroed.
        for (std::size_t i = 16; i < 64; ++i)
        {
            assert(platform.ram[kernel_offset + i] == 0);
        }

        assert(platform.transferred_entry == 0x200000);
        assert(platform.transferred_info == MockPlatform::INFO_ADDRESS);

        const std::uint64_t info_offset =
            MockPlatform::INFO_ADDRESS - MockPlatform::RAM_BASE;

        BootInfo info{};

        std::memcpy(
            &info,
            platform.ram.data() + info_offset,
            sizeof(BootInfo));

        assert(info.magic == BOOT_INFO_MAGIC);
        assert(info.version == BOOT_INFO_VERSION);
        assert(info.kernel_entry == 0x200000);
        assert(info.memory_region_count == 1);
        assert(info.device_count == 1);
        assert(std::strcmp(info.boot_arguments,
                           "root=/dev/ha0 console=uart0") == 0);
    }

    void test_invalid_image_never_transfers_control()
    {
        MockPlatform platform;
        Firmware firmware(platform);

        auto image = make_image();
        image[0] = 'X';

        const BootResult result = firmware.boot(image);

        assert(!result);
        assert(result.error == BootError::InvalidImage);
        assert(!platform.transfer_called);
    }

} // namespace

int main()
{
    test_valid_image_parses();
    test_corrupt_payload_is_rejected();
    test_invalid_entry_is_rejected();
    test_successful_boot();
    test_invalid_image_never_transfers_control();

    std::cout << "H-BIOS tests passed\n";
    return 0;
}