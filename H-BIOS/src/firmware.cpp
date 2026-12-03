
#include "hbios/firmware.hpp"

namespace hbios
{

    Firmware::Firmware(FirmwareInfo info)
        : info_(std::move(info)) {}

    BootStatus Firmware::initialise()
    {
        if (info_.architecture != "HA64")
            return BootStatus::InvalidFirmware;

        if (info_.memory_size == 0)
            return BootStatus::MemoryFailure;

        return BootStatus::Success;
    }

    BootStatus Firmware::discover_devices()
    {
        return BootStatus::Success;
    }

    BootStatus Firmware::boot()
    {
        auto status = initialise();

        if (status != BootStatus::Success)
            return status;

        status = discover_devices();

        if (status != BootStatus::Success)
            return status;

        return BootStatus::Success;
    }

    const FirmwareInfo &Firmware::info() const noexcept
    {
        return info_;
    }

}
