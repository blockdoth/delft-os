.global reset_handler

.section .vector, "ax" /* Marked as ALLOC(a), so objcopy can extract it */
b reset_handler
/*TODO: more exception handlers? */

.section .text
reset_handler:
    /*TODO: setup basic stack*/
    /*TODO: jump to C code*/
    mov r0, #13
    mov r1, #37
    mov r2, #0
    add r2, r1, r0
loop:
    b loop
