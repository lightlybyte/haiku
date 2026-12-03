
#pragma once

#include <cstdint>
#include <memory>
#include "ha64/vm.hpp"
#include "ha64/memory.hpp"
#include "ha64/devices.hpp"
#include "ha64/interrupts.hpp"

namespace ha64
{

    struct MachineConfig
    {
        std::uint64_t ram_size = 64ull * 1024 * 1024;
        std::uint64_t reset_vector = 0;
        bool enable_mmu = false;
    };

    class Machine
    {
    public:
        explicit Machine(const MachineConfig &config);

        void reset();
        void step();
        void run(std::uint64_t instruction_limit);

        VM &cpu();
        Memory &memory();
        DeviceBus &devices();
        InterruptController &interrupts();

    private:
        MachineConfig config_;
        std::unique_ptr<VM> cpu_;
        std::unique_ptr<Memory> memory_;
        std::unique_ptr<DeviceBus> devices_;
        std::unique_ptr<InterruptController> interrupts_;
    };

}
