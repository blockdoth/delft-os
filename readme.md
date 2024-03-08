# Building
You will need to set some cmake variables in order to build successfully.
```
#!/bin/bash
cmake
  -DCMAKE_OBJCOPY=/usr/lib/arm-none-eabi/bin/objcopy /
  -DCMAKE_LINKER=/usr/bin/ld.lld-18                  /
  -DCMAKE_C_COMPILER=clang-18                        /
  -DGDB=gdb-multiarch                                /
  -DCMAKE_ASM_COMPILER=clang-18                      /
  -B build                                           /
  -S .                                               /
```
Other plausible values for values might be (if you are not using docker):
```
-DGDB=arm-none-eabi-gdb or gdb or gdb-multiarch
-DCMAKE_OBJCOPY=arm-none-eabi-objcopy
```