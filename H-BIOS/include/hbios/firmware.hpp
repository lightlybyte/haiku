
#pragma once

#include <cstdint>
#include <string>

namespace hbios
{

    enum class BootStatus
    {
        Success,
        InvalidFirmware,
        MemoryFailure,
        DeviceFailure,
        BootDeviceMissing,
        BootImageInvalid
    };

    struct FirmwareInfo
    {
        std::string version = "1.0.0";
        std::string architecture = "HA64";
        std::uint64_t memory_size = 0;
    };

    class Firmware
    {
    public:
        explicit Firmware(FirmwareInfo info);

        BootStatus initialise();
        BootStatus discover_devices();
        BootStatus boot();

        const FirmwareInfo &info() const noexcept;

    private:
        FirmwareInfo info_;
    };

}
