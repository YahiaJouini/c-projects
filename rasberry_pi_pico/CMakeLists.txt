cmake_minimum_required(VERSION 3.13)

# 1. Pull the SDK import script
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

# 2. Define the project
project(blink_project C CXX ASM)

# 4. Initialize the SDK
pico_sdk_init()

# 5. Define the executable
add_executable(blink blink.c)

# 6. Link the standard library
target_link_libraries(blink pico_stdlib)

# 7. Generate the .uf2 file
pico_add_extra_outputs(blink)
