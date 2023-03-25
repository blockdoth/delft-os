# Set root output directory

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# Set linker flags

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld)
set(CMAKE_EXE_LINKER_FLAGS "--target=${TARGET_ARCH} -mcpu=${CPU} -Wl,-T,${LINKER_SCRIPT} -nostdlib")

# Add kernel and loader sources

file(GLOB LOADER_SRC CONFIGURE_DEPENDS "*.c" "*.s" "*.h" "loader/*.c" "loader/*.s" "loader/*.h")
file(GLOB KERNEL_SRC CONFIGURE_DEPENDS "kernel/*.c" "kernel/*.s" "kernel/*.h")
file(GLOB HARDWARE_SRC CONFIGURE_DEPENDS "hardware/*.c" "hardware/*.h")
file(GLOB STDLIB_SRC CONFIGURE_DEPENDS "stdlib/*.c" "stdlib/*.h")

# Build .elf executable from sources

add_executable(${TARGET_EXEC}.elf ${LOADER_SRC} ${KERNEL_SRC} ${HARDWARE_SRC} ${STDLIB_SRC})

# Objcopy

add_custom_command(OUTPUT target_bin
    COMMAND arm-none-eabi-objcopy ${TARGET_EXEC}.elf -O binary ${TARGET_EXEC}.bin
    DEPENDS ${TARGET_EXEC}.elf
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

add_custom_target(${TARGET_EXEC}.bin ALL DEPENDS target_bin)
