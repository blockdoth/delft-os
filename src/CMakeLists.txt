# Set root output directory

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

set(LOADER_TARGET loader)
set(KERNEL_TARGET kernel)

# Add subdirectories

add_subdirectory(loader)
add_subdirectory(kernel)

# Create .elf file from .a files

add_custom_command(OUTPUT target_elf
 COMMAND arm-none-eabi-ld --whole-archive -L ${CMAKE_CURRENT_SOURCE_DIR}/kernel -L ${CMAKE_CURRENT_SOURCE_DIR}/loader -T ${CMAKE_CURRENT_SOURCE_DIR}/os.ld -o ${TARGET_EXEC}.elf ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/src/loader/libloader.a ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/src/kernel/libkernel.a
 DEPENDS ${LOADER_TARGET}.a ${KERNEL_TARGET}.a
 WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

# Objcopy

add_custom_command(OUTPUT target_bin
    COMMAND arm-none-eabi-objcopy ${TARGET_EXEC}.elf -O binary ${TARGET_EXEC}.bin
    DEPENDS target_elf
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

add_custom_target(${TARGET_EXEC}.bin ALL DEPENDS target_bin)
