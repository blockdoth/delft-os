#!/bin/bash

qemu-system-arm -device loader,file=kernel.bin -m 512M -serial stdio -monitor none -M raspi0 -cpu arm1176 -nographic -S -s
