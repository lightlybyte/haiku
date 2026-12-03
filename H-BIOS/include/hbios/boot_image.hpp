#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

namespace hbios
{

    inline constexpr std::size_t BOOT_IMAGE_HEADER_SIZE = 56;

    struct BootImage
    {
        std::uint64_t load_address{};
        std::uint64_t entry_offset{};
        std::uint64_t file_size{};
        std::uint64_t memory_size{};
        std::uint32_t payload_crc32{};

        std::span<const std::uint8_t> payload;
    };

    enum class ImageError
    {
        None,
        TooSmall,
        InvalidMagic,
        UnsupportedVersion,
        InvalidHeaderSize,
        UnsupportedFlags,
        InvalidReservedField,
        InvalidFileSize,
        InvalidMemorySize,
        InvalidEntryPoint,
        InvalidAlignment,
        PayloadChecksumMismatch
    };

    struct ImageParseResult
    {
        ImageError error{ImageError::None};
        BootImage image{};

        explicit operator bool() const
        {
            return error == ImageError::None;
        }
    };

    std::uint32_t crc32(std::span<const std::uint8_t> data);

    ImageParseResult parse_boot_image(
        std::span<const std::uint8_t> bytes);

    const char *image_error_string(ImageError error);

} // namespace hbios