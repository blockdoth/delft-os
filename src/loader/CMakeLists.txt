# Specify linker script

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/loader.ld)

# Specify linker flags

set(CMAKE_EXE_LINKER_FLAGS "--target=${TARGET_ARCH} -mcpu=${CPU} -Wl,-T,${LINKER_SCRIPT} -nostdlib")

# Add library

file(GLOB LOADER_SRC CONFIGURE_DEPENDS "*.c" "*.s")
add_library(${LOADER_TARGET} STATIC ${LOADER_SRC})
add_custom_target(${LOADER_TARGET}.a ALL DEPENDS ${LOADER_TARGET})