FROM alpine:latest
RUN apk add --update --no-cache build-base gcc g++ make texinfo python3-dev ncurses-dev gmp-dev mpfr-dev wget expat-dev

WORKDIR /tmp
RUN wget https://ftp.gnu.org/gnu/gdb/gdb-14.1.tar.xz
RUN tar xf gdb-14.1.tar.xz
WORKDIR /tmp/gdb-14.1
RUN ./configure --target=arm-none-eabi --prefix=/usr/local/gdb-arm-none-eabi --with-expat
RUN make
RUN make install

# Make it the default gdb
RUN ln -s /usr/local/gdb-arm-none-eabi/bin/arm-none-eabi-gdb /usr/local/bin/gdb
ENV PATH="/usr/local/gdb-arm-none-eabi/bin/:${PATH}"