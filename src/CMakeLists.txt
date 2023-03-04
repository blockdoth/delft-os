# Set root output directory

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# Add subdirectories

add_subdirectory(loader)

# Objcopy

add_custom_command(OUTPUT ${TARGET_EXEC}.bin
    COMMAND arm-none-eabi-objcopy ${TARGET_EXEC}.elf -O binary ${TARGET_EXEC}.bin
    DEPENDS ${TARGET_EXEC}.elf
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

add_custom_target(binary ALL DEPENDS ${TARGET_EXEC}.bin)
