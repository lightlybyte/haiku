cmake_minimum_required(VERSION 3.20)

project(HBIOS
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hbios STATIC
    src/boot_image.cpp
    src/firmware.cpp
)

target_include_directories(hbios
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(hbios PRIVATE /W4 /permissive-)
else()
    target_compile_options(hbios PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
    )
endif()

option(HBIOS_BUILD_TESTS "Build H-BIOS tests" ON)

if(HBIOS_BUILD_TESTS)
    enable_testing()

    add_executable(hbios_tests
        tests/firmware_tests.cpp
    )

    target_link_libraries(hbios_tests PRIVATE hbios)

    add_test(
        NAME hbios_tests
        COMMAND hbios_tests
    )
endif()