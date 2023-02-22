* Reset exception on section 2.12.12(ARM1176JZF-S)
    - PC is set to 0x0
    - high vector(?)
* Reset exception is called on power-on B1.5.1(ARMv6-m architecture)
    - Exception numbers B1.5.2
    - Exception vector table B1.5.3
        * offset 0: main stack pointer
        * offset `<exception_number>`: use the exception number table to figure out which exception
        * offset is in words (32-bit for us)
    - Reset pseudocode B1.5.5
        * makes exception vector table point to 0
        * meaning we should be able to load our code if we override the reset exception handler
        * *Odd:* even though our layout is this, results in GDB are different :(
            - 7th word (0x18) is the addr of `reset_handler` instead of 2nd (0x04)
            - **update:** This is due to how `-kernel` make QEMU load the elf file and then jump to the entry point
                Basically everything works because QEMU already handles the reset exception with `-kernel` and executes our first instruction

So the 2 manuals seem to be in contradition. One says we go to 0x00 the other says we get an addr from 0x04 and we go to it :)
* Seems line the `-kernel` option uses a QEMU bootloader to find and load the kernel
    - while this works, it doesn't really simulate the target device
    - we should find a way to load our image at address 0x00 (i.e no QEMU bootloader) `-device loader` might be the way
    - more promising candidates: `-bios`, `-pflash`
    - finally: `-device loader,file=<kernel.bin>` is the solution

Links:
* Manuals/specs
    * [ARMv6 architecture reference](https://developer.arm.com/documentation/ddi0419/e/)
    * [ARM1176JZF-S TRM](https://documentation-service.arm.com/static/5e8e294efd977155116a6ca3?token=)
    * [RPI 1B specs](https://raspberry-projects.com/pi/pi-hardware/raspberry-pi-model-b/hardware-general-specifications)
    * [RPI processor list](https://www.raspberrypi.com/documentation/computers/processors.html#bcm2835)
* Qemu
    * [QEMU RPI machines](https://www.qemu.org/docs/master/system/arm/raspi.html)
    * [QEMU boot without -kernel](https://stackoverflow.com/questions/43066645/can-arm-qemu-system-emulator-boot-from-card-image-without-kernel-param)
    * [QEMU boot process](https://www.qemu.org/2020/07/03/anatomy-of-a-boot/)
    * [QEMU -kernel vs -device loader vs -bios](https://stackoverflow.com/questions/58420670/qemu-bios-vs-kernel-vs-device-loader-file)
* Toolchain
    * [FPU compile options](https://embeddedartistry.com/blog/2017/10/11/demystifying-arm-floating-point-compiler-options/)
* Bootloader
    * [make objcopy extract the .vector section](https://github.com/riscv-collab/riscv-gnu-toolchain/issues/974)
