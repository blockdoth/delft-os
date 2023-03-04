# Specify minimum cmake version

cmake_minimum_required(VERSION 3.13)

# Project config

project(dos C ASM)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

# Hardware specs

set(TARGET_ARCH arm-none-eabi)
set(CPU arm1176jzf-s)
set(TARGET_EXEC os)

# Compiler

set(CMAKE_C_COMPILER clang)
set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --target=${TARGET_ARCH} -mcpu=${CPU} -mfloat-abi=soft -ggdb")

set(CMAKE_ASM_COMPILER clang)
set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} --target=${TARGET_ARCH} -mcpu=${CPU} -mfloat-abi=soft -ggdb")

# Add subdirectories

add_subdirectory(src)
