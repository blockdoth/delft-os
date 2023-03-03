# Specify linker script

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/loader.ld)

# Specify linker flags

set(CMAKE_EXE_LINKER_FLAGS "--target=${TARGET_ARCH} -mcpu=${CPU} -Wl,-T,${LINKER_SCRIPT} -nostdlib")

# Add loader executable

add_executable(loader main.c boot.s)
set_target_properties(loader PROPERTIES OUTPUT_NAME loader.elf)

# Copy linker script to build directory

configure_file(${LINKER_SCRIPT} ${CMAKE_CURRENT_BINARY_DIR}/loader.ld COPYONLY)
