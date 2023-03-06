# Add library

file(GLOB LOADER_SRC CONFIGURE_DEPENDS "*.c" "*.s")
add_library(${LOADER_TARGET} STATIC ${LOADER_SRC})
add_custom_target(${LOADER_TARGET}.a ALL DEPENDS ${LOADER_TARGET})