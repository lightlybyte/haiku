#include "hbios/boot_image.hpp"

#include <limits>

namespace hbios
{
    namespace
    {

        constexpr std::uint8_t MAGIC[8] = {
            'H', 'A', '6', '4', 'I', 'M', 'G', 0};

        std::uint16_t read_u16(
            std::span<const std::uint8_t> data,
            std::size_t offset)
        {
            return static_cast<std::uint16_t>(data[offset]) | (static_cast<std::uint16_t>(data[offset + 1]) << 8);
        }

        std::uint32_t read_u32(
            std::span<const std::uint8_t> data,
            std::size_t offset)
        {
            return static_cast<std::uint32_t>(data[offset]) | (static_cast<std::uint32_t>(data[offset + 1]) << 8) | (static_cast<std::uint32_t>(data[offset + 2]) << 16) | (static_cast<std::uint32_t>(data[offset + 3]) << 24);
        }

        std::uint64_t read_u64(
            std::span<const std::uint8_t> data,
            std::size_t offset)
        {
            std::uint64_t result = 0;

            for (unsigned i = 0; i < 8; ++i)
            {
                result |= static_cast<std::uint64_t>(data[offset + i])
                          << (i * 8);
            }

            return result;
        }

        bool add_overflows(std::uint64_t a, std::uint64_t b)
        {
            return b > std::numeric_limits<std::uint64_t>::max() - a;
        }

    } // namespace

    std::uint32_t crc32(std::span<const std::uint8_t> data)
    {
        std::uint32_t crc = 0xFFFFFFFFu;

        for (const std::uint8_t byte : data)
        {
            crc ^= byte;

            for (unsigned bit = 0; bit < 8; ++bit)
            {
                const std::uint32_t mask =
                    0u - (crc & 1u);

                crc = (crc >> 1) ^ (0xEDB88320u & mask);
            }
        }

        return ~crc;
    }

    ImageParseResult parse_boot_image(
        std::span<const std::uint8_t> bytes)
    {
        ImageParseResult result{};

        if (bytes.size() < BOOT_IMAGE_HEADER_SIZE)
        {
            result.error = ImageError::TooSmall;
            return result;
        }

        for (std::size_t i = 0; i < 8; ++i)
        {
            if (bytes[i] != MAGIC[i])
            {
                result.error = ImageError::InvalidMagic;
                return result;
            }
        }

        const std::uint16_t version = read_u16(bytes, 8);
        const std::uint16_t header_size = read_u16(bytes, 10);
        const std::uint32_t flags = read_u32(bytes, 12);

        const std::uint64_t load_address = read_u64(bytes, 16);
        const std::uint64_t entry_offset = read_u64(bytes, 24);
        const std::uint64_t file_size = read_u64(bytes, 32);
        const std::uint64_t memory_size = read_u64(bytes, 40);

        const std::uint32_t expected_crc = read_u32(bytes, 48);
        const std::uint32_t reserved = read_u32(bytes, 52);

        if (version != 1)
        {
            result.error = ImageError::UnsupportedVersion;
            return result;
        }

        if (header_size != BOOT_IMAGE_HEADER_SIZE)
        {
            result.error = ImageError::InvalidHeaderSize;
            return result;
        }

        if (flags != 0)
        {
            result.error = ImageError::UnsupportedFlags;
            return result;
        }

        if (reserved != 0)
        {
            result.error = ImageError::InvalidReservedField;
            return result;
        }

        if (file_size == 0 ||
            file_size > bytes.size() - BOOT_IMAGE_HEADER_SIZE ||
            file_size != bytes.size() - BOOT_IMAGE_HEADER_SIZE)
        {
            result.error = ImageError::InvalidFileSize;
            return result;
        }

        if (memory_size < file_size || memory_size == 0)
        {
            result.error = ImageError::InvalidMemorySize;
            return result;
        }

        if (entry_offset >= memory_size)
        {
            result.error = ImageError::InvalidEntryPoint;
            return result;
        }

        if ((load_address & 3u) != 0 ||
            (entry_offset & 3u) != 0)
        {
            result.error = ImageError::InvalidAlignment;
            return result;
        }

        if (add_overflows(load_address, memory_size))
        {
            result.error = ImageError::InvalidMemorySize;
            return result;
        }

        const auto payload = bytes.subspan(
            BOOT_IMAGE_HEADER_SIZE,
            static_cast<std::size_t>(file_size));

        if (crc32(payload) != expected_crc)
        {
            result.error = ImageError::PayloadChecksumMismatch;
            return result;
        }

        result.image.load_address = load_address;
        result.image.entry_offset = entry_offset;
        result.image.file_size = file_size;
        result.image.memory_size = memory_size;
        result.image.payload_crc32 = expected_crc;
        result.image.payload = payload;

        return result;
    }

    const char *image_error_string(ImageError error)
    {
        switch (error)
        {
        case ImageError::None:
            return "no error";
        case ImageError::TooSmall:
            return "image is smaller than its header";
        case ImageError::InvalidMagic:
            return "invalid image magic";
        case ImageError::UnsupportedVersion:
            return "unsupported image version";
        case ImageError::InvalidHeaderSize:
            return "invalid header size";
        case ImageError::UnsupportedFlags:
            return "unsupported image flags";
        case ImageError::InvalidReservedField:
            return "reserved field must be zero";
        case ImageError::InvalidFileSize:
            return "invalid payload size";
        case ImageError::InvalidMemorySize:
            return "invalid memory allocation size";
        case ImageError::InvalidEntryPoint:
            return "entry point is outside the loaded image";
        case ImageError::InvalidAlignment:
            return "load address or entry point is misaligned";
        case ImageError::PayloadChecksumMismatch:
            return "payload CRC-32 mismatch";
        }

        return "unknown image error";
    }

} // namespace hbios