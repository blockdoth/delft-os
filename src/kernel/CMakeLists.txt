# Add library

file(GLOB KERNEL_SRC CONFIGURE_DEPENDS "*.c" "*.s") 
add_library(${KERNEL_TARGET} STATIC ${KERNEL_SRC})
add_custom_target(${KERNEL_TARGET}.a ALL DEPENDS ${KERNEL_TARGET})
