#!/bin/bash

# TODO: make this use clang
# * set CPU to what we are targeting
arm-none-eabi-as -mcpu=arm1176jzf-s -g boot.s -o boot.o
