cmake_minimum_required(VERSION 3.12)

include(pico_sdk_import.cmake)

include(pico_extras_import_optional.cmake)

project(test C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(default_build_type "Release")

pico_sdk_init()

add_compile_options(-Wall
        -Wno-format          # int != int32_t as far as the compiler is concerned because gcc has int32_t as long int
        -Wno-unused-function # we have some for the docs that aren't called
        -Wno-maybe-uninitialized
        )

# Add executable. Default name is the project name, version 0.1
add_executable(wii_errcode_sniffer src/sniff.c)

pico_generate_pio_header(wii_errcode_sniffer ${CMAKE_CURRENT_LIST_DIR}/src/debug.pio)

pico_set_program_name(wii_errcode_sniffer "wii_errcode_sniffer")
pico_set_program_version(wii_errcode_sniffer "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_usb(wii_errcode_sniffer 1)
pico_enable_stdio_uart(wii_errcode_sniffer 0)

# Add the standard library to the build
target_link_libraries(wii_errcode_sniffer pico_stdlib hardware_pio hardware_dma)

pico_add_extra_outputs(wii_errcode_sniffer)
