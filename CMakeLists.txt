# Specify minimum cmake version

cmake_minimum_required(VERSION 3.13)

# Target shell

set(CMAKE_SHELL "/bin/bash")

# Project config

project(dos C ASM)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

# Hardware specs

set(TARGET_ARCH arm-none-eabi)
set(CPU arm1176jzf-s)
set(TARGET_EXEC os)
# TODO: this loading works for now, but ideally qemu would load this file by itself and pass it to us
set(DTB_FILE ../dtbs/rpi_model_b.dtb)
set(DTB_ADDR 0x10000)

# Tools

set(QEMU qemu-system-arm)
if (NOT DEFINED GDB)
    set(GDB arm-none-eabi-gdb)
endif ()

# QEMU config

set(PORT 1337)

set(QEMU_COMMAND qemu-system-arm)
list(APPEND QEMU_COMMAND -cpu arm1176)
list(APPEND QEMU_COMMAND -machine raspi0)
list(APPEND QEMU_COMMAND -display gtk,gl=off)
# list(APPEND QEMU_COMMAND -display sdl)
# list(APPEND QEMU_COMMAND -g 1920x1080x32)
list(APPEND QEMU_COMMAND -gdb tcp::${PORT})
list(APPEND QEMU_COMMAND -S)
list(APPEND QEMU_COMMAND -serial stdio)
list(APPEND QEMU_COMMAND -m 512M)
list(APPEND QEMU_COMMAND -monitor none)
list(APPEND QEMU_COMMAND -device loader,file=${TARGET_EXEC}.bin,addr=0x00000000)
list(APPEND QEMU_COMMAND -device loader,file=${DTB_FILE},addr=${DTB_ADDR})
# list(APPEND QEMU_COMMAND -d trace:bcm2835_systmr*)

# Compiler
if (NOT DEFINED ENV{CMAKE_BUILD_TYPE})
    set(CMAKE_BUILD_TYPE Debug)
else ()
    set(CMAKE_BUILD_TYPE $ENV{CMAKE_BUILD_TYPE})
endif ()
if (NOT DEFINED ENV{CMAKE_C_COMPILER})
    set(CMAKE_C_COMPILER clang)
else ()
    set(CMAKE_C_COMPILER $ENV{CMAKE_C_COMPILER})
endif ()
if (NOT DEFINED ENV{CMAKE_OBJCOPY})
    set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
else ()
    set(CMAKE_OBJCOPY $ENV{CMAKE_OBJCOPY})
endif ()
if (NOT DEFINED ENV{CMAKE_ASM_COMPILER})
    set(CMAKE_ASM_COMPILER clang)
else ()
    set(CMAKE_ASM_COMPILER $ENV{CMAKE_ASM_COMPILER})
endif ()
if (NOT DEFINED ENV{CMAKE_LINKER})
    set(CMAKE_LINKER ld.lld)
else ()
    set(CMAKE_LINKER $ENV{CMAKE_LINKER})
endif ()

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=gnu2x -Wall -Wextra -Werror --target=${TARGET_ARCH} -mcpu=${CPU} -mfloat-abi=soft -fno-stack-protector -flto -O3 -ggdb")

set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} --target=${TARGET_ARCH} -mcpu=${CPU} -mfloat-abi=soft -ggdb")

# Add subdirectories

add_subdirectory(src)

# Run binary inside QEMU

add_custom_target(qemu
        COMMAND ${QEMU_COMMAND}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        DEPENDS ${TARGET_EXEC}.bin
)

# Run ELF wth gdb

add_custom_target(debug
        COMMAND ${QEMU_COMMAND}
        & QEMU_PID=$$!
        && ${GDB} -q ${TARGET_EXEC}.elf -ex "target remote :${PORT}"
        && kill -9 $$QEMU_PID
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        DEPENDS ${TARGET_EXEC}.bin
)

