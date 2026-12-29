/*
 * QNX 6.3.2 SH-4 dynamic executable minimal CRT0 (_start).
 * Aligned with stock CIC /dev/fs0 bin/cat startup sequence:
 *   - ldqnx.so.2 passes dl_fini/exit_fn in r0
 *   - initializes FPSCR = 0x000c0000
 *   - calls _init_libc(argc, argv, envp, auxv, exit_fn)
 *   - calls main(argc, argv, envp) -> exit(ret)
 */
    .text
    .align 2
    .global _start
    .type _start, @function
_start:
    mov.l   r0, @-r15
    mov.l   .L_fpscr, r4
    lds     r4, fpscr
    mov.l   @(4, r15), r4
    mov     r15, r5
    add     #8, r5
    mov     r4, r1
    shll2   r1
    mov     #4, r6
    add     r1, r6
    add     r5, r6
    mov     r6, r7
.L_scan_env:
    mov.l   @r7, r1
    tst     r1, r1
    bf.s    .L_scan_env
    add     #4, r7
    mov     r4, r10
    mov     r5, r11
    mov     r6, r12
    mov.l   .L_init_libc, r0
    jsr     @r0
    nop
    mov     r10, r4
    mov     r11, r5
    mov     r12, r6
    mov.l   .L_main, r1
    jsr     @r1
    nop
    mov     r0, r4
    mov.l   .L_exit, r1
    jmp     @r1
    nop

    .align 2
.L_fpscr:
    .long   0x000c0000
.L_init_libc:
    .long   _init_libc
.L_main:
    .long   main
.L_exit:
    .long   exit
