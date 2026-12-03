
cmake_minimum_required(VERSION 3.20)

project(HBIOS VERSION 1.0.0 LANGUAGES NONE)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(HB_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/firmware")
set(HB_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/firmware")

add_custom_target(hbios ALL
    COMMAND
        "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/build.py"
        --assembler ha64-as
        --source "${HB_SOURCE_DIR}"
        --output "${HB_OUTPUT_DIR}"
        --linker "${CMAKE_CURRENT_SOURCE_DIR}/linker/hbios.ld"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Assembling native HA64 H-BIOS firmware"
    VERBATIM
)
