
cmake_minimum_required(VERSION 3.20)

project(HA64_AS
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ha64_core
    src/isa.cpp
    src/registers.cpp
    src/diagnostics.cpp
    src/assembler.cpp
    src/disassembler.cpp
    src/vm.cpp
    src/memory.cpp
    src/machine.cpp
)

target_include_directories(ha64_core
    PUBLIC include
)

if(MSVC)
    target_compile_options(ha64_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(ha64_core PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
    )
endif()

add_executable(ha64 src/main.cpp)
target_link_libraries(ha64 PRIVATE ha64_core)

enable_testing()
add_subdirectory(tests)
