FROM processeus/gdb-arm-none-eabi:14.1.3

# Install build dependencies
RUN apk add --update clang17 gcc-arm-none-eabi lld cmake qemu-system-arm make
COPY . /dest

WORKDIR /dest