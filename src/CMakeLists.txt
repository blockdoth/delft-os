# Set root output directory

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# Set linker flags

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld)
set(CMAKE_EXE_LINKER_FLAGS "--target=${TARGET_ARCH} -flto -fuse-ld=lld -mcpu=${CPU} -Wl,-T,${LINKER_SCRIPT} -nostdlib")

# Add kernel and loader sources

file(GLOB OS_SOURCES CONFIGURE_DEPENDS "*.c" "*.h" "stdlib/*.c" "stdlib/*.h" "hardware/*.c" "hardware/*.h")
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../include)

# Build .elf executable from sources

add_executable(${TARGET_EXEC}.elf ${OS_SOURCES})
set_target_properties(${TARGET_EXEC}.elf PROPERTIES LINK_DEPENDS ${LINKER_SCRIPT})

# Objcopy

add_custom_command(OUTPUT target_bin
        COMMAND arm-none-eabi-objcopy ${TARGET_EXEC}.elf -O binary ${TARGET_EXEC}.bin
        DEPENDS ${TARGET_EXEC}.elf
        WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

add_custom_target(${TARGET_EXEC}.bin ALL DEPENDS target_bin)
