FROM debian:stable
RUN apt-get update
RUN apt-get -y upgrade
RUN apt-get -y install gcc-arm-none-eabi  --fix-missing
RUN apt-get -y install lld
RUN apt-get -y install cmake
RUN apt-get -y install qemu-system-arm

RUN apt-get -y install lsb-release
RUN apt-get -y install wget
RUN apt-get -y install software-properties-common
RUN apt-get -y install gnupg
RUN apt-get -y install git
RUN apt-get -y install gdb-multiarch --fix-missing

# install clang 18
RUN apt-get update
RUN apt-get -y upgrade
RUN wget https://apt.llvm.org/llvm.sh
RUN chmod +x llvm.sh
RUN yes '' | ./llvm.sh 18 all; yes '' | ./llvm.sh 18 all # It works for second time :/
