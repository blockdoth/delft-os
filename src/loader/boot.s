.global reset_handler

.section .vector, "ax" # Marked as ALLOC(a), so objcopy can extract it
init_sp: .word 0x4000
init_pc: .word reset_handler

.section .text
reset_handler:
    mov r0, #13
    mov r1, #37
    mov r2, #0
    add r2, r1, r0
loop:
    b loop
