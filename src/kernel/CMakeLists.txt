# Specify linker script

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/kernel.ld)

# Specify linker flags

set(CMAKE_EXE_LINKER_FLAGS "--target=${TARGET_ARCH} -mcpu=${CPU} -Wl,-T,${LINKER_SCRIPT} -nostdlib")

# Add library

file(GLOB KERNEL_SRC CONFIGURE_DEPENDS "*.c" "*.s") 
add_library(${KERNEL_TARGET} STATIC ${KERNEL_SRC})
add_custom_target(${KERNEL_TARGET}.a ALL DEPENDS ${KERNEL_TARGET})
