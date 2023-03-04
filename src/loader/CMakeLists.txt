# Specify linker script

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/loader.ld)

# Specify linker flags

set(CMAKE_EXE_LINKER_FLAGS "--target=${TARGET_ARCH} -mcpu=${CPU} -Wl,-T,${LINKER_SCRIPT} -nostdlib")

# Add loader executable

file(GLOB LOADER_SRC CONFIGURE_DEPENDS "*.c" "*.s")

add_executable(loader ${LOADER_SRC})
set_target_properties(loader PROPERTIES OUTPUT_NAME loader.elf)

