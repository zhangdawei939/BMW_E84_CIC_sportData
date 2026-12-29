=== read_bits_8d2ab3c (0x8d2ab3c..0x8d2ac00) ===
08d2ab3c: 86 2f      mov.l	r8,@-r15
08d2ab3e: 96 2f      mov.l	r9,@-r15
08d2ab40: a6 2f      mov.l	r10,@-r15
08d2ab42: b6 2f      mov.l	r11,@-r15
08d2ab44: c6 2f      mov.l	r12,@-r15
08d2ab46: e6 2f      mov.l	r14,@-r15
08d2ab48: 22 4f      sts.l	pr,@-r15
08d2ab4a: 14 c7      mova	0x8d2ab9c,r0
08d2ab4c: 13 dc      mov.l	0x8d2ab9c,r12	! 5485c8  ; =0x5485c8
08d2ab4e: 0c 3c      add	r0,r12
08d2ab50: f3 6e      mov	r15,r14
08d2ab52: 43 68      mov	r4,r8
08d2ab54: 53 69      mov	r5,r9
08d2ab56: 63 6a      mov	r6,r10
08d2ab58: 73 6b      mov	r7,r11
08d2ab5a: 11 d1      mov.l	0x8d2aba0,r1	! 548ea  ; =0x548ea
08d2ab5c: 03 01      bsrf	r1  => CALL 0x8d7f44a
08d2ab5e: 0c 74      add	#12,r4
08d2ab60: 08 20      tst	r0,r0
08d2ab62: 06 8f      bf.s	0x8d2ab72
08d2ab64: 83 64      mov	r8,r4
08d2ab66: 09 e5      mov	#9,r5
08d2ab68: 0e d1      mov.l	0x8d2aba4,r1	! fffff95e  ; =0xfffff95e
08d2ab6a: 03 01      bsrf	r1  => CALL 0x8d2a4cc
08d2ab6c: 00 e6      mov	#0,r6
08d2ab6e: 0c a0      bra	0x8d2ab8a
08d2ab70: 09 00      nop
08d2ab72: 90 61      mov.b	@r9,r1
08d2ab74: 1c 61      extu.b	r1,r1
08d2ab76: a2 31      cmp/hs	r10,r1
08d2ab78: 02 8f      bf.s	0x8d2ab80
08d2ab7a: b6 31      cmp/hi	r11,r1
08d2ab7c: 05 8f      bf.s	0x8d2ab8a
08d2ab7e: 01 e0      mov	#1,r0
08d2ab80: 83 64      mov	r8,r4
08d2ab82: 11 e5      mov	#17,r5
08d2ab84: 08 d1      mov.l	0x8d2aba8,r1	! fffff942  ; =0xfffff942
08d2ab86: 03 01      bsrf	r1  => CALL 0x8d2a4cc
08d2ab88: 00 e6      mov	#0,r6
08d2ab8a: e3 6f      mov	r14,r15
08d2ab8c: 26 4f      lds.l	@r15+,pr
08d2ab8e: f6 6e      mov.l	@r15+,r14
08d2ab90: f6 6c      mov.l	@r15+,r12
08d2ab92: f6 6b      mov.l	@r15+,r11
08d2ab94: f6 6a      mov.l	@r15+,r10
08d2ab96: f6 69      mov.l	@r15+,r9
08d2ab98: 0b 00      rts
08d2ab9a: f6 68      mov.l	@r15+,r8
08d2ab9c: c8 85      mov.w	@(16,r12),r0
08d2ab9e: 54 00      mov.b	r5,@(r0,r0)
08d2aba0: ea 48      .word 0x48ea
08d2aba2: 05 00      mov.w	r0,@(r0,r0)
08d2aba4: 5e f9      fmac	fr0,fr5,fr9
08d2aba6: ff ff      .word 0xffff
08d2aba8: 42 f9      fmul	fr4,fr9
08d2abaa: ff ff      .word 0xffff
08d2abac: c6 2f      mov.l	r12,@-r15
08d2abae: e6 2f      mov.l	r14,@-r15
08d2abb0: 22 4f      sts.l	pr,@-r15
08d2abb2: 06 c7      mova	0x8d2abcc,r0
08d2abb4: 05 dc      mov.l	0x8d2abcc,r12	! 548598  ; =0x548598
08d2abb6: 0c 3c      add	r0,r12
08d2abb8: f3 6e      mov	r15,r14
08d2abba: 80 e6      mov	#-128,r6
08d2abbc: 04 d1      mov.l	0x8d2abd0,r1	! 12  ; =0x12
08d2abbe: 03 01      bsrf	r1  => CALL 0x8d2abd4
08d2abc0: 7f e7      mov	#127,r7
08d2abc2: e3 6f      mov	r14,r15
08d2abc4: 26 4f      lds.l	@r15+,pr
08d2abc6: f6 6e      mov.l	@r15+,r14
08d2abc8: 0b 00      rts
08d2abca: f6 6c      mov.l	@r15+,r12
08d2abcc: 98 85      mov.w	@(16,r9),r0
08d2abce: 54 00      mov.b	r5,@(r0,r0)
08d2abd0: 12 00      stc	gbr,r0
08d2abd2: 00 00      .word 0x0000
08d2abd4: 86 2f      mov.l	r8,@-r15
08d2abd6: 96 2f      mov.l	r9,@-r15
08d2abd8: a6 2f      mov.l	r10,@-r15
08d2abda: b6 2f      mov.l	r11,@-r15
08d2abdc: c6 2f      mov.l	r12,@-r15
08d2abde: e6 2f      mov.l	r14,@-r15
08d2abe0: 22 4f      sts.l	pr,@-r15
08d2abe2: 14 c7      mova	0x8d2ac34,r0
08d2abe4: 13 dc      mov.l	0x8d2ac34,r12  ; =0x548530
08d2abe6: 0c 3c      add	r0,r12
08d2abe8: f3 6e      mov	r15,r14
08d2abea: 43 68      mov	r4,r8
08d2abec: 53 69      mov	r5,r9
08d2abee: 63 6a      mov	r6,r10
08d2abf0: 73 6b      mov	r7,r11
08d2abf2: 11 d1      mov.l	0x8d2ac38,r1  ; =0x5488c
08d2abf4: 03 01      bsrf	r1  => CALL 0x8d7f484
08d2abf6: 0c 74      add	#12,r4
08d2abf8: 08 20      tst	r0,r0
08d2abfa: 06 8f      bf.s	0x8d2ac0a
08d2abfc: 83 64      mov	r8,r4
08d2abfe: 09 e5      mov	#9,r5
=== read_u16_8d2acf8 (0x8d2acf8..0x8d2ad94) ===
08d2acf8: 86 2f      mov.l	r8,@-r15
08d2acfa: 96 2f      mov.l	r9,@-r15
08d2acfc: a6 2f      mov.l	r10,@-r15
08d2acfe: b6 2f      mov.l	r11,@-r15
08d2ad00: c6 2f      mov.l	r12,@-r15
08d2ad02: e6 2f      mov.l	r14,@-r15
08d2ad04: 22 4f      sts.l	pr,@-r15
08d2ad06: 14 c7      mova	0x8d2ad58,r0
08d2ad08: 13 dc      mov.l	0x8d2ad58,r12	! 54840c  ; =0x54840c
08d2ad0a: 0c 3c      add	r0,r12
08d2ad0c: f3 6e      mov	r15,r14
08d2ad0e: 43 68      mov	r4,r8
08d2ad10: 53 69      mov	r5,r9
08d2ad12: 63 6a      mov	r6,r10
08d2ad14: 73 6b      mov	r7,r11
08d2ad16: 11 d1      mov.l	0x8d2ad5c,r1	! 547a4  ; =0x547a4
08d2ad18: 03 01      bsrf	r1  => CALL _Z10readUInt16P10IHmiStreamRt
08d2ad1a: 0c 74      add	#12,r4
08d2ad1c: 08 20      tst	r0,r0
08d2ad1e: 06 8f      bf.s	0x8d2ad2e
08d2ad20: 83 64      mov	r8,r4
08d2ad22: 09 e5      mov	#9,r5
08d2ad24: 0e d1      mov.l	0x8d2ad60,r1	! fffff7a2  ; =0xfffff7a2
08d2ad26: 03 01      bsrf	r1  => CALL 0x8d2a4cc
08d2ad28: 00 e6      mov	#0,r6
08d2ad2a: 0c a0      bra	0x8d2ad46
08d2ad2c: 09 00      nop
08d2ad2e: 91 61      mov.w	@r9,r1
08d2ad30: 1d 61      extu.w	r1,r1
08d2ad32: a2 31      cmp/hs	r10,r1
08d2ad34: 02 8f      bf.s	0x8d2ad3c
08d2ad36: b6 31      cmp/hi	r11,r1
08d2ad38: 05 8f      bf.s	0x8d2ad46
08d2ad3a: 01 e0      mov	#1,r0
08d2ad3c: 83 64      mov	r8,r4
08d2ad3e: 11 e5      mov	#17,r5
08d2ad40: 08 d1      mov.l	0x8d2ad64,r1	! fffff786  ; =0xfffff786
08d2ad42: 03 01      bsrf	r1  => CALL 0x8d2a4cc
08d2ad44: 00 e6      mov	#0,r6
08d2ad46: e3 6f      mov	r14,r15
08d2ad48: 26 4f      lds.l	@r15+,pr
08d2ad4a: f6 6e      mov.l	@r15+,r14
08d2ad4c: f6 6c      mov.l	@r15+,r12
08d2ad4e: f6 6b      mov.l	@r15+,r11
08d2ad50: f6 6a      mov.l	@r15+,r10
08d2ad52: f6 69      mov.l	@r15+,r9
08d2ad54: 0b 00      rts
08d2ad56: f6 68      mov.l	@r15+,r8
08d2ad58: 0c 84      mov.b	@(12,r0),r0
08d2ad5a: 54 00      mov.b	r5,@(r0,r0)
08d2ad5c: a4 47      .word 0x47a4
08d2ad5e: 05 00      mov.w	r0,@(r0,r0)
08d2ad60: a2 f7      fmul	fr10,fr7
08d2ad62: ff ff      .word 0xffff
08d2ad64: 86 f7      fmov	@(r0,r8),fr7
08d2ad66: ff ff      .word 0xffff
08d2ad68: c6 2f      mov.l	r12,@-r15
08d2ad6a: e6 2f      mov.l	r14,@-r15
08d2ad6c: 22 4f      sts.l	pr,@-r15
08d2ad6e: 07 c7      mova	0x8d2ad8c,r0
08d2ad70: 06 dc      mov.l	0x8d2ad8c,r12	! 5483d8  ; =0x5483d8
08d2ad72: 0c 3c      add	r0,r12
08d2ad74: 08 96      mov.w	0x8d2ad88,r6	! 8000  ; =-32768 (0x8000)
08d2ad76: 08 97      mov.w	0x8d2ad8a,r7	! 7fff  ; =32767 (0x7fff)
08d2ad78: 05 d1      mov.l	0x8d2ad90,r1	! 16  ; =0x16
08d2ad7a: 03 01      bsrf	r1  => CALL 0x8d2ad94
08d2ad7c: f3 6e      mov	r15,r14
08d2ad7e: e3 6f      mov	r14,r15
08d2ad80: 26 4f      lds.l	@r15+,pr
08d2ad82: f6 6e      mov.l	@r15+,r14
08d2ad84: 0b 00      rts
08d2ad86: f6 6c      mov.l	@r15+,r12
08d2ad88: 00 80      mov.b	r0,@(0,r0)
08d2ad8a: ff 7f      add	#-1,r15
08d2ad8c: d8 83      .word 0x83d8
08d2ad8e: 54 00      mov.b	r5,@(r0,r0)
08d2ad90: 16 00      mov.l	r1,@(r0,r0)
=== read_8d2ad94 (0x8d2ad94..0x8d2ae40) ===
08d2ad94: 86 2f      mov.l	r8,@-r15
08d2ad96: 96 2f      mov.l	r9,@-r15
08d2ad98: a6 2f      mov.l	r10,@-r15
08d2ad9a: b6 2f      mov.l	r11,@-r15
08d2ad9c: c6 2f      mov.l	r12,@-r15
08d2ad9e: e6 2f      mov.l	r14,@-r15
08d2ada0: 22 4f      sts.l	pr,@-r15
08d2ada2: 14 c7      mova	0x8d2adf4,r0
08d2ada4: 13 dc      mov.l	0x8d2adf4,r12	! 548370  ; =0x548370
08d2ada6: 0c 3c      add	r0,r12
08d2ada8: f3 6e      mov	r15,r14
08d2adaa: 43 68      mov	r4,r8
08d2adac: 53 69      mov	r5,r9
08d2adae: 63 6a      mov	r6,r10
08d2adb0: 73 6b      mov	r7,r11
08d2adb2: 11 d1      mov.l	0x8d2adf8,r1	! 5474c  ; =0x5474c
08d2adb4: 03 01      bsrf	r1  => CALL 0x8d7f504
08d2adb6: 0c 74      add	#12,r4
08d2adb8: 08 20      tst	r0,r0
08d2adba: 06 8f      bf.s	0x8d2adca
08d2adbc: 83 64      mov	r8,r4
08d2adbe: 09 e5      mov	#9,r5
08d2adc0: 0e d1      mov.l	0x8d2adfc,r1	! fffff706  ; =0xfffff706
08d2adc2: 03 01      bsrf	r1  => CALL 0x8d2a4cc
08d2adc4: 00 e6      mov	#0,r6
08d2adc6: 0b a0      bra	0x8d2ade0
08d2adc8: 09 00      nop
08d2adca: 91 65      mov.w	@r9,r5
08d2adcc: a3 35      cmp/ge	r10,r5
08d2adce: 02 8f      bf.s	0x8d2add6
08d2add0: b7 35      cmp/gt	r11,r5
08d2add2: 05 8f      bf.s	0x8d2ade0
08d2add4: 01 e0      mov	#1,r0
08d2add6: 83 64      mov	r8,r4
08d2add8: 11 e5      mov	#17,r5
08d2adda: 09 d1      mov.l	0x8d2ae00,r1	! fffff6ec  ; =0xfffff6ec
08d2addc: 03 01      bsrf	r1  => CALL 0x8d2a4cc
08d2adde: 00 e6      mov	#0,r6
08d2ade0: e3 6f      mov	r14,r15
08d2ade2: 26 4f      lds.l	@r15+,pr
08d2ade4: f6 6e      mov.l	@r15+,r14
08d2ade6: f6 6c      mov.l	@r15+,r12
08d2ade8: f6 6b      mov.l	@r15+,r11
08d2adea: f6 6a      mov.l	@r15+,r10
08d2adec: f6 69      mov.l	@r15+,r9
08d2adee: 0b 00      rts
08d2adf0: f6 68      mov.l	@r15+,r8
08d2adf2: 09 00      nop
08d2adf4: 70 83      .word 0x8370
08d2adf6: 54 00      mov.b	r5,@(r0,r0)
08d2adf8: 4c 47      shad	r4,r7
08d2adfa: 05 00      mov.w	r0,@(r0,r0)
08d2adfc: 06 f7      fmov	@(r0,r0),fr7
08d2adfe: ff ff      .word 0xffff
08d2ae00: ec f6      fmov	fr14,fr6
08d2ae02: ff ff      .word 0xffff
08d2ae04: c6 2f      mov.l	r12,@-r15
08d2ae06: e6 2f      mov.l	r14,@-r15
08d2ae08: 22 4f      sts.l	pr,@-r15
08d2ae0a: 06 c7      mova	0x8d2ae24,r0
08d2ae0c: 05 dc      mov.l	0x8d2ae24,r12	! 548340  ; =0x548340
08d2ae0e: 0c 3c      add	r0,r12
08d2ae10: f3 6e      mov	r15,r14
08d2ae12: 00 e6      mov	#0,r6
08d2ae14: 04 d1      mov.l	0x8d2ae28,r1	! 12  ; =0x12
08d2ae16: 03 01      bsrf	r1  => CALL 0x8d2ae2c
08d2ae18: ff e7      mov	#-1,r7
08d2ae1a: e3 6f      mov	r14,r15
08d2ae1c: 26 4f      lds.l	@r15+,pr
08d2ae1e: f6 6e      mov.l	@r15+,r14
08d2ae20: 0b 00      rts
08d2ae22: f6 6c      mov.l	@r15+,r12
08d2ae24: 40 83      .word 0x8340
08d2ae26: 54 00      mov.b	r5,@(r0,r0)
08d2ae28: 12 00      stc	gbr,r0
08d2ae2a: 00 00      .word 0x0000
08d2ae2c: 86 2f      mov.l	r8,@-r15
08d2ae2e: 96 2f      mov.l	r9,@-r15
08d2ae30: a6 2f      mov.l	r10,@-r15
08d2ae32: b6 2f      mov.l	r11,@-r15
08d2ae34: c6 2f      mov.l	r12,@-r15
08d2ae36: e6 2f      mov.l	r14,@-r15
08d2ae38: 22 4f      sts.l	pr,@-r15
08d2ae3a: 14 c7      mova	0x8d2ae8c,r0
08d2ae3c: 13 dc      mov.l	0x8d2ae8c,r12  ; =0x5482d8
08d2ae3e: 0c 3c      add	r0,r12
=== read_u8_8d2ab10 (0x8d2ab10..0x8d2ab3c) ===
08d2ab10: c6 2f      mov.l	r12,@-r15
08d2ab12: e6 2f      mov.l	r14,@-r15
08d2ab14: 22 4f      sts.l	pr,@-r15
08d2ab16: 07 c7      mova	0x8d2ab34,r0
08d2ab18: 06 dc      mov.l	0x8d2ab34,r12	! 548630  ; =0x548630
08d2ab1a: 0c 3c      add	r0,r12
08d2ab1c: f3 6e      mov	r15,r14
08d2ab1e: 07 97      mov.w	0x8d2ab30,r7	! ff  ; =255 (0xff)
08d2ab20: 05 d1      mov.l	0x8d2ab38,r1	! 16  ; =0x16
08d2ab22: 03 01      bsrf	r1  => CALL 0x8d2ab3c
08d2ab24: 00 e6      mov	#0,r6
08d2ab26: e3 6f      mov	r14,r15
08d2ab28: 26 4f      lds.l	@r15+,pr
08d2ab2a: f6 6e      mov.l	@r15+,r14
08d2ab2c: 0b 00      rts
08d2ab2e: f6 6c      mov.l	@r15+,r12
08d2ab30: ff 00      mac.l	@r15+,@r0+
08d2ab32: 09 00      nop
08d2ab34: 30 86      .word 0x8630
08d2ab36: 54 00      mov.b	r5,@(r0,r0)
08d2ab38: 16 00      mov.l	r1,@(r0,r0)
=== read_u16_8d2accc (0x8d2accc..0x8d2acf8) ===
08d2accc: c6 2f      mov.l	r12,@-r15
08d2acce: e6 2f      mov.l	r14,@-r15
08d2acd0: 22 4f      sts.l	pr,@-r15
08d2acd2: 06 c7      mova	0x8d2acec,r0
08d2acd4: 05 dc      mov.l	0x8d2acec,r12	! 548478  ; =0x548478
08d2acd6: 0c 3c      add	r0,r12
08d2acd8: f3 6e      mov	r15,r14
08d2acda: 05 d7      mov.l	0x8d2acf0,r7	! ffff  ; =0xffff
08d2acdc: 05 d1      mov.l	0x8d2acf4,r1	! 16  ; =0x16
08d2acde: 03 01      bsrf	r1  => CALL 0x8d2acf8
08d2ace0: 00 e6      mov	#0,r6
08d2ace2: e3 6f      mov	r14,r15
08d2ace4: 26 4f      lds.l	@r15+,pr
08d2ace6: f6 6e      mov.l	@r15+,r14
08d2ace8: 0b 00      rts
08d2acea: f6 6c      mov.l	@r15+,r12
08d2acec: 78 84      mov.b	@(8,r7),r0
08d2acee: 54 00      mov.b	r5,@(r0,r0)
08d2acf0: ff ff      .word 0xffff
08d2acf2: 00 00      .word 0x0000
08d2acf4: 16 00      mov.l	r1,@(r0,r0)
=== helper_8ce5074 (0x8ce5074..0x8ce5100) ===
08ce5074: 86 2f      mov.l	r8,@-r15
08ce5076: c6 2f      mov.l	r12,@-r15
08ce5078: e6 2f      mov.l	r14,@-r15
08ce507a: 22 4f      sts.l	pr,@-r15
08ce507c: 0c c7      mova	0x8ce50b0,r0
08ce507e: 0c dc      mov.l	0x8ce50b0,r12	! 58e0b4  ; =0x58e0b4
08ce5080: 0c 3c      add	r0,r12
08ce5082: fc 7f      add	#-4,r15
08ce5084: f3 6e      mov	r15,r14
08ce5086: 53 68      mov	r5,r8
08ce5088: 63 67      mov	r6,r7
08ce508a: e3 65      mov	r14,r5
08ce508c: 09 d1      mov.l	0x8ce50b4,r1	! 45aaa  ; =0x45aaa
08ce508e: 03 01      bsrf	r1  => CALL 0x8d2ab3c
08ce5090: 00 e6      mov	#0,r6
08ce5092: 08 20      tst	r0,r0
08ce5094: 04 8d      bt.s	0x8ce50a0
08ce5096: 00 e0      mov	#0,r0
08ce5098: e0 61      mov.b	@r14,r1
08ce509a: 1c 61      extu.b	r1,r1
08ce509c: 12 28      mov.l	r1,@r8
08ce509e: 01 e0      mov	#1,r0
08ce50a0: 04 7e      add	#4,r14
08ce50a2: e3 6f      mov	r14,r15
08ce50a4: 26 4f      lds.l	@r15+,pr
08ce50a6: f6 6e      mov.l	@r15+,r14
08ce50a8: f6 6c      mov.l	@r15+,r12
08ce50aa: 0b 00      rts
08ce50ac: f6 68      mov.l	@r15+,r8
08ce50ae: 09 00      nop
08ce50b0: b4 e0      mov	#-76,r0
08ce50b2: 58 00      sets
08ce50b4: aa 5a      mov.l	@(40,r10),r10
08ce50b6: 04 00      mov.b	r0,@(r0,r0)
08ce50b8: 86 2f      mov.l	r8,@-r15
08ce50ba: c6 2f      mov.l	r12,@-r15
08ce50bc: e6 2f      mov.l	r14,@-r15
08ce50be: 22 4f      sts.l	pr,@-r15
08ce50c0: 0c c7      mova	0x8ce50f4,r0
08ce50c2: 0c dc      mov.l	0x8ce50f4,r12	! 58e070  ; =0x58e070
08ce50c4: 0c 3c      add	r0,r12
08ce50c6: fc 7f      add	#-4,r15
08ce50c8: f3 6e      mov	r15,r14
08ce50ca: 53 68      mov	r5,r8
08ce50cc: 63 67      mov	r6,r7
08ce50ce: e3 65      mov	r14,r5
08ce50d0: 09 d1      mov.l	0x8ce50f8,r1	! 45a66  ; =0x45a66
08ce50d2: 03 01      bsrf	r1  => CALL 0x8d2ab3c
08ce50d4: 00 e6      mov	#0,r6
08ce50d6: 08 20      tst	r0,r0
08ce50d8: 04 8d      bt.s	0x8ce50e4
08ce50da: 00 e0      mov	#0,r0
08ce50dc: e0 61      mov.b	@r14,r1
08ce50de: 1c 61      extu.b	r1,r1
08ce50e0: 12 28      mov.l	r1,@r8
08ce50e2: 01 e0      mov	#1,r0
08ce50e4: 04 7e      add	#4,r14
08ce50e6: e3 6f      mov	r14,r15
08ce50e8: 26 4f      lds.l	@r15+,pr
08ce50ea: f6 6e      mov.l	@r15+,r14
08ce50ec: f6 6c      mov.l	@r15+,r12
08ce50ee: 0b 00      rts
08ce50f0: f6 68      mov.l	@r15+,r8
08ce50f2: 09 00      nop
08ce50f4: 70 e0      mov	#112,r0
08ce50f6: 58 00      sets
08ce50f8: 66 5a      mov.l	@(24,r6),r10
08ce50fa: 04 00      mov.b	r0,@(r0,r0)
08ce50fc: 86 2f      mov.l	r8,@-r15
08ce50fe: c6 2f      mov.l	r12,@-r15
=== helper_8ce4dbc (0x8ce4dbc..0x8ce4e00) ===
08ce4dbc: 86 2f      mov.l	r8,@-r15
08ce4dbe: c6 2f      mov.l	r12,@-r15
08ce4dc0: e6 2f      mov.l	r14,@-r15
08ce4dc2: 22 4f      sts.l	pr,@-r15
08ce4dc4: 0c c7      mova	0x8ce4df8,r0
08ce4dc6: 0c dc      mov.l	0x8ce4df8,r12	! 58e36c  ; =0x58e36c
08ce4dc8: 0c 3c      add	r0,r12
08ce4dca: fc 7f      add	#-4,r15
08ce4dcc: f3 6e      mov	r15,r14
08ce4dce: 53 68      mov	r5,r8
08ce4dd0: 63 67      mov	r6,r7
08ce4dd2: e3 65      mov	r14,r5
08ce4dd4: 09 d1      mov.l	0x8ce4dfc,r1	! 45d62  ; =0x45d62
08ce4dd6: 03 01      bsrf	r1  => CALL 0x8d2ab3c
08ce4dd8: 00 e6      mov	#0,r6
08ce4dda: 08 20      tst	r0,r0
08ce4ddc: 04 8d      bt.s	0x8ce4de8
08ce4dde: 00 e0      mov	#0,r0
08ce4de0: e0 61      mov.b	@r14,r1
08ce4de2: 1c 61      extu.b	r1,r1
08ce4de4: 12 28      mov.l	r1,@r8
08ce4de6: 01 e0      mov	#1,r0
08ce4de8: 04 7e      add	#4,r14
08ce4dea: e3 6f      mov	r14,r15
08ce4dec: 26 4f      lds.l	@r15+,pr
08ce4dee: f6 6e      mov.l	@r15+,r14
08ce4df0: f6 6c      mov.l	@r15+,r12
08ce4df2: 0b 00      rts
08ce4df4: f6 68      mov.l	@r15+,r8
08ce4df6: 09 00      nop
08ce4df8: 6c e3      mov	#108,r3
08ce4dfa: 58 00      sets
08ce4dfc: 62 5d      mov.l	@(8,r6),r13
08ce4dfe: 04 00      mov.b	r0,@(r0,r0)

### FktID=0x220  off=0x0b44  CClampStatus  vt=0x9239198 (_ZTVN11CPxyVehicle12CClampStatusE)
  vslots: [0]=0x8ce6094 [1]=0x8ce6048 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd375c [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd375c (159 insns) --
08cd375c: 86 2f      mov.l	r8,@-r15
08cd375e: 96 2f      mov.l	r9,@-r15
08cd3760: c6 2f      mov.l	r12,@-r15
08cd3762: e6 2f      mov.l	r14,@-r15
08cd3764: 22 4f      sts.l	pr,@-r15
08cd3766: 45 c7      mova	0x8cd387c,r0
08cd3768: 44 dc      mov.l	0x8cd387c,r12	! 59f8e8  ; =0x59f8e8
08cd376a: 0c 3c      add	r0,r12
08cd376c: f3 6e      mov	r15,r14
08cd376e: 43 69      mov	r4,r9
08cd3770: 53 61      mov	r5,r1
08cd3772: 08 71      add	#8,r1
08cd3774: 10 61      mov.b	@r1,r1
08cd3776: 1c 60      extu.b	r1,r0
08cd3778: 0e 88      cmp/eq	#14,r0
08cd377a: 64 8d      bt.s	0x8cd3846
08cd377c: 53 68      mov	r5,r8
08cd377e: 0e e1      mov	#14,r1
08cd3780: 17 30      cmp/gt	r1,r0
08cd3782: 05 8d      bt.s	0x8cd3790
08cd3784: 0f 88      cmp/eq	#15,r0
08cd3786: 0c 88      cmp/eq	#12,r0
08cd3788: 06 89      bt	0x8cd3798
08cd378a: 93 64      mov	r9,r4
08cd378c: 65 a0      bra	0x8cd385a
08cd378e: 0b e5      mov	#11,r5
08cd3790: 5e 89      bt	0x8cd3850
08cd3792: 93 64      mov	r9,r4
08cd3794: 61 a0      bra	0x8cd385a
08cd3796: 0b e5      mov	#11,r5
08cd3798: 39 d1      mov.l	0x8cd3880,r1	! 52ee6  ; =0x52ee6
08cd379a: 03 01      bsrf	r1  => CALL 0x8d26684
08cd379c: 00 e5      mov	#0,r5
08cd379e: 83 64      mov	r8,r4
08cd37a0: 93 65      mov	r9,r5
08cd37a2: 38 d1      mov.l	0x8cd3884,r1	! 57524  ; =0x57524
08cd37a4: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd37a6: 7c 75      add	#124,r5
08cd37a8: 08 20      tst	r0,r0
08cd37aa: 59 8d      bt.s	0x8cd3860
08cd37ac: 00 e0      mov	#0,r0
08cd37ae: 83 64      mov	r8,r4
08cd37b0: 5d 91      mov.w	0x8cd386e,r1	! 80  ; =128 (0x80)
08cd37b2: 93 65      mov	r9,r5
08cd37b4: 1c 35      add	r1,r5
08cd37b6: 34 d1      mov.l	0x8cd3888,r1	! efbc  ; =0xefbc
08cd37b8: 03 01      bsrf	r1  => CALL 0x8ce2778
08cd37ba: 03 e6      mov	#3,r6
08cd37bc: 08 20      tst	r0,r0
08cd37be: 4f 8d      bt.s	0x8cd3860
08cd37c0: 00 e0      mov	#0,r0
08cd37c2: 83 64      mov	r8,r4
08cd37c4: 54 91      mov.w	0x8cd3870,r1	! 84  ; =132 (0x84)
08cd37c6: 93 65      mov	r9,r5
08cd37c8: 1c 35      add	r1,r5
08cd37ca: 30 d1      mov.l	0x8cd388c,r1	! efec  ; =0xefec
08cd37cc: 03 01      bsrf	r1  => CALL 0x8ce27bc
08cd37ce: 03 e6      mov	#3,r6
08cd37d0: 08 20      tst	r0,r0
08cd37d2: 45 8d      bt.s	0x8cd3860
08cd37d4: 00 e0      mov	#0,r0
08cd37d6: 83 64      mov	r8,r4
08cd37d8: 4b 91      mov.w	0x8cd3872,r1	! 88  ; =136 (0x88)
08cd37da: 93 65      mov	r9,r5
08cd37dc: 1c 35      add	r1,r5
08cd37de: 2c d1      mov.l	0x8cd3890,r1	! f01c  ; =0xf01c
08cd37e0: 03 01      bsrf	r1  => CALL 0x8ce2800
08cd37e2: 03 e6      mov	#3,r6
08cd37e4: 08 20      tst	r0,r0
08cd37e6: 3b 8d      bt.s	0x8cd3860
08cd37e8: 00 e0      mov	#0,r0
08cd37ea: 83 64      mov	r8,r4
08cd37ec: 42 91      mov.w	0x8cd3874,r1	! 8c  ; =140 (0x8c)
08cd37ee: 93 65      mov	r9,r5
08cd37f0: 1c 35      add	r1,r5
08cd37f2: 28 d1      mov.l	0x8cd3894,r1	! f04c  ; =0xf04c
08cd37f4: 03 01      bsrf	r1  => CALL 0x8ce2844
08cd37f6: 03 e6      mov	#3,r6
08cd37f8: 08 20      tst	r0,r0
08cd37fa: 31 8d      bt.s	0x8cd3860
08cd37fc: 00 e0      mov	#0,r0
08cd37fe: 83 64      mov	r8,r4
08cd3800: 39 91      mov.w	0x8cd3876,r1	! 90  ; =144 (0x90)
08cd3802: 93 65      mov	r9,r5
08cd3804: 1c 35      add	r1,r5
08cd3806: 24 d1      mov.l	0x8cd3898,r1	! f07c  ; =0xf07c
08cd3808: 03 01      bsrf	r1  => CALL 0x8ce2888
08cd380a: 0f e6      mov	#15,r6
08cd380c: 08 20      tst	r0,r0
08cd380e: 27 8d      bt.s	0x8cd3860
08cd3810: 00 e0      mov	#0,r0
08cd3812: 83 64      mov	r8,r4
08cd3814: 30 91      mov.w	0x8cd3878,r1	! 94  ; =148 (0x94)
08cd3816: 93 65      mov	r9,r5
08cd3818: 1c 35      add	r1,r5
08cd381a: 20 d1      mov.l	0x8cd389c,r1  ; =0xf0ac
08cd381c: 03 01      bsrf	r1  => CALL 0x8ce28cc
08cd381e: 03 e6      mov	#3,r6
08cd3820: 08 20      tst	r0,r0
08cd3822: 1d 8d      bt.s	0x8cd3860
08cd3824: 00 e0      mov	#0,r0
08cd3826: 93 64      mov	r9,r4
08cd3828: 1d d1      mov.l	0x8cd38a0,r1  ; =0x52e56
08cd382a: 03 01      bsrf	r1  => CALL 0x8d26684
08cd382c: 01 e5      mov	#1,r5
08cd382e: 93 64      mov	r9,r4
08cd3830: 50 74      add	#80,r4
08cd3832: 1c d1      mov.l	0x8cd38a4,r1  ; =0xffe8aff4
08cd3834: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd3836: 93 65      mov	r9,r5
08cd3838: 93 64      mov	r9,r4
08cd383a: 70 74      add	#112,r4
08cd383c: 1a d1      mov.l	0x8cd38a8,r1  ; =0xffe8afea
08cd383e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd3840: 93 65      mov	r9,r5
08cd3842: 0d a0      bra	0x8cd3860
08cd3844: 01 e0      mov	#1,r0
08cd3846: 19 d1      mov.l	0x8cd38ac,r1  ; =0x53690
08cd3848: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd384a: 09 00      nop
08cd384c: 08 a0      bra	0x8cd3860
08cd384e: 09 00      nop
08cd3850: 17 d1      mov.l	0x8cd38b0,r1  ; =0x53686
08cd3852: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd3854: 09 00      nop
08cd3856: 03 a0      bra	0x8cd3860
08cd3858: 09 00      nop
08cd385a: 16 d1      mov.l	0x8cd38b4,r1  ; =0x52408
08cd385c: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd385e: 00 e6      mov	#0,r6
08cd3860: e3 6f      mov	r14,r15
08cd3862: 26 4f      lds.l	@r15+,pr
08cd3864: f6 6e      mov.l	@r15+,r14
08cd3866: f6 6c      mov.l	@r15+,r12
08cd3868: f6 69      mov.l	@r15+,r9
08cd386a: 0b 00      rts
08cd386c: f6 68      mov.l	@r15+,r8
08cd386e: 80 00      .word 0x0080
08cd3870: 84 00      mov.b	r8,@(r0,r0)
08cd3872: 88 00      .word 0x0088
08cd3874: 8c 00      mov.b	@(r0,r8),r0
08cd3876: 90 00      .word 0x0090
08cd3878: 94 00      mov.b	r9,@(r0,r0)
08cd387a: 09 00      nop
08cd387c: e8 f8      fmov	@r14,fr8
08cd387e: 59 00      .word 0x0059
08cd3880: e6 2e      mov.l	r14,@-r14
08cd3882: 05 00      mov.w	r0,@(r0,r0)
08cd3884: 24 75      add	#36,r5
08cd3886: 05 00      mov.w	r0,@(r0,r0)
08cd3888: bc ef      mov	#-68,r15
08cd388a: 00 00      .word 0x0000
08cd388c: ec ef      mov	#-20,r15
08cd388e: 00 00      .word 0x0000
08cd3890: 1c f0      fmov	fr1,fr0
08cd3892: 00 00      .word 0x0000
08cd3894: 4c f0      fmov	fr4,fr0
08cd3896: 00 00      .word 0x0000
08cd3898: 7c f0      fmov	fr7,fr0

### FktID=0x221  off=0x0bdc  CCarSpeed  vt=0x9239154 (_ZTVN11CPxyVehicle9CCarSpeedE)
  vslots: [0]=0x8ce6124 [1]=0x8ce60d8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd397c [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd397c (160 insns) --
08cd397c: 86 2f      mov.l	r8,@-r15
08cd397e: 96 2f      mov.l	r9,@-r15
08cd3980: c6 2f      mov.l	r12,@-r15
08cd3982: e6 2f      mov.l	r14,@-r15
08cd3984: 22 4f      sts.l	pr,@-r15
08cd3986: 24 c7      mova	0x8cd3a18,r0
08cd3988: 23 dc      mov.l	0x8cd3a18,r12	! 59f74c  ; =0x59f74c
08cd398a: 0c 3c      add	r0,r12
08cd398c: f3 6e      mov	r15,r14
08cd398e: 43 69      mov	r4,r9
08cd3990: 53 61      mov	r5,r1
08cd3992: 08 71      add	#8,r1
08cd3994: 10 61      mov.b	@r1,r1
08cd3996: 1c 60      extu.b	r1,r0
08cd3998: 0e 88      cmp/eq	#14,r0
08cd399a: 28 8d      bt.s	0x8cd39ee
08cd399c: 53 68      mov	r5,r8
08cd399e: 0e e1      mov	#14,r1
08cd39a0: 17 30      cmp/gt	r1,r0
08cd39a2: 05 8d      bt.s	0x8cd39b0
08cd39a4: 0f 88      cmp/eq	#15,r0
08cd39a6: 0c 88      cmp/eq	#12,r0
08cd39a8: 06 89      bt	0x8cd39b8
08cd39aa: 93 64      mov	r9,r4
08cd39ac: 29 a0      bra	0x8cd3a02
08cd39ae: 0b e5      mov	#11,r5
08cd39b0: 22 89      bt	0x8cd39f8
08cd39b2: 93 64      mov	r9,r4
08cd39b4: 25 a0      bra	0x8cd3a02
08cd39b6: 0b e5      mov	#11,r5
08cd39b8: 18 d1      mov.l	0x8cd3a1c,r1	! 52cc6  ; =0x52cc6
08cd39ba: 03 01      bsrf	r1  => CALL 0x8d26684
08cd39bc: 00 e5      mov	#0,r5
08cd39be: 83 64      mov	r8,r4
08cd39c0: 93 65      mov	r9,r5
08cd39c2: 17 d1      mov.l	0x8cd3a20,r1	! 57304  ; =0x57304
08cd39c4: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd39c6: 7c 75      add	#124,r5
08cd39c8: 08 20      tst	r0,r0
08cd39ca: 1d 8d      bt.s	0x8cd3a08
08cd39cc: 00 e0      mov	#0,r0
08cd39ce: 93 64      mov	r9,r4
08cd39d0: 14 d1      mov.l	0x8cd3a24,r1	! 52cae  ; =0x52cae
08cd39d2: 03 01      bsrf	r1  => CALL 0x8d26684
08cd39d4: 01 e5      mov	#1,r5
08cd39d6: 93 64      mov	r9,r4
08cd39d8: 50 74      add	#80,r4
08cd39da: 13 d1      mov.l	0x8cd3a28,r1	! ffe8ae4c  ; =0xffe8ae4c
08cd39dc: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd39de: 93 65      mov	r9,r5
08cd39e0: 93 64      mov	r9,r4
08cd39e2: 70 74      add	#112,r4
08cd39e4: 11 d1      mov.l	0x8cd3a2c,r1	! ffe8ae42  ; =0xffe8ae42
08cd39e6: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd39e8: 93 65      mov	r9,r5
08cd39ea: 0d a0      bra	0x8cd3a08
08cd39ec: 01 e0      mov	#1,r0
08cd39ee: 10 d1      mov.l	0x8cd3a30,r1	! 534e8  ; =0x534e8
08cd39f0: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd39f2: 09 00      nop
08cd39f4: 08 a0      bra	0x8cd3a08
08cd39f6: 09 00      nop
08cd39f8: 0e d1      mov.l	0x8cd3a34,r1	! 534de  ; =0x534de
08cd39fa: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd39fc: 09 00      nop
08cd39fe: 03 a0      bra	0x8cd3a08
08cd3a00: 09 00      nop
08cd3a02: 0d d1      mov.l	0x8cd3a38,r1	! 52260  ; =0x52260
08cd3a04: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd3a06: 00 e6      mov	#0,r6
08cd3a08: e3 6f      mov	r14,r15
08cd3a0a: 26 4f      lds.l	@r15+,pr
08cd3a0c: f6 6e      mov.l	@r15+,r14
08cd3a0e: f6 6c      mov.l	@r15+,r12
08cd3a10: f6 69      mov.l	@r15+,r9
08cd3a12: 0b 00      rts
08cd3a14: f6 68      mov.l	@r15+,r8
08cd3a16: 09 00      nop
08cd3a18: 4c f7      fmov	fr4,fr7
08cd3a1a: 59 00      .word 0x0059
08cd3a1c: c6 2c      mov.l	r12,@-r12
08cd3a1e: 05 00      mov.w	r0,@(r0,r0)
08cd3a20: 04 73      add	#4,r3
08cd3a22: 05 00      mov.w	r0,@(r0,r0)
08cd3a24: ae 2c      mulu.w	r10,r12
08cd3a26: 05 00      mov.w	r0,@(r0,r0)
08cd3a28: 4c ae      bra	0x8cd36c4
08cd3a2a: e8 ff      fmov	@r14,fr15
08cd3a2c: 42 ae      bra	0x8cd36b4
08cd3a2e: e8 ff      fmov	@r14,fr15
08cd3a30: e8 34      sub	r14,r4
08cd3a32: 05 00      mov.w	r0,@(r0,r0)
08cd3a34: de 34      addc	r13,r4
08cd3a36: 05 00      mov.w	r0,@(r0,r0)
08cd3a38: 60 22      mov.b	r6,@r2
08cd3a3a: 05 00      mov.w	r0,@(r0,r0)
08cd3a3c: 86 2f      mov.l	r8,@-r15
08cd3a3e: 96 2f      mov.l	r9,@-r15
08cd3a40: c6 2f      mov.l	r12,@-r15
08cd3a42: e6 2f      mov.l	r14,@-r15
08cd3a44: 22 4f      sts.l	pr,@-r15
08cd3a46: 24 c7      mova	0x8cd3ad8,r0
08cd3a48: 23 dc      mov.l	0x8cd3ad8,r12  ; =0x59f68c
08cd3a4a: 0c 3c      add	r0,r12
08cd3a4c: f3 6e      mov	r15,r14
08cd3a4e: 43 69      mov	r4,r9
08cd3a50: 53 61      mov	r5,r1
08cd3a52: 08 71      add	#8,r1
08cd3a54: 10 61      mov.b	@r1,r1
08cd3a56: 1c 60      extu.b	r1,r0
08cd3a58: 0e 88      cmp/eq	#14,r0
08cd3a5a: 28 8d      bt.s	0x8cd3aae
08cd3a5c: 53 68      mov	r5,r8
08cd3a5e: 0e e1      mov	#14,r1
08cd3a60: 17 30      cmp/gt	r1,r0
08cd3a62: 05 8d      bt.s	0x8cd3a70
08cd3a64: 0f 88      cmp/eq	#15,r0
08cd3a66: 0c 88      cmp/eq	#12,r0
08cd3a68: 06 89      bt	0x8cd3a78
08cd3a6a: 93 64      mov	r9,r4
08cd3a6c: 29 a0      bra	0x8cd3ac2
08cd3a6e: 0b e5      mov	#11,r5
08cd3a70: 22 89      bt	0x8cd3ab8
08cd3a72: 93 64      mov	r9,r4
08cd3a74: 25 a0      bra	0x8cd3ac2
08cd3a76: 0b e5      mov	#11,r5
08cd3a78: 18 d1      mov.l	0x8cd3adc,r1  ; =0x52c06
08cd3a7a: 03 01      bsrf	r1  => CALL 0x8d26684
08cd3a7c: 00 e5      mov	#0,r5
08cd3a7e: 83 64      mov	r8,r4
08cd3a80: 93 65      mov	r9,r5
08cd3a82: 17 d1      mov.l	0x8cd3ae0,r1  ; =0x57088
08cd3a84: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd3a86: 7c 75      add	#124,r5
08cd3a88: 08 20      tst	r0,r0
08cd3a8a: 1d 8d      bt.s	0x8cd3ac8
08cd3a8c: 00 e0      mov	#0,r0
08cd3a8e: 93 64      mov	r9,r4
08cd3a90: 14 d1      mov.l	0x8cd3ae4,r1  ; =0x52bee
08cd3a92: 03 01      bsrf	r1  => CALL 0x8d26684
08cd3a94: 01 e5      mov	#1,r5
08cd3a96: 93 64      mov	r9,r4
08cd3a98: 50 74      add	#80,r4
08cd3a9a: 13 d1      mov.l	0x8cd3ae8,r1  ; =0xffe8ad8c
08cd3a9c: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd3a9e: 93 65      mov	r9,r5
08cd3aa0: 93 64      mov	r9,r4
08cd3aa2: 70 74      add	#112,r4
08cd3aa4: 11 d1      mov.l	0x8cd3aec,r1  ; =0xffe8ad82
08cd3aa6: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd3aa8: 93 65      mov	r9,r5
08cd3aaa: 0d a0      bra	0x8cd3ac8
08cd3aac: 01 e0      mov	#1,r0
08cd3aae: 10 d1      mov.l	0x8cd3af0,r1  ; =0x53428
08cd3ab0: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd3ab2: 09 00      nop
08cd3ab4: 08 a0      bra	0x8cd3ac8
08cd3ab6: 09 00      nop
08cd3ab8: 0e d1      mov.l	0x8cd3af4,r1  ; =0x5341e
08cd3aba: 03 01      bsrf	r1  => CALL 0x8d26edc

### FktID=0x228  off=0x0e74  CGearBox  vt=0x9239000 (_ZTVN11CPxyVehicle8CGearBoxE)
  vslots: [0]=0x8ce63f4 [1]=0x8ce63a8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd4188 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd4188 (160 insns) --
08cd4188: 86 2f      mov.l	r8,@-r15
08cd418a: 96 2f      mov.l	r9,@-r15
08cd418c: c6 2f      mov.l	r12,@-r15
08cd418e: e6 2f      mov.l	r14,@-r15
08cd4190: 22 4f      sts.l	pr,@-r15
08cd4192: 24 c7      mova	0x8cd4224,r0
08cd4194: 23 dc      mov.l	0x8cd4224,r12	! 59ef40  ; =0x59ef40
08cd4196: 0c 3c      add	r0,r12
08cd4198: f3 6e      mov	r15,r14
08cd419a: 43 69      mov	r4,r9
08cd419c: 53 61      mov	r5,r1
08cd419e: 08 71      add	#8,r1
08cd41a0: 10 61      mov.b	@r1,r1
08cd41a2: 1c 60      extu.b	r1,r0
08cd41a4: 0e 88      cmp/eq	#14,r0
08cd41a6: 29 8d      bt.s	0x8cd41fc
08cd41a8: 53 68      mov	r5,r8
08cd41aa: 0e e1      mov	#14,r1
08cd41ac: 17 30      cmp/gt	r1,r0
08cd41ae: 05 8d      bt.s	0x8cd41bc
08cd41b0: 0f 88      cmp/eq	#15,r0
08cd41b2: 0c 88      cmp/eq	#12,r0
08cd41b4: 06 89      bt	0x8cd41c4
08cd41b6: 93 64      mov	r9,r4
08cd41b8: 2a a0      bra	0x8cd4210
08cd41ba: 0b e5      mov	#11,r5
08cd41bc: 23 89      bt	0x8cd4206
08cd41be: 93 64      mov	r9,r4
08cd41c0: 26 a0      bra	0x8cd4210
08cd41c2: 0b e5      mov	#11,r5
08cd41c4: 18 d1      mov.l	0x8cd4228,r1	! 524ba  ; =0x524ba
08cd41c6: 03 01      bsrf	r1  => CALL 0x8d26684
08cd41c8: 00 e5      mov	#0,r5
08cd41ca: 83 64      mov	r8,r4
08cd41cc: 93 65      mov	r9,r5
08cd41ce: 7c 75      add	#124,r5
08cd41d0: 16 d1      mov.l	0x8cd422c,r1	! e88e  ; =0xe88e
08cd41d2: 03 01      bsrf	r1  => CALL 0x8ce2a64
08cd41d4: 0f e6      mov	#15,r6
08cd41d6: 08 20      tst	r0,r0
08cd41d8: 1d 8d      bt.s	0x8cd4216
08cd41da: 00 e0      mov	#0,r0
08cd41dc: 93 64      mov	r9,r4
08cd41de: 14 d1      mov.l	0x8cd4230,r1	! 524a0  ; =0x524a0
08cd41e0: 03 01      bsrf	r1  => CALL 0x8d26684
08cd41e2: 01 e5      mov	#1,r5
08cd41e4: 93 64      mov	r9,r4
08cd41e6: 50 74      add	#80,r4
08cd41e8: 12 d1      mov.l	0x8cd4234,r1	! ffe8a63e  ; =0xffe8a63e
08cd41ea: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd41ec: 93 65      mov	r9,r5
08cd41ee: 93 64      mov	r9,r4
08cd41f0: 70 74      add	#112,r4
08cd41f2: 11 d1      mov.l	0x8cd4238,r1	! ffe8a634  ; =0xffe8a634
08cd41f4: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd41f6: 93 65      mov	r9,r5
08cd41f8: 0d a0      bra	0x8cd4216
08cd41fa: 01 e0      mov	#1,r0
08cd41fc: 0f d1      mov.l	0x8cd423c,r1	! 52cda  ; =0x52cda
08cd41fe: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd4200: 09 00      nop
08cd4202: 08 a0      bra	0x8cd4216
08cd4204: 09 00      nop
08cd4206: 0e d1      mov.l	0x8cd4240,r1	! 52cd0  ; =0x52cd0
08cd4208: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd420a: 09 00      nop
08cd420c: 03 a0      bra	0x8cd4216
08cd420e: 09 00      nop
08cd4210: 0c d1      mov.l	0x8cd4244,r1	! 51a52  ; =0x51a52
08cd4212: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4214: 00 e6      mov	#0,r6
08cd4216: e3 6f      mov	r14,r15
08cd4218: 26 4f      lds.l	@r15+,pr
08cd421a: f6 6e      mov.l	@r15+,r14
08cd421c: f6 6c      mov.l	@r15+,r12
08cd421e: f6 69      mov.l	@r15+,r9
08cd4220: 0b 00      rts
08cd4222: f6 68      mov.l	@r15+,r8
08cd4224: 40 ef      mov	#64,r15
08cd4226: 59 00      .word 0x0059
08cd4228: ba 24      xor	r11,r4
08cd422a: 05 00      mov.w	r0,@(r0,r0)
08cd422c: 8e e8      mov	#-114,r8
08cd422e: 00 00      .word 0x0000
08cd4230: a0 24      mov.b	r10,@r4
08cd4232: 05 00      mov.w	r0,@(r0,r0)
08cd4234: 3e a6      bra	0x8cd4eb4
08cd4236: e8 ff      fmov	@r14,fr15
08cd4238: 34 a6      bra	0x8cd4ea4
08cd423a: e8 ff      fmov	@r14,fr15
08cd423c: da 2c      xor	r13,r12
08cd423e: 05 00      mov.w	r0,@(r0,r0)
08cd4240: d0 2c      mov.b	r13,@r12
08cd4242: 05 00      mov.w	r0,@(r0,r0)
08cd4244: 52 1a      mov.l	r5,@(8,r10)
08cd4246: 05 00      mov.w	r0,@(r0,r0)
08cd4248: 86 2f      mov.l	r8,@-r15
08cd424a: 96 2f      mov.l	r9,@-r15
08cd424c: c6 2f      mov.l	r12,@-r15
08cd424e: e6 2f      mov.l	r14,@-r15
08cd4250: 22 4f      sts.l	pr,@-r15
08cd4252: 24 c7      mova	0x8cd42e4,r0
08cd4254: 23 dc      mov.l	0x8cd42e4,r12  ; =0x59ee80
08cd4256: 0c 3c      add	r0,r12
08cd4258: f3 6e      mov	r15,r14
08cd425a: 43 69      mov	r4,r9
08cd425c: 53 61      mov	r5,r1
08cd425e: 08 71      add	#8,r1
08cd4260: 10 61      mov.b	@r1,r1
08cd4262: 1c 60      extu.b	r1,r0
08cd4264: 0e 88      cmp/eq	#14,r0
08cd4266: 29 8d      bt.s	0x8cd42bc
08cd4268: 53 68      mov	r5,r8
08cd426a: 0e e1      mov	#14,r1
08cd426c: 17 30      cmp/gt	r1,r0
08cd426e: 05 8d      bt.s	0x8cd427c
08cd4270: 0f 88      cmp/eq	#15,r0
08cd4272: 0c 88      cmp/eq	#12,r0
08cd4274: 06 89      bt	0x8cd4284
08cd4276: 93 64      mov	r9,r4
08cd4278: 2a a0      bra	0x8cd42d0
08cd427a: 0b e5      mov	#11,r5
08cd427c: 23 89      bt	0x8cd42c6
08cd427e: 93 64      mov	r9,r4
08cd4280: 26 a0      bra	0x8cd42d0
08cd4282: 0b e5      mov	#11,r5
08cd4284: 18 d1      mov.l	0x8cd42e8,r1  ; =0x523fa
08cd4286: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4288: 00 e5      mov	#0,r5
08cd428a: 83 64      mov	r8,r4
08cd428c: 93 65      mov	r9,r5
08cd428e: 7c 75      add	#124,r5
08cd4290: 16 d1      mov.l	0x8cd42ec,r1  ; =0xe812
08cd4292: 03 01      bsrf	r1  => CALL 0x8ce2aa8
08cd4294: 07 e6      mov	#7,r6
08cd4296: 08 20      tst	r0,r0
08cd4298: 1d 8d      bt.s	0x8cd42d6
08cd429a: 00 e0      mov	#0,r0
08cd429c: 93 64      mov	r9,r4
08cd429e: 14 d1      mov.l	0x8cd42f0,r1  ; =0x523e0
08cd42a0: 03 01      bsrf	r1  => CALL 0x8d26684
08cd42a2: 01 e5      mov	#1,r5
08cd42a4: 93 64      mov	r9,r4
08cd42a6: 50 74      add	#80,r4
08cd42a8: 12 d1      mov.l	0x8cd42f4,r1  ; =0xffe8a57e
08cd42aa: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd42ac: 93 65      mov	r9,r5
08cd42ae: 93 64      mov	r9,r4
08cd42b0: 70 74      add	#112,r4
08cd42b2: 11 d1      mov.l	0x8cd42f8,r1  ; =0xffe8a574
08cd42b4: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd42b6: 93 65      mov	r9,r5
08cd42b8: 0d a0      bra	0x8cd42d6
08cd42ba: 01 e0      mov	#1,r0
08cd42bc: 0f d1      mov.l	0x8cd42fc,r1  ; =0x52c1a
08cd42be: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd42c0: 09 00      nop
08cd42c2: 08 a0      bra	0x8cd42d6
08cd42c4: 09 00      nop
08cd42c6: 0e d1      mov.l	0x8cd4300,r1  ; =0x52c10

### FktID=0x22b  off=0x0ff4  CEngineStatus  vt=0x9238f34 (_ZTVN11CPxyVehicle13CEngineStatusE)
  vslots: [0]=0x8ce65a4 [1]=0x8ce6558 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd4550 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd4550 (160 insns) --
08cd4550: 86 2f      mov.l	r8,@-r15
08cd4552: 96 2f      mov.l	r9,@-r15
08cd4554: c6 2f      mov.l	r12,@-r15
08cd4556: e6 2f      mov.l	r14,@-r15
08cd4558: 22 4f      sts.l	pr,@-r15
08cd455a: 24 c7      mova	0x8cd45ec,r0
08cd455c: 23 dc      mov.l	0x8cd45ec,r12	! 59eb78  ; =0x59eb78
08cd455e: 0c 3c      add	r0,r12
08cd4560: f3 6e      mov	r15,r14
08cd4562: 43 69      mov	r4,r9
08cd4564: 53 61      mov	r5,r1
08cd4566: 08 71      add	#8,r1
08cd4568: 10 61      mov.b	@r1,r1
08cd456a: 1c 60      extu.b	r1,r0
08cd456c: 0e 88      cmp/eq	#14,r0
08cd456e: 29 8d      bt.s	0x8cd45c4
08cd4570: 53 68      mov	r5,r8
08cd4572: 0e e1      mov	#14,r1
08cd4574: 17 30      cmp/gt	r1,r0
08cd4576: 05 8d      bt.s	0x8cd4584
08cd4578: 0f 88      cmp/eq	#15,r0
08cd457a: 0c 88      cmp/eq	#12,r0
08cd457c: 06 89      bt	0x8cd458c
08cd457e: 93 64      mov	r9,r4
08cd4580: 2a a0      bra	0x8cd45d8
08cd4582: 0b e5      mov	#11,r5
08cd4584: 23 89      bt	0x8cd45ce
08cd4586: 93 64      mov	r9,r4
08cd4588: 26 a0      bra	0x8cd45d8
08cd458a: 0b e5      mov	#11,r5
08cd458c: 18 d1      mov.l	0x8cd45f0,r1	! 520f2  ; =0x520f2
08cd458e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4590: 00 e5      mov	#0,r5
08cd4592: 83 64      mov	r8,r4
08cd4594: 93 65      mov	r9,r5
08cd4596: 7c 75      add	#124,r5
08cd4598: 16 d1      mov.l	0x8cd45f4,r1	! e592  ; =0xe592
08cd459a: 03 01      bsrf	r1  => CALL 0x8ce2b30
08cd459c: 03 e6      mov	#3,r6
08cd459e: 08 20      tst	r0,r0
08cd45a0: 1d 8d      bt.s	0x8cd45de
08cd45a2: 00 e0      mov	#0,r0
08cd45a4: 93 64      mov	r9,r4
08cd45a6: 14 d1      mov.l	0x8cd45f8,r1	! 520d8  ; =0x520d8
08cd45a8: 03 01      bsrf	r1  => CALL 0x8d26684
08cd45aa: 01 e5      mov	#1,r5
08cd45ac: 93 64      mov	r9,r4
08cd45ae: 50 74      add	#80,r4
08cd45b0: 12 d1      mov.l	0x8cd45fc,r1	! ffe8a276  ; =0xffe8a276
08cd45b2: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd45b4: 93 65      mov	r9,r5
08cd45b6: 93 64      mov	r9,r4
08cd45b8: 70 74      add	#112,r4
08cd45ba: 11 d1      mov.l	0x8cd4600,r1	! ffe8a26c  ; =0xffe8a26c
08cd45bc: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd45be: 93 65      mov	r9,r5
08cd45c0: 0d a0      bra	0x8cd45de
08cd45c2: 01 e0      mov	#1,r0
08cd45c4: 0f d1      mov.l	0x8cd4604,r1	! 52912  ; =0x52912
08cd45c6: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd45c8: 09 00      nop
08cd45ca: 08 a0      bra	0x8cd45de
08cd45cc: 09 00      nop
08cd45ce: 0e d1      mov.l	0x8cd4608,r1	! 52908  ; =0x52908
08cd45d0: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd45d2: 09 00      nop
08cd45d4: 03 a0      bra	0x8cd45de
08cd45d6: 09 00      nop
08cd45d8: 0c d1      mov.l	0x8cd460c,r1	! 5168a  ; =0x5168a
08cd45da: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd45dc: 00 e6      mov	#0,r6
08cd45de: e3 6f      mov	r14,r15
08cd45e0: 26 4f      lds.l	@r15+,pr
08cd45e2: f6 6e      mov.l	@r15+,r14
08cd45e4: f6 6c      mov.l	@r15+,r12
08cd45e6: f6 69      mov.l	@r15+,r9
08cd45e8: 0b 00      rts
08cd45ea: f6 68      mov.l	@r15+,r8
08cd45ec: 78 eb      mov	#120,r11
08cd45ee: 59 00      .word 0x0059
08cd45f0: f2 20      mov.l	r15,@r0
08cd45f2: 05 00      mov.w	r0,@(r0,r0)
08cd45f4: 92 e5      mov	#-110,r5
08cd45f6: 00 00      .word 0x0000
08cd45f8: d8 20      tst	r13,r0
08cd45fa: 05 00      mov.w	r0,@(r0,r0)
08cd45fc: 76 a2      bra	0x8cd4aec
08cd45fe: e8 ff      fmov	@r14,fr15
08cd4600: 6c a2      bra	0x8cd4adc
08cd4602: e8 ff      fmov	@r14,fr15
08cd4604: 12 29      mov.l	r1,@r9
08cd4606: 05 00      mov.w	r0,@(r0,r0)
08cd4608: 08 29      tst	r0,r9
08cd460a: 05 00      mov.w	r0,@(r0,r0)
08cd460c: 8a 16      mov.l	r8,@(40,r6)
08cd460e: 05 00      mov.w	r0,@(r0,r0)
08cd4610: 86 2f      mov.l	r8,@-r15
08cd4612: 96 2f      mov.l	r9,@-r15
08cd4614: c6 2f      mov.l	r12,@-r15
08cd4616: e6 2f      mov.l	r14,@-r15
08cd4618: 22 4f      sts.l	pr,@-r15
08cd461a: 0e c7      mova	0x8cd4654,r0
08cd461c: 0d dc      mov.l	0x8cd4654,r12	! 59eb10  ; =0x59eb10
08cd461e: 0c 3c      add	r0,r12
08cd4620: f3 6e      mov	r15,r14
08cd4622: 43 68      mov	r4,r8
08cd4624: 0c d1      mov.l	0x8cd4658,r1	! 521a6  ; =0x521a6
08cd4626: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd4628: 53 69      mov	r5,r9
08cd462a: 08 20      tst	r0,r0
08cd462c: 07 8f      bf.s	0x8cd463e
08cd462e: 83 61      mov	r8,r1
08cd4630: 83 64      mov	r8,r4
08cd4632: 02 e5      mov	#2,r5
08cd4634: 09 d1      mov.l	0x8cd465c,r1	! 5162e  ; =0x5162e
08cd4636: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4638: 00 e6      mov	#0,r6
08cd463a: 04 a0      bra	0x8cd4646
08cd463c: 09 00      nop
08cd463e: 40 71      add	#64,r1
08cd4640: 1f 51      mov.l	@(60,r1),r1
08cd4642: 12 29      mov.l	r1,@r9
08cd4644: 01 e0      mov	#1,r0
08cd4646: e3 6f      mov	r14,r15
08cd4648: 26 4f      lds.l	@r15+,pr
08cd464a: f6 6e      mov.l	@r15+,r14
08cd464c: f6 6c      mov.l	@r15+,r12
08cd464e: f6 69      mov.l	@r15+,r9
08cd4650: 0b 00      rts
08cd4652: f6 68      mov.l	@r15+,r8
08cd4654: 10 eb      mov	#16,r11
08cd4656: 59 00      .word 0x0059
08cd4658: a6 21      mov.l	r10,@-r1
08cd465a: 05 00      mov.w	r0,@(r0,r0)
08cd465c: 2e 16      mov.l	r2,@(56,r6)
08cd465e: 05 00      mov.w	r0,@(r0,r0)
08cd4660: 86 2f      mov.l	r8,@-r15
08cd4662: 96 2f      mov.l	r9,@-r15
08cd4664: c6 2f      mov.l	r12,@-r15
08cd4666: e6 2f      mov.l	r14,@-r15
08cd4668: 22 4f      sts.l	pr,@-r15
08cd466a: 24 c7      mova	0x8cd46fc,r0
08cd466c: 23 dc      mov.l	0x8cd46fc,r12  ; =0x59ea68
08cd466e: 0c 3c      add	r0,r12
08cd4670: f3 6e      mov	r15,r14
08cd4672: 43 69      mov	r4,r9
08cd4674: 53 61      mov	r5,r1
08cd4676: 08 71      add	#8,r1
08cd4678: 10 61      mov.b	@r1,r1
08cd467a: 1c 60      extu.b	r1,r0
08cd467c: 0e 88      cmp/eq	#14,r0
08cd467e: 29 8d      bt.s	0x8cd46d4
08cd4680: 53 68      mov	r5,r8
08cd4682: 0e e1      mov	#14,r1
08cd4684: 17 30      cmp/gt	r1,r0
08cd4686: 05 8d      bt.s	0x8cd4694
08cd4688: 0f 88      cmp/eq	#15,r0
08cd468a: 0c 88      cmp/eq	#12,r0
08cd468c: 06 89      bt	0x8cd469c
08cd468e: 93 64      mov	r9,r4

### FktID=0x22c  off=0x1074  CReverseGear  vt=0x9238ef0 (_ZTVN11CPxyVehicle12CReverseGearE)
  vslots: [0]=0x8ce6634 [1]=0x8ce65e8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd4660 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd4660 (160 insns) --
08cd4660: 86 2f      mov.l	r8,@-r15
08cd4662: 96 2f      mov.l	r9,@-r15
08cd4664: c6 2f      mov.l	r12,@-r15
08cd4666: e6 2f      mov.l	r14,@-r15
08cd4668: 22 4f      sts.l	pr,@-r15
08cd466a: 24 c7      mova	0x8cd46fc,r0
08cd466c: 23 dc      mov.l	0x8cd46fc,r12	! 59ea68  ; =0x59ea68
08cd466e: 0c 3c      add	r0,r12
08cd4670: f3 6e      mov	r15,r14
08cd4672: 43 69      mov	r4,r9
08cd4674: 53 61      mov	r5,r1
08cd4676: 08 71      add	#8,r1
08cd4678: 10 61      mov.b	@r1,r1
08cd467a: 1c 60      extu.b	r1,r0
08cd467c: 0e 88      cmp/eq	#14,r0
08cd467e: 29 8d      bt.s	0x8cd46d4
08cd4680: 53 68      mov	r5,r8
08cd4682: 0e e1      mov	#14,r1
08cd4684: 17 30      cmp/gt	r1,r0
08cd4686: 05 8d      bt.s	0x8cd4694
08cd4688: 0f 88      cmp/eq	#15,r0
08cd468a: 0c 88      cmp/eq	#12,r0
08cd468c: 06 89      bt	0x8cd469c
08cd468e: 93 64      mov	r9,r4
08cd4690: 2a a0      bra	0x8cd46e8
08cd4692: 0b e5      mov	#11,r5
08cd4694: 23 89      bt	0x8cd46de
08cd4696: 93 64      mov	r9,r4
08cd4698: 26 a0      bra	0x8cd46e8
08cd469a: 0b e5      mov	#11,r5
08cd469c: 18 d1      mov.l	0x8cd4700,r1	! 51fe2  ; =0x51fe2
08cd469e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd46a0: 00 e5      mov	#0,r5
08cd46a2: 83 64      mov	r8,r4
08cd46a4: 93 65      mov	r9,r5
08cd46a6: 7c 75      add	#124,r5
08cd46a8: 16 d1      mov.l	0x8cd4704,r1	! e4c6  ; =0xe4c6
08cd46aa: 03 01      bsrf	r1  => CALL 0x8ce2b74
08cd46ac: 03 e6      mov	#3,r6
08cd46ae: 08 20      tst	r0,r0
08cd46b0: 1d 8d      bt.s	0x8cd46ee
08cd46b2: 00 e0      mov	#0,r0
08cd46b4: 93 64      mov	r9,r4
08cd46b6: 14 d1      mov.l	0x8cd4708,r1	! 51fc8  ; =0x51fc8
08cd46b8: 03 01      bsrf	r1  => CALL 0x8d26684
08cd46ba: 01 e5      mov	#1,r5
08cd46bc: 93 64      mov	r9,r4
08cd46be: 50 74      add	#80,r4
08cd46c0: 12 d1      mov.l	0x8cd470c,r1	! ffe8a166  ; =0xffe8a166
08cd46c2: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd46c4: 93 65      mov	r9,r5
08cd46c6: 93 64      mov	r9,r4
08cd46c8: 70 74      add	#112,r4
08cd46ca: 11 d1      mov.l	0x8cd4710,r1	! ffe8a15c  ; =0xffe8a15c
08cd46cc: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd46ce: 93 65      mov	r9,r5
08cd46d0: 0d a0      bra	0x8cd46ee
08cd46d2: 01 e0      mov	#1,r0
08cd46d4: 0f d1      mov.l	0x8cd4714,r1	! 52802  ; =0x52802
08cd46d6: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd46d8: 09 00      nop
08cd46da: 08 a0      bra	0x8cd46ee
08cd46dc: 09 00      nop
08cd46de: 0e d1      mov.l	0x8cd4718,r1	! 527f8  ; =0x527f8
08cd46e0: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd46e2: 09 00      nop
08cd46e4: 03 a0      bra	0x8cd46ee
08cd46e6: 09 00      nop
08cd46e8: 0c d1      mov.l	0x8cd471c,r1	! 5157a  ; =0x5157a
08cd46ea: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd46ec: 00 e6      mov	#0,r6
08cd46ee: e3 6f      mov	r14,r15
08cd46f0: 26 4f      lds.l	@r15+,pr
08cd46f2: f6 6e      mov.l	@r15+,r14
08cd46f4: f6 6c      mov.l	@r15+,r12
08cd46f6: f6 69      mov.l	@r15+,r9
08cd46f8: 0b 00      rts
08cd46fa: f6 68      mov.l	@r15+,r8
08cd46fc: 68 ea      mov	#104,r10
08cd46fe: 59 00      .word 0x0059
08cd4700: e2 1f      mov.l	r14,@(8,r15)
08cd4702: 05 00      mov.w	r0,@(r0,r0)
08cd4704: c6 e4      mov	#-58,r4
08cd4706: 00 00      .word 0x0000
08cd4708: c8 1f      mov.l	r12,@(32,r15)
08cd470a: 05 00      mov.w	r0,@(r0,r0)
08cd470c: 66 a1      bra	0x8cd49dc
08cd470e: e8 ff      fmov	@r14,fr15
08cd4710: 5c a1      bra	0x8cd49cc
08cd4712: e8 ff      fmov	@r14,fr15
08cd4714: 02 28      mov.l	r0,@r8
08cd4716: 05 00      mov.w	r0,@(r0,r0)
08cd4718: f8 27      tst	r15,r7
08cd471a: 05 00      mov.w	r0,@(r0,r0)
08cd471c: 7a 15      mov.l	r7,@(40,r5)
08cd471e: 05 00      mov.w	r0,@(r0,r0)
08cd4720: 86 2f      mov.l	r8,@-r15
08cd4722: 96 2f      mov.l	r9,@-r15
08cd4724: c6 2f      mov.l	r12,@-r15
08cd4726: e6 2f      mov.l	r14,@-r15
08cd4728: 22 4f      sts.l	pr,@-r15
08cd472a: 0e c7      mova	0x8cd4764,r0
08cd472c: 0d dc      mov.l	0x8cd4764,r12	! 59ea00  ; =0x59ea00
08cd472e: 0c 3c      add	r0,r12
08cd4730: f3 6e      mov	r15,r14
08cd4732: 43 68      mov	r4,r8
08cd4734: 0c d1      mov.l	0x8cd4768,r1	! 52096  ; =0x52096
08cd4736: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd4738: 53 69      mov	r5,r9
08cd473a: 08 20      tst	r0,r0
08cd473c: 07 8f      bf.s	0x8cd474e
08cd473e: 83 61      mov	r8,r1
08cd4740: 83 64      mov	r8,r4
08cd4742: 02 e5      mov	#2,r5
08cd4744: 09 d1      mov.l	0x8cd476c,r1	! 5151e  ; =0x5151e
08cd4746: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4748: 00 e6      mov	#0,r6
08cd474a: 04 a0      bra	0x8cd4756
08cd474c: 09 00      nop
08cd474e: 7c 71      add	#124,r1
08cd4750: 11 51      mov.l	@(4,r1),r1
08cd4752: 12 29      mov.l	r1,@r9
08cd4754: 01 e0      mov	#1,r0
08cd4756: e3 6f      mov	r14,r15
08cd4758: 26 4f      lds.l	@r15+,pr
08cd475a: f6 6e      mov.l	@r15+,r14
08cd475c: f6 6c      mov.l	@r15+,r12
08cd475e: f6 69      mov.l	@r15+,r9
08cd4760: 0b 00      rts
08cd4762: f6 68      mov.l	@r15+,r8
08cd4764: 00 ea      mov	#0,r10
08cd4766: 59 00      .word 0x0059
08cd4768: 96 20      mov.l	r9,@-r0
08cd476a: 05 00      mov.w	r0,@(r0,r0)
08cd476c: 1e 15      mov.l	r1,@(56,r5)
08cd476e: 05 00      mov.w	r0,@(r0,r0)
08cd4770: 86 2f      mov.l	r8,@-r15
08cd4772: 96 2f      mov.l	r9,@-r15
08cd4774: c6 2f      mov.l	r12,@-r15
08cd4776: e6 2f      mov.l	r14,@-r15
08cd4778: 22 4f      sts.l	pr,@-r15
08cd477a: 0e c7      mova	0x8cd47b4,r0
08cd477c: 0d dc      mov.l	0x8cd47b4,r12  ; =0x59e9b0
08cd477e: 0c 3c      add	r0,r12
08cd4780: f3 6e      mov	r15,r14
08cd4782: 43 68      mov	r4,r8
08cd4784: 0c d1      mov.l	0x8cd47b8,r1  ; =0x52046
08cd4786: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd4788: 53 69      mov	r5,r9
08cd478a: 08 20      tst	r0,r0
08cd478c: 07 8f      bf.s	0x8cd479e
08cd478e: 83 61      mov	r8,r1
08cd4790: 83 64      mov	r8,r4
08cd4792: 02 e5      mov	#2,r5
08cd4794: 09 d1      mov.l	0x8cd47bc,r1  ; =0x514ce
08cd4796: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4798: 00 e6      mov	#0,r6
08cd479a: 04 a0      bra	0x8cd47a6
08cd479c: 09 00      nop
08cd479e: 7c 71      add	#124,r1

### FktID=0x22e  off=0x1194  COilDipstick  vt=0x9238e68 (_ZTVN11CPxyVehicle12COilDipstickE)
  vslots: [0]=0x8ce6754 [1]=0x8ce6708 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd4b7c [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd4b7c (160 insns) --
08cd4b7c: 86 2f      mov.l	r8,@-r15
08cd4b7e: 96 2f      mov.l	r9,@-r15
08cd4b80: c6 2f      mov.l	r12,@-r15
08cd4b82: e6 2f      mov.l	r14,@-r15
08cd4b84: 22 4f      sts.l	pr,@-r15
08cd4b86: 2f c7      mova	0x8cd4c44,r0
08cd4b88: 2e dc      mov.l	0x8cd4c44,r12	! 59e520  ; =0x59e520
08cd4b8a: 0c 3c      add	r0,r12
08cd4b8c: f3 6e      mov	r15,r14
08cd4b8e: 43 69      mov	r4,r9
08cd4b90: 53 61      mov	r5,r1
08cd4b92: 08 71      add	#8,r1
08cd4b94: 10 61      mov.b	@r1,r1
08cd4b96: 1c 60      extu.b	r1,r0
08cd4b98: 0e 88      cmp/eq	#14,r0
08cd4b9a: 3c 8d      bt.s	0x8cd4c16
08cd4b9c: 53 68      mov	r5,r8
08cd4b9e: 0e e1      mov	#14,r1
08cd4ba0: 17 30      cmp/gt	r1,r0
08cd4ba2: 05 8d      bt.s	0x8cd4bb0
08cd4ba4: 0f 88      cmp/eq	#15,r0
08cd4ba6: 0c 88      cmp/eq	#12,r0
08cd4ba8: 06 89      bt	0x8cd4bb8
08cd4baa: 93 64      mov	r9,r4
08cd4bac: 3d a0      bra	0x8cd4c2a
08cd4bae: 0b e5      mov	#11,r5
08cd4bb0: 36 89      bt	0x8cd4c20
08cd4bb2: 93 64      mov	r9,r4
08cd4bb4: 39 a0      bra	0x8cd4c2a
08cd4bb6: 0b e5      mov	#11,r5
08cd4bb8: 23 d1      mov.l	0x8cd4c48,r1	! 51ac6  ; =0x51ac6
08cd4bba: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4bbc: 00 e5      mov	#0,r5
08cd4bbe: 83 64      mov	r8,r4
08cd4bc0: 93 65      mov	r9,r5
08cd4bc2: 22 d1      mov.l	0x8cd4c4c,r1	! 56104  ; =0x56104
08cd4bc4: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd4bc6: 7c 75      add	#124,r5
08cd4bc8: 08 20      tst	r0,r0
08cd4bca: 31 8d      bt.s	0x8cd4c30
08cd4bcc: 00 e0      mov	#0,r0
08cd4bce: 36 91      mov.w	0x8cd4c3e,r1	! 80  ; =128 (0x80)
08cd4bd0: 93 65      mov	r9,r5
08cd4bd2: 1c 35      add	r1,r5
08cd4bd4: 34 96      mov.w	0x8cd4c40,r6	! ff  ; =255 (0xff)
08cd4bd6: 1e d1      mov.l	0x8cd4c50,r1	! e1fc  ; =0xe1fc
08cd4bd8: 03 01      bsrf	r1  => CALL 0x8ce2dd8
08cd4bda: 83 64      mov	r8,r4
08cd4bdc: 08 20      tst	r0,r0
08cd4bde: 27 8d      bt.s	0x8cd4c30
08cd4be0: 00 e0      mov	#0,r0
08cd4be2: 83 64      mov	r8,r4
08cd4be4: 2d 91      mov.w	0x8cd4c42,r1	! 84  ; =132 (0x84)
08cd4be6: 93 65      mov	r9,r5
08cd4be8: 1c 35      add	r1,r5
08cd4bea: 1a d1      mov.l	0x8cd4c54,r1	! e22c  ; =0xe22c
08cd4bec: 03 01      bsrf	r1  => CALL 0x8ce2e1c
08cd4bee: 0f e6      mov	#15,r6
08cd4bf0: 08 20      tst	r0,r0
08cd4bf2: 1d 8d      bt.s	0x8cd4c30
08cd4bf4: 00 e0      mov	#0,r0
08cd4bf6: 93 64      mov	r9,r4
08cd4bf8: 17 d1      mov.l	0x8cd4c58,r1	! 51a86  ; =0x51a86
08cd4bfa: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4bfc: 01 e5      mov	#1,r5
08cd4bfe: 93 64      mov	r9,r4
08cd4c00: 50 74      add	#80,r4
08cd4c02: 16 d1      mov.l	0x8cd4c5c,r1	! ffe89c24  ; =0xffe89c24
08cd4c04: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd4c06: 93 65      mov	r9,r5
08cd4c08: 93 64      mov	r9,r4
08cd4c0a: 70 74      add	#112,r4
08cd4c0c: 14 d1      mov.l	0x8cd4c60,r1	! ffe89c1a  ; =0xffe89c1a
08cd4c0e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd4c10: 93 65      mov	r9,r5
08cd4c12: 0d a0      bra	0x8cd4c30
08cd4c14: 01 e0      mov	#1,r0
08cd4c16: 13 d1      mov.l	0x8cd4c64,r1	! 522c0  ; =0x522c0
08cd4c18: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd4c1a: 09 00      nop
08cd4c1c: 08 a0      bra	0x8cd4c30
08cd4c1e: 09 00      nop
08cd4c20: 11 d1      mov.l	0x8cd4c68,r1	! 522b6  ; =0x522b6
08cd4c22: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd4c24: 09 00      nop
08cd4c26: 03 a0      bra	0x8cd4c30
08cd4c28: 09 00      nop
08cd4c2a: 10 d1      mov.l	0x8cd4c6c,r1	! 51038  ; =0x51038
08cd4c2c: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4c2e: 00 e6      mov	#0,r6
08cd4c30: e3 6f      mov	r14,r15
08cd4c32: 26 4f      lds.l	@r15+,pr
08cd4c34: f6 6e      mov.l	@r15+,r14
08cd4c36: f6 6c      mov.l	@r15+,r12
08cd4c38: f6 69      mov.l	@r15+,r9
08cd4c3a: 0b 00      rts
08cd4c3c: f6 68      mov.l	@r15+,r8
08cd4c3e: 80 00      .word 0x0080
08cd4c40: ff 00      mac.l	@r15+,@r0+
08cd4c42: 84 00      mov.b	r8,@(r0,r0)
08cd4c44: 20 e5      mov	#32,r5
08cd4c46: 59 00      .word 0x0059
08cd4c48: c6 1a      mov.l	r12,@(24,r10)
08cd4c4a: 05 00      mov.w	r0,@(r0,r0)
08cd4c4c: 04 61      mov.b	@r0+,r1
08cd4c4e: 05 00      mov.w	r0,@(r0,r0)
08cd4c50: fc e1      mov	#-4,r1
08cd4c52: 00 00      .word 0x0000
08cd4c54: 2c e2      mov	#44,r2
08cd4c56: 00 00      .word 0x0000
08cd4c58: 86 1a      mov.l	r8,@(24,r10)
08cd4c5a: 05 00      mov.w	r0,@(r0,r0)
08cd4c5c: 24 9c      mov.w	0x8cd4ca8,r12	! 4f26  ; =20262 (0x4f26)
08cd4c5e: e8 ff      fmov	@r14,fr15
08cd4c60: 1a 9c      mov.w	0x8cd4c98,r12	! e600  ; =-6656 (0xe600)
08cd4c62: e8 ff      fmov	@r14,fr15
08cd4c64: c0 22      mov.b	r12,@r2
08cd4c66: 05 00      mov.w	r0,@(r0,r0)
08cd4c68: b6 22      mov.l	r11,@-r2
08cd4c6a: 05 00      mov.w	r0,@(r0,r0)
08cd4c6c: 38 10      mov.l	r3,@(32,r0)
08cd4c6e: 05 00      mov.w	r0,@(r0,r0)
08cd4c70: 86 2f      mov.l	r8,@-r15
08cd4c72: 96 2f      mov.l	r9,@-r15
08cd4c74: c6 2f      mov.l	r12,@-r15
08cd4c76: e6 2f      mov.l	r14,@-r15
08cd4c78: 22 4f      sts.l	pr,@-r15
08cd4c7a: 0e c7      mova	0x8cd4cb4,r0
08cd4c7c: 0d dc      mov.l	0x8cd4cb4,r12	! 59e4b0  ; =0x59e4b0
08cd4c7e: 0c 3c      add	r0,r12
08cd4c80: f3 6e      mov	r15,r14
08cd4c82: 43 68      mov	r4,r8
08cd4c84: 0c d1      mov.l	0x8cd4cb8,r1	! 51b46  ; =0x51b46
08cd4c86: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd4c88: 53 69      mov	r5,r9
08cd4c8a: 08 20      tst	r0,r0
08cd4c8c: 07 8f      bf.s	0x8cd4c9e
08cd4c8e: 83 61      mov	r8,r1
08cd4c90: 83 64      mov	r8,r4
08cd4c92: 02 e5      mov	#2,r5
08cd4c94: 09 d1      mov.l	0x8cd4cbc,r1  ; =0x50fce
08cd4c96: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4c98: 00 e6      mov	#0,r6
08cd4c9a: 04 a0      bra	0x8cd4ca6
08cd4c9c: 09 00      nop
08cd4c9e: 40 71      add	#64,r1
08cd4ca0: 1f 51      mov.l	@(60,r1),r1
08cd4ca2: 12 29      mov.l	r1,@r9
08cd4ca4: 01 e0      mov	#1,r0
08cd4ca6: e3 6f      mov	r14,r15
08cd4ca8: 26 4f      lds.l	@r15+,pr
08cd4caa: f6 6e      mov.l	@r15+,r14
08cd4cac: f6 6c      mov.l	@r15+,r12
08cd4cae: f6 69      mov.l	@r15+,r9
08cd4cb0: 0b 00      rts
08cd4cb2: f6 68      mov.l	@r15+,r8
08cd4cb4: b0 e4      mov	#-80,r4
08cd4cb6: 59 00      .word 0x0059
08cd4cb8: 46 1b      mov.l	r4,@(24,r11)
08cd4cba: 05 00      mov.w	r0,@(r0,r0)

### FktID=0x22f  off=0x121c  COilDipstick2  vt=0x9238e24 (_ZTVN11CPxyVehicle13COilDipstick2E)
  vslots: [0]=0x8ce67e4 [1]=0x8ce6798 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd4db0 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd4db0 (160 insns) --
08cd4db0: 86 2f      mov.l	r8,@-r15
08cd4db2: 96 2f      mov.l	r9,@-r15
08cd4db4: a6 2f      mov.l	r10,@-r15
08cd4db6: c6 2f      mov.l	r12,@-r15
08cd4db8: e6 2f      mov.l	r14,@-r15
08cd4dba: 22 4f      sts.l	pr,@-r15
08cd4dbc: 2f c7      mova	0x8cd4e7c,r0
08cd4dbe: 2f dc      mov.l	0x8cd4e7c,r12	! 59e2e8  ; =0x59e2e8
08cd4dc0: 0c 3c      add	r0,r12
08cd4dc2: f3 6e      mov	r15,r14
08cd4dc4: 43 68      mov	r4,r8
08cd4dc6: 53 61      mov	r5,r1
08cd4dc8: 08 71      add	#8,r1
08cd4dca: 10 61      mov.b	@r1,r1
08cd4dcc: 1c 60      extu.b	r1,r0
08cd4dce: 0c 88      cmp/eq	#12,r0
08cd4dd0: 05 8d      bt.s	0x8cd4dde
08cd4dd2: 53 69      mov	r5,r9
08cd4dd4: 0f 88      cmp/eq	#15,r0
08cd4dd6: 3d 89      bt	0x8cd4e54
08cd4dd8: 0b e5      mov	#11,r5
08cd4dda: 40 a0      bra	0x8cd4e5e
08cd4ddc: 09 00      nop
08cd4dde: 28 d1      mov.l	0x8cd4e80,r1	! 518a0  ; =0x518a0
08cd4de0: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4de2: 00 e5      mov	#0,r5
08cd4de4: 93 64      mov	r9,r4
08cd4de6: 83 65      mov	r8,r5
08cd4de8: 7c 75      add	#124,r5
08cd4dea: 26 d1      mov.l	0x8cd4e84,r1	! e070  ; =0xe070
08cd4dec: 03 01      bsrf	r1  => CALL 0x8ce2e60
08cd4dee: 03 e6      mov	#3,r6
08cd4df0: 08 20      tst	r0,r0
08cd4df2: 1e 8d      bt.s	0x8cd4e32
08cd4df4: 93 64      mov	r9,r4
08cd4df6: 3d 9a      mov.w	0x8cd4e74,r10	! fff  ; =4095 (0xfff)
08cd4df8: 3d 91      mov.w	0x8cd4e76,r1	! 80  ; =128 (0x80)
08cd4dfa: 83 65      mov	r8,r5
08cd4dfc: 1c 35      add	r1,r5
08cd4dfe: 00 e6      mov	#0,r6
08cd4e00: 21 d1      mov.l	0x8cd4e88,r1	! 55ef2  ; =0x55ef2
08cd4e02: 03 01      bsrf	r1  => CALL 0x8d2acf8
08cd4e04: a3 67      mov	r10,r7
08cd4e06: 08 20      tst	r0,r0
08cd4e08: 13 8d      bt.s	0x8cd4e32
08cd4e0a: 93 64      mov	r9,r4
08cd4e0c: 34 91      mov.w	0x8cd4e78,r1	! 82  ; =130 (0x82)
08cd4e0e: 83 65      mov	r8,r5
08cd4e10: 1c 35      add	r1,r5
08cd4e12: 00 e6      mov	#0,r6
08cd4e14: 1d d1      mov.l	0x8cd4e8c,r1	! 55ede  ; =0x55ede
08cd4e16: 03 01      bsrf	r1  => CALL 0x8d2acf8
08cd4e18: a3 67      mov	r10,r7
08cd4e1a: 08 20      tst	r0,r0
08cd4e1c: 09 8d      bt.s	0x8cd4e32
08cd4e1e: 93 64      mov	r9,r4
08cd4e20: 2b 91      mov.w	0x8cd4e7a,r1	! 84  ; =132 (0x84)
08cd4e22: 83 65      mov	r8,r5
08cd4e24: 1c 35      add	r1,r5
08cd4e26: 1a d1      mov.l	0x8cd4e90,r1	! e078  ; =0xe078
08cd4e28: 03 01      bsrf	r1  => CALL 0x8ce2ea4
08cd4e2a: 0f e6      mov	#15,r6
08cd4e2c: 08 20      tst	r0,r0
08cd4e2e: 02 8f      bf.s	0x8cd4e36
08cd4e30: 83 64      mov	r8,r4
08cd4e32: 17 a0      bra	0x8cd4e64
08cd4e34: 00 e0      mov	#0,r0
08cd4e36: 17 d1      mov.l	0x8cd4e94,r1	! 51848  ; =0x51848
08cd4e38: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4e3a: 01 e5      mov	#1,r5
08cd4e3c: 83 64      mov	r8,r4
08cd4e3e: 50 74      add	#80,r4
08cd4e40: 15 d1      mov.l	0x8cd4e98,r1	! ffe899e6  ; =0xffe899e6
08cd4e42: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd4e44: 83 65      mov	r8,r5
08cd4e46: 83 64      mov	r8,r4
08cd4e48: 70 74      add	#112,r4
08cd4e4a: 14 d1      mov.l	0x8cd4e9c,r1	! ffe899dc  ; =0xffe899dc
08cd4e4c: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd4e4e: 83 65      mov	r8,r5
08cd4e50: 08 a0      bra	0x8cd4e64
08cd4e52: 01 e0      mov	#1,r0
08cd4e54: 12 d1      mov.l	0x8cd4ea0,r1	! 52082  ; =0x52082
08cd4e56: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd4e58: 09 00      nop
08cd4e5a: 03 a0      bra	0x8cd4e64
08cd4e5c: 09 00      nop
08cd4e5e: 11 d1      mov.l	0x8cd4ea4,r1	! 50e04  ; =0x50e04
08cd4e60: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4e62: 00 e6      mov	#0,r6
08cd4e64: e3 6f      mov	r14,r15
08cd4e66: 26 4f      lds.l	@r15+,pr
08cd4e68: f6 6e      mov.l	@r15+,r14
08cd4e6a: f6 6c      mov.l	@r15+,r12
08cd4e6c: f6 6a      mov.l	@r15+,r10
08cd4e6e: f6 69      mov.l	@r15+,r9
08cd4e70: 0b 00      rts
08cd4e72: f6 68      mov.l	@r15+,r8
08cd4e74: ff 0f      mac.l	@r15+,@r15+
08cd4e76: 80 00      .word 0x0080
08cd4e78: 82 00      stc	r0_bank,r0
08cd4e7a: 84 00      mov.b	r8,@(r0,r0)
08cd4e7c: e8 e2      mov	#-24,r2
08cd4e7e: 59 00      .word 0x0059
08cd4e80: a0 18      mov.l	r10,@(0,r8)
08cd4e82: 05 00      mov.w	r0,@(r0,r0)
08cd4e84: 70 e0      mov	#112,r0
08cd4e86: 00 00      .word 0x0000
08cd4e88: f2 5e      mov.l	@(8,r15),r14
08cd4e8a: 05 00      mov.w	r0,@(r0,r0)
08cd4e8c: de 5e      mov.l	@(56,r13),r14
08cd4e8e: 05 00      mov.w	r0,@(r0,r0)
08cd4e90: 78 e0      mov	#120,r0
08cd4e92: 00 00      .word 0x0000
08cd4e94: 48 18      mov.l	r4,@(32,r8)
08cd4e96: 05 00      mov.w	r0,@(r0,r0)
08cd4e98: e6 99      mov.w	0x8cd5068,r9  ; =27894 (0x6cf6)
08cd4e9a: e8 ff      fmov	@r14,fr15
08cd4e9c: dc 99      mov.w	0x8cd5058,r9  ; =9 (0x9)
08cd4e9e: e8 ff      fmov	@r14,fr15
08cd4ea0: 82 20      mov.l	r8,@r0
08cd4ea2: 05 00      mov.w	r0,@(r0,r0)
08cd4ea4: 04 0e      mov.b	r0,@(r0,r14)
08cd4ea6: 05 00      mov.w	r0,@(r0,r0)
08cd4ea8: 86 2f      mov.l	r8,@-r15
08cd4eaa: 96 2f      mov.l	r9,@-r15
08cd4eac: c6 2f      mov.l	r12,@-r15
08cd4eae: e6 2f      mov.l	r14,@-r15
08cd4eb0: 22 4f      sts.l	pr,@-r15
08cd4eb2: 0e c7      mova	0x8cd4eec,r0
08cd4eb4: 0d dc      mov.l	0x8cd4eec,r12	! 59e278  ; =0x59e278
08cd4eb6: 0c 3c      add	r0,r12
08cd4eb8: f3 6e      mov	r15,r14
08cd4eba: 43 68      mov	r4,r8
08cd4ebc: 0c d1      mov.l	0x8cd4ef0,r1  ; =0x5190e
08cd4ebe: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd4ec0: 53 69      mov	r5,r9
08cd4ec2: 08 20      tst	r0,r0
08cd4ec4: 07 8f      bf.s	0x8cd4ed6
08cd4ec6: 83 61      mov	r8,r1
08cd4ec8: 83 64      mov	r8,r4
08cd4eca: 02 e5      mov	#2,r5
08cd4ecc: 09 d1      mov.l	0x8cd4ef4,r1  ; =0x50d96
08cd4ece: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4ed0: 00 e6      mov	#0,r6
08cd4ed2: 04 a0      bra	0x8cd4ede
08cd4ed4: 09 00      nop
08cd4ed6: 40 71      add	#64,r1
08cd4ed8: 1f 51      mov.l	@(60,r1),r1
08cd4eda: 12 29      mov.l	r1,@r9
08cd4edc: 01 e0      mov	#1,r0
08cd4ede: e3 6f      mov	r14,r15
08cd4ee0: 26 4f      lds.l	@r15+,pr
08cd4ee2: f6 6e      mov.l	@r15+,r14
08cd4ee4: f6 6c      mov.l	@r15+,r12
08cd4ee6: f6 69      mov.l	@r15+,r9
08cd4ee8: 0b 00      rts
08cd4eea: f6 68      mov.l	@r15+,r8
08cd4eec: 78 e2      mov	#120,r2
08cd4eee: 59 00      .word 0x0059

### FktID=0x230  off=0x12a4  CPDCStatus  vt=0x9238de0 (_ZTVN11CPxyVehicle10CPDCStatusE)
  vslots: [0]=0x8ce6874 [1]=0x8ce6828 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd4f6c [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd4f6c (160 insns) --
08cd4f6c: 86 2f      mov.l	r8,@-r15
08cd4f6e: 96 2f      mov.l	r9,@-r15
08cd4f70: c6 2f      mov.l	r12,@-r15
08cd4f72: e6 2f      mov.l	r14,@-r15
08cd4f74: 22 4f      sts.l	pr,@-r15
08cd4f76: 24 c7      mova	0x8cd5008,r0
08cd4f78: 23 dc      mov.l	0x8cd5008,r12	! 59e15c  ; =0x59e15c
08cd4f7a: 0c 3c      add	r0,r12
08cd4f7c: f3 6e      mov	r15,r14
08cd4f7e: 43 69      mov	r4,r9
08cd4f80: 53 61      mov	r5,r1
08cd4f82: 08 71      add	#8,r1
08cd4f84: 10 61      mov.b	@r1,r1
08cd4f86: 1c 60      extu.b	r1,r0
08cd4f88: 0e 88      cmp/eq	#14,r0
08cd4f8a: 29 8d      bt.s	0x8cd4fe0
08cd4f8c: 53 68      mov	r5,r8
08cd4f8e: 0e e1      mov	#14,r1
08cd4f90: 17 30      cmp/gt	r1,r0
08cd4f92: 05 8d      bt.s	0x8cd4fa0
08cd4f94: 0f 88      cmp/eq	#15,r0
08cd4f96: 0c 88      cmp/eq	#12,r0
08cd4f98: 06 89      bt	0x8cd4fa8
08cd4f9a: 93 64      mov	r9,r4
08cd4f9c: 2a a0      bra	0x8cd4ff4
08cd4f9e: 0b e5      mov	#11,r5
08cd4fa0: 23 89      bt	0x8cd4fea
08cd4fa2: 93 64      mov	r9,r4
08cd4fa4: 26 a0      bra	0x8cd4ff4
08cd4fa6: 0b e5      mov	#11,r5
08cd4fa8: 18 d1      mov.l	0x8cd500c,r1	! 516d6  ; =0x516d6
08cd4faa: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4fac: 00 e5      mov	#0,r5
08cd4fae: 83 64      mov	r8,r4
08cd4fb0: 93 65      mov	r9,r5
08cd4fb2: 7c 75      add	#124,r5
08cd4fb4: 16 d1      mov.l	0x8cd5010,r1	! df2e  ; =0xdf2e
08cd4fb6: 03 01      bsrf	r1  => CALL 0x8ce2ee8
08cd4fb8: 03 e6      mov	#3,r6
08cd4fba: 08 20      tst	r0,r0
08cd4fbc: 1d 8d      bt.s	0x8cd4ffa
08cd4fbe: 00 e0      mov	#0,r0
08cd4fc0: 93 64      mov	r9,r4
08cd4fc2: 14 d1      mov.l	0x8cd5014,r1	! 516bc  ; =0x516bc
08cd4fc4: 03 01      bsrf	r1  => CALL 0x8d26684
08cd4fc6: 01 e5      mov	#1,r5
08cd4fc8: 93 64      mov	r9,r4
08cd4fca: 50 74      add	#80,r4
08cd4fcc: 12 d1      mov.l	0x8cd5018,r1	! ffe8985a  ; =0xffe8985a
08cd4fce: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd4fd0: 93 65      mov	r9,r5
08cd4fd2: 93 64      mov	r9,r4
08cd4fd4: 70 74      add	#112,r4
08cd4fd6: 11 d1      mov.l	0x8cd501c,r1	! ffe89850  ; =0xffe89850
08cd4fd8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd4fda: 93 65      mov	r9,r5
08cd4fdc: 0d a0      bra	0x8cd4ffa
08cd4fde: 01 e0      mov	#1,r0
08cd4fe0: 0f d1      mov.l	0x8cd5020,r1	! 51ef6  ; =0x51ef6
08cd4fe2: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd4fe4: 09 00      nop
08cd4fe6: 08 a0      bra	0x8cd4ffa
08cd4fe8: 09 00      nop
08cd4fea: 0e d1      mov.l	0x8cd5024,r1	! 51eec  ; =0x51eec
08cd4fec: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd4fee: 09 00      nop
08cd4ff0: 03 a0      bra	0x8cd4ffa
08cd4ff2: 09 00      nop
08cd4ff4: 0c d1      mov.l	0x8cd5028,r1	! 50c6e  ; =0x50c6e
08cd4ff6: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd4ff8: 00 e6      mov	#0,r6
08cd4ffa: e3 6f      mov	r14,r15
08cd4ffc: 26 4f      lds.l	@r15+,pr
08cd4ffe: f6 6e      mov.l	@r15+,r14
08cd5000: f6 6c      mov.l	@r15+,r12
08cd5002: f6 69      mov.l	@r15+,r9
08cd5004: 0b 00      rts
08cd5006: f6 68      mov.l	@r15+,r8
08cd5008: 5c e1      mov	#92,r1
08cd500a: 59 00      .word 0x0059
08cd500c: d6 16      mov.l	r13,@(24,r6)
08cd500e: 05 00      mov.w	r0,@(r0,r0)
08cd5010: 2e df      mov.l	0x8cd50cc,r15  ; =0x2f962f86
08cd5012: 00 00      .word 0x0000
08cd5014: bc 16      mov.l	r11,@(48,r6)
08cd5016: 05 00      mov.w	r0,@(r0,r0)
08cd5018: 5a 98      mov.w	0x8cd50d0,r8  ; =12230 (0x2fc6)
08cd501a: e8 ff      fmov	@r14,fr15
08cd501c: 50 98      mov.w	0x8cd50c0,r8  ; =-8028 (0xe0a4)
08cd501e: e8 ff      fmov	@r14,fr15
08cd5020: f6 1e      mov.l	r15,@(24,r14)
08cd5022: 05 00      mov.w	r0,@(r0,r0)
08cd5024: ec 1e      mov.l	r14,@(48,r14)
08cd5026: 05 00      mov.w	r0,@(r0,r0)
08cd5028: 6e 0c      mov.l	@(r0,r6),r12
08cd502a: 05 00      mov.w	r0,@(r0,r0)
08cd502c: 86 2f      mov.l	r8,@-r15
08cd502e: 96 2f      mov.l	r9,@-r15
08cd5030: c6 2f      mov.l	r12,@-r15
08cd5032: e6 2f      mov.l	r14,@-r15
08cd5034: 22 4f      sts.l	pr,@-r15
08cd5036: 0e c7      mova	0x8cd5070,r0
08cd5038: 0d dc      mov.l	0x8cd5070,r12	! 59e0f4  ; =0x59e0f4
08cd503a: 0c 3c      add	r0,r12
08cd503c: f3 6e      mov	r15,r14
08cd503e: 43 68      mov	r4,r8
08cd5040: 0c d1      mov.l	0x8cd5074,r1	! 5178a  ; =0x5178a
08cd5042: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd5044: 53 69      mov	r5,r9
08cd5046: 08 20      tst	r0,r0
08cd5048: 07 8f      bf.s	0x8cd505a
08cd504a: 83 61      mov	r8,r1
08cd504c: 83 64      mov	r8,r4
08cd504e: 02 e5      mov	#2,r5
08cd5050: 09 d1      mov.l	0x8cd5078,r1	! 50c12  ; =0x50c12
08cd5052: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd5054: 00 e6      mov	#0,r6
08cd5056: 04 a0      bra	0x8cd5062
08cd5058: 09 00      nop
08cd505a: 7e 71      add	#126,r1
08cd505c: 10 61      mov.b	@r1,r1
08cd505e: 10 29      mov.b	r1,@r9
08cd5060: 01 e0      mov	#1,r0
08cd5062: e3 6f      mov	r14,r15
08cd5064: 26 4f      lds.l	@r15+,pr
08cd5066: f6 6e      mov.l	@r15+,r14
08cd5068: f6 6c      mov.l	@r15+,r12
08cd506a: f6 69      mov.l	@r15+,r9
08cd506c: 0b 00      rts
08cd506e: f6 68      mov.l	@r15+,r8
08cd5070: f4 e0      mov	#-12,r0
08cd5072: 59 00      .word 0x0059
08cd5074: 8a 17      mov.l	r8,@(40,r7)
08cd5076: 05 00      mov.w	r0,@(r0,r0)
08cd5078: 12 0c      stc	gbr,r12
08cd507a: 05 00      mov.w	r0,@(r0,r0)
08cd507c: 86 2f      mov.l	r8,@-r15
08cd507e: 96 2f      mov.l	r9,@-r15
08cd5080: c6 2f      mov.l	r12,@-r15
08cd5082: e6 2f      mov.l	r14,@-r15
08cd5084: 22 4f      sts.l	pr,@-r15
08cd5086: 0e c7      mova	0x8cd50c0,r0
08cd5088: 0d dc      mov.l	0x8cd50c0,r12  ; =0x59e0a4
08cd508a: 0c 3c      add	r0,r12
08cd508c: f3 6e      mov	r15,r14
08cd508e: 43 68      mov	r4,r8
08cd5090: 0c d1      mov.l	0x8cd50c4,r1  ; =0x5173a
08cd5092: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd5094: 53 69      mov	r5,r9
08cd5096: 08 20      tst	r0,r0
08cd5098: 07 8f      bf.s	0x8cd50aa
08cd509a: 83 61      mov	r8,r1
08cd509c: 83 64      mov	r8,r4
08cd509e: 02 e5      mov	#2,r5
08cd50a0: 09 d1      mov.l	0x8cd50c8,r1  ; =0x50bc2
08cd50a2: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd50a4: 00 e6      mov	#0,r6
08cd50a6: 04 a0      bra	0x8cd50b2
08cd50a8: 09 00      nop
08cd50aa: 7f 71      add	#127,r1

### FktID=0x231  off=0x1324  CPDCDistance  vt=0x9238d9c (_ZTVN11CPxyVehicle12CPDCDistanceE)
  vslots: [0]=0x8ce6904 [1]=0x8ce68b8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd52ac [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd52ac (160 insns) --
08cd52ac: 86 2f      mov.l	r8,@-r15
08cd52ae: 96 2f      mov.l	r9,@-r15
08cd52b0: c6 2f      mov.l	r12,@-r15
08cd52b2: e6 2f      mov.l	r14,@-r15
08cd52b4: 22 4f      sts.l	pr,@-r15
08cd52b6: 4a c7      mova	0x8cd53e0,r0
08cd52b8: 49 dc      mov.l	0x8cd53e0,r12	! 59dd84  ; =0x59dd84
08cd52ba: 0c 3c      add	r0,r12
08cd52bc: f3 6e      mov	r15,r14
08cd52be: 43 68      mov	r4,r8
08cd52c0: 53 61      mov	r5,r1
08cd52c2: 08 71      add	#8,r1
08cd52c4: 10 61      mov.b	@r1,r1
08cd52c6: 1c 60      extu.b	r1,r0
08cd52c8: 0e 88      cmp/eq	#14,r0
08cd52ca: 6e 8d      bt.s	0x8cd53aa
08cd52cc: 53 69      mov	r5,r9
08cd52ce: 0e e1      mov	#14,r1
08cd52d0: 17 30      cmp/gt	r1,r0
08cd52d2: 05 8d      bt.s	0x8cd52e0
08cd52d4: 0f 88      cmp/eq	#15,r0
08cd52d6: 0c 88      cmp/eq	#12,r0
08cd52d8: 06 89      bt	0x8cd52e8
08cd52da: 83 64      mov	r8,r4
08cd52dc: 6f a0      bra	0x8cd53be
08cd52de: 0b e5      mov	#11,r5
08cd52e0: 68 89      bt	0x8cd53b4
08cd52e2: 83 64      mov	r8,r4
08cd52e4: 6b a0      bra	0x8cd53be
08cd52e6: 0b e5      mov	#11,r5
08cd52e8: 3e d1      mov.l	0x8cd53e4,r1	! 51396  ; =0x51396
08cd52ea: 03 01      bsrf	r1  => CALL 0x8d26684
08cd52ec: 00 e5      mov	#0,r5
08cd52ee: 93 64      mov	r9,r4
08cd52f0: 83 65      mov	r8,r5
08cd52f2: 3d d1      mov.l	0x8cd53e8,r1	! 559d4  ; =0x559d4
08cd52f4: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd52f6: 7c 75      add	#124,r5
08cd52f8: 08 20      tst	r0,r0
08cd52fa: 63 8d      bt.s	0x8cd53c4
08cd52fc: 00 e0      mov	#0,r0
08cd52fe: 93 64      mov	r9,r4
08cd5300: 83 65      mov	r8,r5
08cd5302: 3a d1      mov.l	0x8cd53ec,r1  ; =0x55808
08cd5304: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd5306: 7e 75      add	#126,r5
08cd5308: 08 20      tst	r0,r0
08cd530a: 5b 8d      bt.s	0x8cd53c4
08cd530c: 00 e0      mov	#0,r0
08cd530e: 93 64      mov	r9,r4
08cd5310: 83 65      mov	r8,r5
08cd5312: 37 d1      mov.l	0x8cd53f0,r1  ; =0x557f8
08cd5314: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd5316: 7f 75      add	#127,r5
08cd5318: 08 20      tst	r0,r0
08cd531a: 53 8d      bt.s	0x8cd53c4
08cd531c: 00 e0      mov	#0,r0
08cd531e: 58 91      mov.w	0x8cd53d2,r1	! 80  ; =128 (0x80)
08cd5320: 83 65      mov	r8,r5
08cd5322: 1c 35      add	r1,r5
08cd5324: 33 d1      mov.l	0x8cd53f4,r1  ; =0x557e6
08cd5326: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd5328: 93 64      mov	r9,r4
08cd532a: 08 20      tst	r0,r0
08cd532c: 4a 8d      bt.s	0x8cd53c4
08cd532e: 00 e0      mov	#0,r0
08cd5330: 50 91      mov.w	0x8cd53d4,r1	! 81  ; =129 (0x81)
08cd5332: 83 65      mov	r8,r5
08cd5334: 1c 35      add	r1,r5
08cd5336: 30 d1      mov.l	0x8cd53f8,r1  ; =0x557d4
08cd5338: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd533a: 93 64      mov	r9,r4
08cd533c: 08 20      tst	r0,r0
08cd533e: 41 8d      bt.s	0x8cd53c4
08cd5340: 00 e0      mov	#0,r0
08cd5342: 48 91      mov.w	0x8cd53d6,r1	! 82  ; =130 (0x82)
08cd5344: 83 65      mov	r8,r5
08cd5346: 1c 35      add	r1,r5
08cd5348: 2c d1      mov.l	0x8cd53fc,r1  ; =0x557c2
08cd534a: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd534c: 93 64      mov	r9,r4
08cd534e: 08 20      tst	r0,r0
08cd5350: 38 8d      bt.s	0x8cd53c4
08cd5352: 00 e0      mov	#0,r0
08cd5354: 40 91      mov.w	0x8cd53d8,r1	! 83  ; =131 (0x83)
08cd5356: 83 65      mov	r8,r5
08cd5358: 1c 35      add	r1,r5
08cd535a: 29 d1      mov.l	0x8cd5400,r1  ; =0x557b0
08cd535c: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd535e: 93 64      mov	r9,r4
08cd5360: 08 20      tst	r0,r0
08cd5362: 2f 8d      bt.s	0x8cd53c4
08cd5364: 00 e0      mov	#0,r0
08cd5366: 38 91      mov.w	0x8cd53da,r1	! 84  ; =132 (0x84)
08cd5368: 83 65      mov	r8,r5
08cd536a: 1c 35      add	r1,r5
08cd536c: 25 d1      mov.l	0x8cd5404,r1  ; =0x5579e
08cd536e: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd5370: 93 64      mov	r9,r4
08cd5372: 08 20      tst	r0,r0
08cd5374: 26 8d      bt.s	0x8cd53c4
08cd5376: 00 e0      mov	#0,r0
08cd5378: 30 91      mov.w	0x8cd53dc,r1	! 85  ; =133 (0x85)
08cd537a: 83 65      mov	r8,r5
08cd537c: 1c 35      add	r1,r5
08cd537e: 22 d1      mov.l	0x8cd5408,r1  ; =0x5578c
08cd5380: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd5382: 93 64      mov	r9,r4
08cd5384: 08 20      tst	r0,r0
08cd5386: 1d 8d      bt.s	0x8cd53c4
08cd5388: 00 e0      mov	#0,r0
08cd538a: 83 64      mov	r8,r4
08cd538c: 1f d1      mov.l	0x8cd540c,r1  ; =0x512f2
08cd538e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd5390: 01 e5      mov	#1,r5
08cd5392: 83 64      mov	r8,r4
08cd5394: 50 74      add	#80,r4
08cd5396: 1e d1      mov.l	0x8cd5410,r1  ; =0xffe89490
08cd5398: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd539a: 83 65      mov	r8,r5
08cd539c: 83 64      mov	r8,r4
08cd539e: 70 74      add	#112,r4
08cd53a0: 1c d1      mov.l	0x8cd5414,r1  ; =0xffe89486
08cd53a2: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd53a4: 83 65      mov	r8,r5
08cd53a6: 0d a0      bra	0x8cd53c4
08cd53a8: 01 e0      mov	#1,r0
08cd53aa: 1b d1      mov.l	0x8cd5418,r1  ; =0x51b2c
08cd53ac: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd53ae: 09 00      nop
08cd53b0: 08 a0      bra	0x8cd53c4
08cd53b2: 09 00      nop
08cd53b4: 19 d1      mov.l	0x8cd541c,r1  ; =0x51b22
08cd53b6: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd53b8: 09 00      nop
08cd53ba: 03 a0      bra	0x8cd53c4
08cd53bc: 09 00      nop
08cd53be: 18 d1      mov.l	0x8cd5420,r1  ; =0x508a4
08cd53c0: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd53c2: 00 e6      mov	#0,r6
08cd53c4: e3 6f      mov	r14,r15
08cd53c6: 26 4f      lds.l	@r15+,pr
08cd53c8: f6 6e      mov.l	@r15+,r14
08cd53ca: f6 6c      mov.l	@r15+,r12
08cd53cc: f6 69      mov.l	@r15+,r9
08cd53ce: 0b 00      rts
08cd53d0: f6 68      mov.l	@r15+,r8
08cd53d2: 80 00      .word 0x0080
08cd53d4: 81 00      .word 0x0081
08cd53d6: 82 00      stc	r0_bank,r0
08cd53d8: 83 00      pref	@r0
08cd53da: 84 00      mov.b	r8,@(r0,r0)
08cd53dc: 85 00      mov.w	r8,@(r0,r0)
08cd53de: 09 00      nop
08cd53e0: 84 dd      mov.l	0x8cd55f4,r13  ; =0x68f6000b
08cd53e2: 59 00      .word 0x0059
08cd53e4: 96 13      mov.l	r9,@(24,r3)
08cd53e6: 05 00      mov.w	r0,@(r0,r0)
08cd53e8: d4 59      mov.l	@(16,r13),r9
08cd53ea: 05 00      mov.w	r0,@(r0,r0)

### FktID=0x232  off=0x13ac  CPDCAcousticMessage  vt=0x9238d58 (_ZTVN11CPxyVehicle19CPDCAcousticMessageE)
  vslots: [0]=0x8ce6994 [1]=0x8ce6948 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd5424 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd5424 (160 insns) --
08cd5424: 86 2f      mov.l	r8,@-r15
08cd5426: 96 2f      mov.l	r9,@-r15
08cd5428: c6 2f      mov.l	r12,@-r15
08cd542a: e6 2f      mov.l	r14,@-r15
08cd542c: 22 4f      sts.l	pr,@-r15
08cd542e: 3a c7      mova	0x8cd5518,r0
08cd5430: 39 dc      mov.l	0x8cd5518,r12	! 59dc4c  ; =0x59dc4c
08cd5432: 0c 3c      add	r0,r12
08cd5434: f3 6e      mov	r15,r14
08cd5436: 43 69      mov	r4,r9
08cd5438: 53 61      mov	r5,r1
08cd543a: 08 71      add	#8,r1
08cd543c: 10 61      mov.b	@r1,r1
08cd543e: 1c 60      extu.b	r1,r0
08cd5440: 0e 88      cmp/eq	#14,r0
08cd5442: 50 8d      bt.s	0x8cd54e6
08cd5444: 53 68      mov	r5,r8
08cd5446: 0e e1      mov	#14,r1
08cd5448: 17 30      cmp/gt	r1,r0
08cd544a: 05 8d      bt.s	0x8cd5458
08cd544c: 0f 88      cmp/eq	#15,r0
08cd544e: 0c 88      cmp/eq	#12,r0
08cd5450: 06 89      bt	0x8cd5460
08cd5452: 93 64      mov	r9,r4
08cd5454: 51 a0      bra	0x8cd54fa
08cd5456: 0b e5      mov	#11,r5
08cd5458: 4a 89      bt	0x8cd54f0
08cd545a: 93 64      mov	r9,r4
08cd545c: 4d a0      bra	0x8cd54fa
08cd545e: 0b e5      mov	#11,r5
08cd5460: 2e d1      mov.l	0x8cd551c,r1	! 5121e  ; =0x5121e
08cd5462: 03 01      bsrf	r1  => CALL 0x8d26684
08cd5464: 00 e5      mov	#0,r5
08cd5466: 83 64      mov	r8,r4
08cd5468: 93 65      mov	r9,r5
08cd546a: 2d d1      mov.l	0x8cd5520,r1	! 5585c  ; =0x5585c
08cd546c: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd546e: 7c 75      add	#124,r5
08cd5470: 08 20      tst	r0,r0
08cd5472: 45 8d      bt.s	0x8cd5500
08cd5474: 00 e0      mov	#0,r0
08cd5476: 4a 91      mov.w	0x8cd550e,r1	! 80  ; =128 (0x80)
08cd5478: 93 65      mov	r9,r5
08cd547a: 1c 35      add	r1,r5
08cd547c: 48 96      mov.w	0x8cd5510,r6	! ff  ; =255 (0xff)
08cd547e: 29 d1      mov.l	0x8cd5524,r1	! daa8  ; =0xdaa8
08cd5480: 03 01      bsrf	r1  => CALL 0x8ce2f2c
08cd5482: 83 64      mov	r8,r4
08cd5484: 08 20      tst	r0,r0
08cd5486: 3b 8d      bt.s	0x8cd5500
08cd5488: 00 e0      mov	#0,r0
08cd548a: 42 91      mov.w	0x8cd5512,r1	! 84  ; =132 (0x84)
08cd548c: 93 65      mov	r9,r5
08cd548e: 1c 35      add	r1,r5
08cd5490: 3e 96      mov.w	0x8cd5510,r6	! ff  ; =255 (0xff)
08cd5492: 25 d1      mov.l	0x8cd5528,r1	! dad8  ; =0xdad8
08cd5494: 03 01      bsrf	r1  => CALL 0x8ce2f70
08cd5496: 83 64      mov	r8,r4
08cd5498: 08 20      tst	r0,r0
08cd549a: 31 8d      bt.s	0x8cd5500
08cd549c: 00 e0      mov	#0,r0
08cd549e: 39 91      mov.w	0x8cd5514,r1	! 88  ; =136 (0x88)
08cd54a0: 93 65      mov	r9,r5
08cd54a2: 1c 35      add	r1,r5
08cd54a4: 34 96      mov.w	0x8cd5510,r6	! ff  ; =255 (0xff)
08cd54a6: 21 d1      mov.l	0x8cd552c,r1	! dac4  ; =0xdac4
08cd54a8: 03 01      bsrf	r1  => CALL 0x8ce2f70
08cd54aa: 83 64      mov	r8,r4
08cd54ac: 08 20      tst	r0,r0
08cd54ae: 27 8d      bt.s	0x8cd5500
08cd54b0: 00 e0      mov	#0,r0
08cd54b2: 30 91      mov.w	0x8cd5516,r1	! 8c  ; =140 (0x8c)
08cd54b4: 93 65      mov	r9,r5
08cd54b6: 1c 35      add	r1,r5
08cd54b8: 2a 96      mov.w	0x8cd5510,r6	! ff  ; =255 (0xff)
08cd54ba: 1d d1      mov.l	0x8cd5530,r1	! dab0  ; =0xdab0
08cd54bc: 03 01      bsrf	r1  => CALL 0x8ce2f70
08cd54be: 83 64      mov	r8,r4
08cd54c0: 08 20      tst	r0,r0
08cd54c2: 1d 8d      bt.s	0x8cd5500
08cd54c4: 00 e0      mov	#0,r0
08cd54c6: 93 64      mov	r9,r4
08cd54c8: 1a d1      mov.l	0x8cd5534,r1	! 511b6  ; =0x511b6
08cd54ca: 03 01      bsrf	r1  => CALL 0x8d26684
08cd54cc: 01 e5      mov	#1,r5
08cd54ce: 93 64      mov	r9,r4
08cd54d0: 50 74      add	#80,r4
08cd54d2: 19 d1      mov.l	0x8cd5538,r1	! ffe89354  ; =0xffe89354
08cd54d4: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd54d6: 93 65      mov	r9,r5
08cd54d8: 93 64      mov	r9,r4
08cd54da: 70 74      add	#112,r4
08cd54dc: 17 d1      mov.l	0x8cd553c,r1	! ffe8934a  ; =0xffe8934a
08cd54de: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd54e0: 93 65      mov	r9,r5
08cd54e2: 0d a0      bra	0x8cd5500
08cd54e4: 01 e0      mov	#1,r0
08cd54e6: 16 d1      mov.l	0x8cd5540,r1	! 519f0  ; =0x519f0
08cd54e8: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd54ea: 09 00      nop
08cd54ec: 08 a0      bra	0x8cd5500
08cd54ee: 09 00      nop
08cd54f0: 14 d1      mov.l	0x8cd5544,r1	! 519e6  ; =0x519e6
08cd54f2: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd54f4: 09 00      nop
08cd54f6: 03 a0      bra	0x8cd5500
08cd54f8: 09 00      nop
08cd54fa: 13 d1      mov.l	0x8cd5548,r1	! 50768  ; =0x50768
08cd54fc: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd54fe: 00 e6      mov	#0,r6
08cd5500: e3 6f      mov	r14,r15
08cd5502: 26 4f      lds.l	@r15+,pr
08cd5504: f6 6e      mov.l	@r15+,r14
08cd5506: f6 6c      mov.l	@r15+,r12
08cd5508: f6 69      mov.l	@r15+,r9
08cd550a: 0b 00      rts
08cd550c: f6 68      mov.l	@r15+,r8
08cd550e: 80 00      .word 0x0080
08cd5510: ff 00      mac.l	@r15+,@r0+
08cd5512: 84 00      mov.b	r8,@(r0,r0)
08cd5514: 88 00      .word 0x0088
08cd5516: 8c 00      mov.b	@(r0,r8),r0
08cd5518: 4c dc      mov.l	0x8cd564c,r12  ; =0x103d119
08cd551a: 59 00      .word 0x0059
08cd551c: 1e 12      mov.l	r1,@(56,r2)
08cd551e: 05 00      mov.w	r0,@(r0,r0)
08cd5520: 5c 58      mov.l	@(48,r5),r8
08cd5522: 05 00      mov.w	r0,@(r0,r0)
08cd5524: a8 da      mov.l	0x8cd57c8,r10  ; =0xe50ba02a
08cd5526: 00 00      .word 0x0000
08cd5528: d8 da      mov.l	0x8cd588c,r10  ; =0x29125111
08cd552a: 00 00      .word 0x0000
08cd552c: c4 da      mov.l	0x8cd5840,r10  ; =0xd812
08cd552e: 00 00      .word 0x0000
08cd5530: b0 da      mov.l	0x8cd57f4,r10  ; =0x74506493
08cd5532: 00 00      .word 0x0000
08cd5534: b6 11      mov.l	r11,@(24,r1)
08cd5536: 05 00      mov.w	r0,@(r0,r0)
08cd5538: 54 93      mov.w	0x8cd55e4,r3  ; =-995 (0xfc1d)
08cd553a: e8 ff      fmov	@r14,fr15
08cd553c: 4a 93      mov.w	0x8cd55d4,r3  ; =-12020 (0xd10c)
08cd553e: e8 ff      fmov	@r14,fr15
08cd5540: f0 19      mov.l	r15,@(0,r9)
08cd5542: 05 00      mov.w	r0,@(r0,r0)
08cd5544: e6 19      mov.l	r14,@(24,r9)
08cd5546: 05 00      mov.w	r0,@(r0,r0)
08cd5548: 68 07      .word 0x0768
08cd554a: 05 00      mov.w	r0,@(r0,r0)
08cd554c: 86 2f      mov.l	r8,@-r15
08cd554e: 96 2f      mov.l	r9,@-r15
08cd5550: c6 2f      mov.l	r12,@-r15
08cd5552: e6 2f      mov.l	r14,@-r15
08cd5554: 22 4f      sts.l	pr,@-r15
08cd5556: 0e c7      mova	0x8cd5590,r0
08cd5558: 0d dc      mov.l	0x8cd5590,r12  ; =0x59dbd4
08cd555a: 0c 3c      add	r0,r12
08cd555c: f3 6e      mov	r15,r14
08cd555e: 43 68      mov	r4,r8
08cd5560: 0c d1      mov.l	0x8cd5594,r1  ; =0x5126a
08cd5562: 03 01      bsrf	r1  => CALL 0x8d267d0

### FktID=0x500  off=0x18c8  CAccelerationVehicle  vt=0x9238ab0 (_ZTVN11CPxyVehicle20CAccelerationVehicleE)
  vslots: [0]=0x8ce6f14 [1]=0x8ce6ec8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd60b8 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd60b8 (160 insns) --
08cd60b8: 86 2f      mov.l	r8,@-r15
08cd60ba: 96 2f      mov.l	r9,@-r15
08cd60bc: c6 2f      mov.l	r12,@-r15
08cd60be: e6 2f      mov.l	r14,@-r15
08cd60c0: 22 4f      sts.l	pr,@-r15
08cd60c2: 30 c7      mova	0x8cd6184,r0
08cd60c4: 2f dc      mov.l	0x8cd6184,r12	! 59cfe0  ; =0x59cfe0
08cd60c6: 0c 3c      add	r0,r12
08cd60c8: f3 6e      mov	r15,r14
08cd60ca: 43 69      mov	r4,r9
08cd60cc: 53 61      mov	r5,r1
08cd60ce: 08 71      add	#8,r1
08cd60d0: 10 61      mov.b	@r1,r1
08cd60d2: 1c 60      extu.b	r1,r0
08cd60d4: 0e 88      cmp/eq	#14,r0
08cd60d6: 3d 8d      bt.s	0x8cd6154
08cd60d8: 53 68      mov	r5,r8
08cd60da: 0e e1      mov	#14,r1
08cd60dc: 17 30      cmp/gt	r1,r0
08cd60de: 05 8d      bt.s	0x8cd60ec
08cd60e0: 0f 88      cmp/eq	#15,r0
08cd60e2: 0c 88      cmp/eq	#12,r0
08cd60e4: 06 89      bt	0x8cd60f4
08cd60e6: 93 64      mov	r9,r4
08cd60e8: 3e a0      bra	0x8cd6168
08cd60ea: 0b e5      mov	#11,r5
08cd60ec: 37 89      bt	0x8cd615e
08cd60ee: 93 64      mov	r9,r4
08cd60f0: 3a a0      bra	0x8cd6168
08cd60f2: 0b e5      mov	#11,r5
08cd60f4: 24 d1      mov.l	0x8cd6188,r1	! 5058a  ; =0x5058a
08cd60f6: 03 01      bsrf	r1  => CALL 0x8d26684
08cd60f8: 00 e5      mov	#0,r5
08cd60fa: 83 64      mov	r8,r4
08cd60fc: 93 65      mov	r9,r5
08cd60fe: 23 d1      mov.l	0x8cd618c,r1	! 54bc8  ; =0x54bc8
08cd6100: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6102: 7c 75      add	#124,r5
08cd6104: 08 20      tst	r0,r0
08cd6106: 32 8d      bt.s	0x8cd616e
08cd6108: 00 e0      mov	#0,r0
08cd610a: 83 64      mov	r8,r4
08cd610c: 93 65      mov	r9,r5
08cd610e: 35 96      mov.w	0x8cd617c,r6	! 8000  ; =-32768 (0x8000)
08cd6110: 35 97      mov.w	0x8cd617e,r7	! 7fff  ; =32767 (0x7fff)
08cd6112: 1f d1      mov.l	0x8cd6190,r1	! 54c7c  ; =0x54c7c
08cd6114: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd6116: 7e 75      add	#126,r5
08cd6118: 08 20      tst	r0,r0
08cd611a: 28 8d      bt.s	0x8cd616e
08cd611c: 00 e0      mov	#0,r0
08cd611e: 2f 91      mov.w	0x8cd6180,r1	! 80  ; =128 (0x80)
08cd6120: 93 65      mov	r9,r5
08cd6122: 1c 35      add	r1,r5
08cd6124: 2a 96      mov.w	0x8cd617c,r6	! 8000  ; =-32768 (0x8000)
08cd6126: 2a 97      mov.w	0x8cd617e,r7	! 7fff  ; =32767 (0x7fff)
08cd6128: 1a d1      mov.l	0x8cd6194,r1	! 54c66  ; =0x54c66
08cd612a: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd612c: 83 64      mov	r8,r4
08cd612e: 08 20      tst	r0,r0
08cd6130: 1d 8d      bt.s	0x8cd616e
08cd6132: 00 e0      mov	#0,r0
08cd6134: 93 64      mov	r9,r4
08cd6136: 18 d1      mov.l	0x8cd6198,r1	! 50548  ; =0x50548
08cd6138: 03 01      bsrf	r1  => CALL 0x8d26684
08cd613a: 01 e5      mov	#1,r5
08cd613c: 93 64      mov	r9,r4
08cd613e: 50 74      add	#80,r4
08cd6140: 16 d1      mov.l	0x8cd619c,r1	! ffe886e6  ; =0xffe886e6
08cd6142: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6144: 93 65      mov	r9,r5
08cd6146: 93 64      mov	r9,r4
08cd6148: 70 74      add	#112,r4
08cd614a: 15 d1      mov.l	0x8cd61a0,r1	! ffe886dc  ; =0xffe886dc
08cd614c: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd614e: 93 65      mov	r9,r5
08cd6150: 0d a0      bra	0x8cd616e
08cd6152: 01 e0      mov	#1,r0
08cd6154: 13 d1      mov.l	0x8cd61a4,r1	! 50d82  ; =0x50d82
08cd6156: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6158: 09 00      nop
08cd615a: 08 a0      bra	0x8cd616e
08cd615c: 09 00      nop
08cd615e: 12 d1      mov.l	0x8cd61a8,r1	! 50d78  ; =0x50d78
08cd6160: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6162: 09 00      nop
08cd6164: 03 a0      bra	0x8cd616e
08cd6166: 09 00      nop
08cd6168: 10 d1      mov.l	0x8cd61ac,r1	! 4fafa  ; =0x4fafa
08cd616a: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd616c: 00 e6      mov	#0,r6
08cd616e: e3 6f      mov	r14,r15
08cd6170: 26 4f      lds.l	@r15+,pr
08cd6172: f6 6e      mov.l	@r15+,r14
08cd6174: f6 6c      mov.l	@r15+,r12
08cd6176: f6 69      mov.l	@r15+,r9
08cd6178: 0b 00      rts
08cd617a: f6 68      mov.l	@r15+,r8
08cd617c: 00 80      mov.b	r0,@(0,r0)
08cd617e: ff 7f      add	#-1,r15
08cd6180: 80 00      .word 0x0080
08cd6182: 09 00      nop
08cd6184: e0 cf      or.b	#224,@(r0,gbr)
08cd6186: 59 00      .word 0x0059
08cd6188: 8a 05      .word 0x058a
08cd618a: 05 00      mov.w	r0,@(r0,r0)
08cd618c: c8 4b      .word 0x4bc8
08cd618e: 05 00      mov.w	r0,@(r0,r0)
08cd6190: 7c 4c      shad	r7,r12
08cd6192: 05 00      mov.w	r0,@(r0,r0)
08cd6194: 66 4c      lds.l	@r12+,fpscr
08cd6196: 05 00      mov.w	r0,@(r0,r0)
08cd6198: 48 05      .word 0x0548
08cd619a: 05 00      mov.w	r0,@(r0,r0)
08cd619c: e6 86      .word 0x86e6
08cd619e: e8 ff      fmov	@r14,fr15
08cd61a0: dc 86      .word 0x86dc
08cd61a2: e8 ff      fmov	@r14,fr15
08cd61a4: 82 0d      stc	r0_bank,r13
08cd61a6: 05 00      mov.w	r0,@(r0,r0)
08cd61a8: 78 0d      .word 0x0d78
08cd61aa: 05 00      mov.w	r0,@(r0,r0)
08cd61ac: fa fa      fmov	fr15,@r10
08cd61ae: 04 00      mov.b	r0,@(r0,r0)
08cd61b0: 86 2f      mov.l	r8,@-r15
08cd61b2: 96 2f      mov.l	r9,@-r15
08cd61b4: c6 2f      mov.l	r12,@-r15
08cd61b6: e6 2f      mov.l	r14,@-r15
08cd61b8: 22 4f      sts.l	pr,@-r15
08cd61ba: 26 c7      mova	0x8cd6254,r0
08cd61bc: 25 dc      mov.l	0x8cd6254,r12  ; =0x59cf10
08cd61be: 0c 3c      add	r0,r12
08cd61c0: f3 6e      mov	r15,r14
08cd61c2: 43 69      mov	r4,r9
08cd61c4: 53 61      mov	r5,r1
08cd61c6: 08 71      add	#8,r1
08cd61c8: 10 61      mov.b	@r1,r1
08cd61ca: 1c 60      extu.b	r1,r0
08cd61cc: 0e 88      cmp/eq	#14,r0
08cd61ce: 2a 8d      bt.s	0x8cd6226
08cd61d0: 53 68      mov	r5,r8
08cd61d2: 0e e1      mov	#14,r1
08cd61d4: 17 30      cmp/gt	r1,r0
08cd61d6: 05 8d      bt.s	0x8cd61e4
08cd61d8: 0f 88      cmp/eq	#15,r0
08cd61da: 0c 88      cmp/eq	#12,r0
08cd61dc: 06 89      bt	0x8cd61ec
08cd61de: 93 64      mov	r9,r4
08cd61e0: 2b a0      bra	0x8cd623a
08cd61e2: 0b e5      mov	#11,r5
08cd61e4: 24 89      bt	0x8cd6230
08cd61e6: 93 64      mov	r9,r4
08cd61e8: 27 a0      bra	0x8cd623a
08cd61ea: 0b e5      mov	#11,r5
08cd61ec: 1a d1      mov.l	0x8cd6258,r1  ; =0x50492
08cd61ee: 03 01      bsrf	r1  => CALL 0x8d26684
08cd61f0: 00 e5      mov	#0,r5
08cd61f2: 83 64      mov	r8,r4
08cd61f4: 93 65      mov	r9,r5
08cd61f6: 2a 96      mov.w	0x8cd624e,r6  ; =-2048 (0xf800)

### FktID=0x501  off=0x194c  CAngularVelocity  vt=0x9238a6c (_ZTVN11CPxyVehicle16CAngularVelocityE)
  vslots: [0]=0x8ce6fa4 [1]=0x8ce6f58 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd61b0 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd61b0 (160 insns) --
08cd61b0: 86 2f      mov.l	r8,@-r15
08cd61b2: 96 2f      mov.l	r9,@-r15
08cd61b4: c6 2f      mov.l	r12,@-r15
08cd61b6: e6 2f      mov.l	r14,@-r15
08cd61b8: 22 4f      sts.l	pr,@-r15
08cd61ba: 26 c7      mova	0x8cd6254,r0
08cd61bc: 25 dc      mov.l	0x8cd6254,r12	! 59cf10  ; =0x59cf10
08cd61be: 0c 3c      add	r0,r12
08cd61c0: f3 6e      mov	r15,r14
08cd61c2: 43 69      mov	r4,r9
08cd61c4: 53 61      mov	r5,r1
08cd61c6: 08 71      add	#8,r1
08cd61c8: 10 61      mov.b	@r1,r1
08cd61ca: 1c 60      extu.b	r1,r0
08cd61cc: 0e 88      cmp/eq	#14,r0
08cd61ce: 2a 8d      bt.s	0x8cd6226
08cd61d0: 53 68      mov	r5,r8
08cd61d2: 0e e1      mov	#14,r1
08cd61d4: 17 30      cmp/gt	r1,r0
08cd61d6: 05 8d      bt.s	0x8cd61e4
08cd61d8: 0f 88      cmp/eq	#15,r0
08cd61da: 0c 88      cmp/eq	#12,r0
08cd61dc: 06 89      bt	0x8cd61ec
08cd61de: 93 64      mov	r9,r4
08cd61e0: 2b a0      bra	0x8cd623a
08cd61e2: 0b e5      mov	#11,r5
08cd61e4: 24 89      bt	0x8cd6230
08cd61e6: 93 64      mov	r9,r4
08cd61e8: 27 a0      bra	0x8cd623a
08cd61ea: 0b e5      mov	#11,r5
08cd61ec: 1a d1      mov.l	0x8cd6258,r1	! 50492  ; =0x50492
08cd61ee: 03 01      bsrf	r1  => CALL 0x8d26684
08cd61f0: 00 e5      mov	#0,r5
08cd61f2: 83 64      mov	r8,r4
08cd61f4: 93 65      mov	r9,r5
08cd61f6: 2a 96      mov.w	0x8cd624e,r6	! f800  ; =-2048 (0xf800)
08cd61f8: 2a 97      mov.w	0x8cd6250,r7	! 7ff  ; =2047 (0x7ff)
08cd61fa: 18 d1      mov.l	0x8cd625c,r1	! 54b94  ; =0x54b94
08cd61fc: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd61fe: 7c 75      add	#124,r5
08cd6200: 08 20      tst	r0,r0
08cd6202: 1d 8d      bt.s	0x8cd6240
08cd6204: 00 e0      mov	#0,r0
08cd6206: 93 64      mov	r9,r4
08cd6208: 15 d1      mov.l	0x8cd6260,r1	! 50476  ; =0x50476
08cd620a: 03 01      bsrf	r1  => CALL 0x8d26684
08cd620c: 01 e5      mov	#1,r5
08cd620e: 93 64      mov	r9,r4
08cd6210: 50 74      add	#80,r4
08cd6212: 14 d1      mov.l	0x8cd6264,r1	! ffe88614  ; =0xffe88614
08cd6214: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6216: 93 65      mov	r9,r5
08cd6218: 93 64      mov	r9,r4
08cd621a: 70 74      add	#112,r4
08cd621c: 12 d1      mov.l	0x8cd6268,r1	! ffe8860a  ; =0xffe8860a
08cd621e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6220: 93 65      mov	r9,r5
08cd6222: 0d a0      bra	0x8cd6240
08cd6224: 01 e0      mov	#1,r0
08cd6226: 11 d1      mov.l	0x8cd626c,r1	! 50cb0  ; =0x50cb0
08cd6228: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd622a: 09 00      nop
08cd622c: 08 a0      bra	0x8cd6240
08cd622e: 09 00      nop
08cd6230: 0f d1      mov.l	0x8cd6270,r1	! 50ca6  ; =0x50ca6
08cd6232: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6234: 09 00      nop
08cd6236: 03 a0      bra	0x8cd6240
08cd6238: 09 00      nop
08cd623a: 0e d1      mov.l	0x8cd6274,r1	! 4fa28  ; =0x4fa28
08cd623c: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd623e: 00 e6      mov	#0,r6
08cd6240: e3 6f      mov	r14,r15
08cd6242: 26 4f      lds.l	@r15+,pr
08cd6244: f6 6e      mov.l	@r15+,r14
08cd6246: f6 6c      mov.l	@r15+,r12
08cd6248: f6 69      mov.l	@r15+,r9
08cd624a: 0b 00      rts
08cd624c: f6 68      mov.l	@r15+,r8
08cd624e: 00 f8      fadd	fr0,fr8
08cd6250: ff 07      mac.l	@r15+,@r7+
08cd6252: 09 00      nop
08cd6254: 10 cf      or.b	#16,@(r0,gbr)
08cd6256: 59 00      .word 0x0059
08cd6258: 92 04      stc	r1_bank,r4
08cd625a: 05 00      mov.w	r0,@(r0,r0)
08cd625c: 94 4b      .word 0x4b94
08cd625e: 05 00      mov.w	r0,@(r0,r0)
08cd6260: 76 04      mov.l	r7,@(r0,r4)
08cd6262: 05 00      mov.w	r0,@(r0,r0)
08cd6264: 14 86      .word 0x8614
08cd6266: e8 ff      fmov	@r14,fr15
08cd6268: 0a 86      .word 0x860a
08cd626a: e8 ff      fmov	@r14,fr15
08cd626c: b0 0c      .word 0x0cb0
08cd626e: 05 00      mov.w	r0,@(r0,r0)
08cd6270: a6 0c      mov.l	r10,@(r0,r12)
08cd6272: 05 00      mov.w	r0,@(r0,r0)
08cd6274: 28 fa      fmov	@r2,fr10
08cd6276: 04 00      mov.b	r0,@(r0,r0)
08cd6278: 86 2f      mov.l	r8,@-r15
08cd627a: 96 2f      mov.l	r9,@-r15
08cd627c: c6 2f      mov.l	r12,@-r15
08cd627e: e6 2f      mov.l	r14,@-r15
08cd6280: 22 4f      sts.l	pr,@-r15
08cd6282: 2f c7      mova	0x8cd6340,r0
08cd6284: 2e dc      mov.l	0x8cd6340,r12  ; =0x59ce24
08cd6286: 0c 3c      add	r0,r12
08cd6288: f3 6e      mov	r15,r14
08cd628a: 43 69      mov	r4,r9
08cd628c: 53 61      mov	r5,r1
08cd628e: 08 71      add	#8,r1
08cd6290: 10 61      mov.b	@r1,r1
08cd6292: 1c 60      extu.b	r1,r0
08cd6294: 0e 88      cmp/eq	#14,r0
08cd6296: 3c 8d      bt.s	0x8cd6312
08cd6298: 53 68      mov	r5,r8
08cd629a: 0e e1      mov	#14,r1
08cd629c: 17 30      cmp/gt	r1,r0
08cd629e: 05 8d      bt.s	0x8cd62ac
08cd62a0: 0f 88      cmp/eq	#15,r0
08cd62a2: 0c 88      cmp/eq	#12,r0
08cd62a4: 06 89      bt	0x8cd62b4
08cd62a6: 93 64      mov	r9,r4
08cd62a8: 3d a0      bra	0x8cd6326
08cd62aa: 0b e5      mov	#11,r5
08cd62ac: 36 89      bt	0x8cd631c
08cd62ae: 93 64      mov	r9,r4
08cd62b0: 39 a0      bra	0x8cd6326
08cd62b2: 0b e5      mov	#11,r5
08cd62b4: 23 d1      mov.l	0x8cd6344,r1  ; =0x503ca
08cd62b6: 03 01      bsrf	r1  => CALL 0x8d26684
08cd62b8: 00 e5      mov	#0,r5
08cd62ba: 83 64      mov	r8,r4
08cd62bc: 93 65      mov	r9,r5
08cd62be: 22 d1      mov.l	0x8cd6348,r1  ; =0x54a08
08cd62c0: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd62c2: 7c 75      add	#124,r5
08cd62c4: 08 20      tst	r0,r0
08cd62c6: 31 8d      bt.s	0x8cd632c
08cd62c8: 00 e0      mov	#0,r0
08cd62ca: 83 64      mov	r8,r4
08cd62cc: 35 91      mov.w	0x8cd633a,r1  ; =128 (0x80)
08cd62ce: 93 65      mov	r9,r5
08cd62d0: 1c 35      add	r1,r5
08cd62d2: 1e d1      mov.l	0x8cd634c,r1  ; =0xcfc8
08cd62d4: 03 01      bsrf	r1  => CALL 0x8ce32a0
08cd62d6: 0f e6      mov	#15,r6
08cd62d8: 08 20      tst	r0,r0
08cd62da: 27 8d      bt.s	0x8cd632c
08cd62dc: 00 e0      mov	#0,r0
08cd62de: 2d 91      mov.w	0x8cd633c,r1  ; =132 (0x84)
08cd62e0: 93 65      mov	r9,r5
08cd62e2: 1c 35      add	r1,r5
08cd62e4: 2b 96      mov.w	0x8cd633e,r6  ; =255 (0xff)
08cd62e6: 1a d1      mov.l	0x8cd6350,r1  ; =0xcff8
08cd62e8: 03 01      bsrf	r1  => CALL 0x8ce32e4
08cd62ea: 83 64      mov	r8,r4
08cd62ec: 08 20      tst	r0,r0
08cd62ee: 1d 8d      bt.s	0x8cd632c

### FktID=0x505  off=0x1a54  CSteeringWheelAngle  vt=0x92389e4 (_ZTVN11CPxyVehicle19CSteeringWheelAngleE)
  vslots: [0]=0x8ce70c4 [1]=0x8ce7078 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd64f4 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd64f4 (160 insns) --
08cd64f4: 86 2f      mov.l	r8,@-r15
08cd64f6: 96 2f      mov.l	r9,@-r15
08cd64f8: c6 2f      mov.l	r12,@-r15
08cd64fa: e6 2f      mov.l	r14,@-r15
08cd64fc: 22 4f      sts.l	pr,@-r15
08cd64fe: 35 c7      mova	0x8cd65d4,r0
08cd6500: 34 dc      mov.l	0x8cd65d4,r12	! 59cb90  ; =0x59cb90
08cd6502: 0c 3c      add	r0,r12
08cd6504: f3 6e      mov	r15,r14
08cd6506: 43 69      mov	r4,r9
08cd6508: 53 61      mov	r5,r1
08cd650a: 08 71      add	#8,r1
08cd650c: 10 61      mov.b	@r1,r1
08cd650e: 1c 60      extu.b	r1,r0
08cd6510: 0e 88      cmp/eq	#14,r0
08cd6512: 47 8d      bt.s	0x8cd65a4
08cd6514: 53 68      mov	r5,r8
08cd6516: 0e e1      mov	#14,r1
08cd6518: 17 30      cmp/gt	r1,r0
08cd651a: 05 8d      bt.s	0x8cd6528
08cd651c: 0f 88      cmp/eq	#15,r0
08cd651e: 0c 88      cmp/eq	#12,r0
08cd6520: 06 89      bt	0x8cd6530
08cd6522: 93 64      mov	r9,r4
08cd6524: 48 a0      bra	0x8cd65b8
08cd6526: 0b e5      mov	#11,r5
08cd6528: 41 89      bt	0x8cd65ae
08cd652a: 93 64      mov	r9,r4
08cd652c: 44 a0      bra	0x8cd65b8
08cd652e: 0b e5      mov	#11,r5
08cd6530: 29 d1      mov.l	0x8cd65d8,r1	! 5014e  ; =0x5014e
08cd6532: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6534: 00 e5      mov	#0,r5
08cd6536: 83 64      mov	r8,r4
08cd6538: 93 65      mov	r9,r5
08cd653a: 28 d1      mov.l	0x8cd65dc,r1	! 5478c  ; =0x5478c
08cd653c: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd653e: 7c 75      add	#124,r5
08cd6540: 08 20      tst	r0,r0
08cd6542: 3c 8d      bt.s	0x8cd65be
08cd6544: 00 e0      mov	#0,r0
08cd6546: 83 64      mov	r8,r4
08cd6548: 93 65      mov	r9,r5
08cd654a: 3f 96      mov.w	0x8cd65cc,r6	! 8000  ; =-32768 (0x8000)
08cd654c: 3f 97      mov.w	0x8cd65ce,r7	! 7fff  ; =32767 (0x7fff)
08cd654e: 24 d1      mov.l	0x8cd65e0,r1	! 54840  ; =0x54840
08cd6550: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd6552: 7e 75      add	#126,r5
08cd6554: 08 20      tst	r0,r0
08cd6556: 32 8d      bt.s	0x8cd65be
08cd6558: 00 e0      mov	#0,r0
08cd655a: 83 64      mov	r8,r4
08cd655c: 38 91      mov.w	0x8cd65d0,r1	! 80  ; =128 (0x80)
08cd655e: 93 65      mov	r9,r5
08cd6560: 1c 35      add	r1,r5
08cd6562: 20 d1      mov.l	0x8cd65e4,r1	! cdc0  ; =0xcdc0
08cd6564: 03 01      bsrf	r1  => CALL 0x8ce3328
08cd6566: 03 e6      mov	#3,r6
08cd6568: 08 20      tst	r0,r0
08cd656a: 28 8d      bt.s	0x8cd65be
08cd656c: 00 e0      mov	#0,r0
08cd656e: 30 91      mov.w	0x8cd65d2,r1	! 84  ; =132 (0x84)
08cd6570: 93 65      mov	r9,r5
08cd6572: 1c 35      add	r1,r5
08cd6574: 2a 96      mov.w	0x8cd65cc,r6	! 8000  ; =-32768 (0x8000)
08cd6576: 2a 97      mov.w	0x8cd65ce,r7	! 7fff  ; =32767 (0x7fff)
08cd6578: 1b d1      mov.l	0x8cd65e8,r1	! 54816  ; =0x54816
08cd657a: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd657c: 83 64      mov	r8,r4
08cd657e: 08 20      tst	r0,r0
08cd6580: 1d 8d      bt.s	0x8cd65be
08cd6582: 00 e0      mov	#0,r0
08cd6584: 93 64      mov	r9,r4
08cd6586: 19 d1      mov.l	0x8cd65ec,r1	! 500f8  ; =0x500f8
08cd6588: 03 01      bsrf	r1  => CALL 0x8d26684
08cd658a: 01 e5      mov	#1,r5
08cd658c: 93 64      mov	r9,r4
08cd658e: 50 74      add	#80,r4
08cd6590: 17 d1      mov.l	0x8cd65f0,r1	! ffe88296  ; =0xffe88296
08cd6592: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6594: 93 65      mov	r9,r5
08cd6596: 93 64      mov	r9,r4
08cd6598: 70 74      add	#112,r4
08cd659a: 16 d1      mov.l	0x8cd65f4,r1	! ffe8828c  ; =0xffe8828c
08cd659c: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd659e: 93 65      mov	r9,r5
08cd65a0: 0d a0      bra	0x8cd65be
08cd65a2: 01 e0      mov	#1,r0
08cd65a4: 14 d1      mov.l	0x8cd65f8,r1	! 50932  ; =0x50932
08cd65a6: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd65a8: 09 00      nop
08cd65aa: 08 a0      bra	0x8cd65be
08cd65ac: 09 00      nop
08cd65ae: 13 d1      mov.l	0x8cd65fc,r1	! 50928  ; =0x50928
08cd65b0: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd65b2: 09 00      nop
08cd65b4: 03 a0      bra	0x8cd65be
08cd65b6: 09 00      nop
08cd65b8: 11 d1      mov.l	0x8cd6600,r1	! 4f6aa  ; =0x4f6aa
08cd65ba: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd65bc: 00 e6      mov	#0,r6
08cd65be: e3 6f      mov	r14,r15
08cd65c0: 26 4f      lds.l	@r15+,pr
08cd65c2: f6 6e      mov.l	@r15+,r14
08cd65c4: f6 6c      mov.l	@r15+,r12
08cd65c6: f6 69      mov.l	@r15+,r9
08cd65c8: 0b 00      rts
08cd65ca: f6 68      mov.l	@r15+,r8
08cd65cc: 00 80      mov.b	r0,@(0,r0)
08cd65ce: ff 7f      add	#-1,r15
08cd65d0: 80 00      .word 0x0080
08cd65d2: 84 00      mov.b	r8,@(r0,r0)
08cd65d4: 90 cb      or	#144,r0
08cd65d6: 59 00      .word 0x0059
08cd65d8: 4e 01      mov.l	@(r0,r4),r1
08cd65da: 05 00      mov.w	r0,@(r0,r0)
08cd65dc: 8c 47      shad	r8,r7
08cd65de: 05 00      mov.w	r0,@(r0,r0)
08cd65e0: 40 48      .word 0x4840
08cd65e2: 05 00      mov.w	r0,@(r0,r0)
08cd65e4: c0 cd      and.b	#192,@(r0,gbr)
08cd65e6: 00 00      .word 0x0000
08cd65e8: 16 48      lds.l	@r8+,macl
08cd65ea: 05 00      mov.w	r0,@(r0,r0)
08cd65ec: f8 00      .word 0x00f8
08cd65ee: 05 00      mov.w	r0,@(r0,r0)
08cd65f0: 96 82      .word 0x8296
08cd65f2: e8 ff      fmov	@r14,fr15
08cd65f4: 8c 82      .word 0x828c
08cd65f6: e8 ff      fmov	@r14,fr15
08cd65f8: 32 09      stc	ssr,r9
08cd65fa: 05 00      mov.w	r0,@(r0,r0)
08cd65fc: 28 09      .word 0x0928
08cd65fe: 05 00      mov.w	r0,@(r0,r0)
08cd6600: aa f6      fmov	fr10,@r6
08cd6602: 04 00      mov.b	r0,@(r0,r0)
08cd6604: 86 2f      mov.l	r8,@-r15
08cd6606: 96 2f      mov.l	r9,@-r15
08cd6608: c6 2f      mov.l	r12,@-r15
08cd660a: e6 2f      mov.l	r14,@-r15
08cd660c: 22 4f      sts.l	pr,@-r15
08cd660e: 3e c7      mova	0x8cd6708,r0
08cd6610: 3d dc      mov.l	0x8cd6708,r12  ; =0x59ca5c
08cd6612: 0c 3c      add	r0,r12
08cd6614: f3 6e      mov	r15,r14
08cd6616: 43 69      mov	r4,r9
08cd6618: 53 61      mov	r5,r1
08cd661a: 08 71      add	#8,r1
08cd661c: 10 61      mov.b	@r1,r1
08cd661e: 1c 60      extu.b	r1,r0
08cd6620: 0e 88      cmp/eq	#14,r0
08cd6622: 58 8d      bt.s	0x8cd66d6
08cd6624: 53 68      mov	r5,r8
08cd6626: 0e e1      mov	#14,r1
08cd6628: 17 30      cmp/gt	r1,r0
08cd662a: 05 8d      bt.s	0x8cd6638
08cd662c: 0f 88      cmp/eq	#15,r0
08cd662e: 0c 88      cmp/eq	#12,r0
08cd6630: 06 89      bt	0x8cd6640
08cd6632: 93 64      mov	r9,r4

### FktID=0x620  off=0x1be8  CSteeringAngleDriver  vt=0x9238918 (_ZTVN11CPxyVehicle20CSteeringAngleDriverE)
  vslots: [0]=0x8ce7274 [1]=0x8ce7228 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd6a64 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd6a64 (160 insns) --
08cd6a64: 86 2f      mov.l	r8,@-r15
08cd6a66: 96 2f      mov.l	r9,@-r15
08cd6a68: c6 2f      mov.l	r12,@-r15
08cd6a6a: e6 2f      mov.l	r14,@-r15
08cd6a6c: 22 4f      sts.l	pr,@-r15
08cd6a6e: 2e c7      mova	0x8cd6b28,r0
08cd6a70: 2d dc      mov.l	0x8cd6b28,r12	! 59c63c  ; =0x59c63c
08cd6a72: 0c 3c      add	r0,r12
08cd6a74: f3 6e      mov	r15,r14
08cd6a76: 43 69      mov	r4,r9
08cd6a78: 53 61      mov	r5,r1
08cd6a7a: 08 71      add	#8,r1
08cd6a7c: 10 61      mov.b	@r1,r1
08cd6a7e: 1c 60      extu.b	r1,r0
08cd6a80: 0e 88      cmp/eq	#14,r0
08cd6a82: 3b 8d      bt.s	0x8cd6afc
08cd6a84: 53 68      mov	r5,r8
08cd6a86: 0e e1      mov	#14,r1
08cd6a88: 17 30      cmp/gt	r1,r0
08cd6a8a: 05 8d      bt.s	0x8cd6a98
08cd6a8c: 0f 88      cmp/eq	#15,r0
08cd6a8e: 0c 88      cmp/eq	#12,r0
08cd6a90: 06 89      bt	0x8cd6aa0
08cd6a92: 93 64      mov	r9,r4
08cd6a94: 3c a0      bra	0x8cd6b10
08cd6a96: 0b e5      mov	#11,r5
08cd6a98: 35 89      bt	0x8cd6b06
08cd6a9a: 93 64      mov	r9,r4
08cd6a9c: 38 a0      bra	0x8cd6b10
08cd6a9e: 0b e5      mov	#11,r5
08cd6aa0: 22 d1      mov.l	0x8cd6b2c,r1	! 4fbde  ; =0x4fbde
08cd6aa2: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6aa4: 00 e5      mov	#0,r5
08cd6aa6: 83 64      mov	r8,r4
08cd6aa8: 93 65      mov	r9,r5
08cd6aaa: 21 d1      mov.l	0x8cd6b30,r1	! 5421c  ; =0x5421c
08cd6aac: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6aae: 7c 75      add	#124,r5
08cd6ab0: 08 20      tst	r0,r0
08cd6ab2: 30 8d      bt.s	0x8cd6b16
08cd6ab4: 00 e0      mov	#0,r0
08cd6ab6: 83 64      mov	r8,r4
08cd6ab8: 34 91      mov.w	0x8cd6b24,r1	! 80  ; =128 (0x80)
08cd6aba: 93 65      mov	r9,r5
08cd6abc: 1c 35      add	r1,r5
08cd6abe: 1d d1      mov.l	0x8cd6b34,r1	! c918  ; =0xc918
08cd6ac0: 03 01      bsrf	r1  => CALL 0x8ce33dc
08cd6ac2: 0f e6      mov	#15,r6
08cd6ac4: 08 20      tst	r0,r0
08cd6ac6: 26 8d      bt.s	0x8cd6b16
08cd6ac8: 00 e0      mov	#0,r0
08cd6aca: 2c 91      mov.w	0x8cd6b26,r1	! 84  ; =132 (0x84)
08cd6acc: 93 65      mov	r9,r5
08cd6ace: 1c 35      add	r1,r5
08cd6ad0: 19 d1      mov.l	0x8cd6b38,r1	! 541f6  ; =0x541f6
08cd6ad2: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6ad4: 83 64      mov	r8,r4
08cd6ad6: 08 20      tst	r0,r0
08cd6ad8: 1d 8d      bt.s	0x8cd6b16
08cd6ada: 00 e0      mov	#0,r0
08cd6adc: 93 64      mov	r9,r4
08cd6ade: 17 d1      mov.l	0x8cd6b3c,r1	! 4fba0  ; =0x4fba0
08cd6ae0: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6ae2: 01 e5      mov	#1,r5
08cd6ae4: 93 64      mov	r9,r4
08cd6ae6: 50 74      add	#80,r4
08cd6ae8: 15 d1      mov.l	0x8cd6b40,r1	! ffe87d3e  ; =0xffe87d3e
08cd6aea: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6aec: 93 65      mov	r9,r5
08cd6aee: 93 64      mov	r9,r4
08cd6af0: 70 74      add	#112,r4
08cd6af2: 14 d1      mov.l	0x8cd6b44,r1	! ffe87d34  ; =0xffe87d34
08cd6af4: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6af6: 93 65      mov	r9,r5
08cd6af8: 0d a0      bra	0x8cd6b16
08cd6afa: 01 e0      mov	#1,r0
08cd6afc: 12 d1      mov.l	0x8cd6b48,r1	! 503da  ; =0x503da
08cd6afe: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6b00: 09 00      nop
08cd6b02: 08 a0      bra	0x8cd6b16
08cd6b04: 09 00      nop
08cd6b06: 11 d1      mov.l	0x8cd6b4c,r1	! 503d0  ; =0x503d0
08cd6b08: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6b0a: 09 00      nop
08cd6b0c: 03 a0      bra	0x8cd6b16
08cd6b0e: 09 00      nop
08cd6b10: 0f d1      mov.l	0x8cd6b50,r1	! 4f152  ; =0x4f152
08cd6b12: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd6b14: 00 e6      mov	#0,r6
08cd6b16: e3 6f      mov	r14,r15
08cd6b18: 26 4f      lds.l	@r15+,pr
08cd6b1a: f6 6e      mov.l	@r15+,r14
08cd6b1c: f6 6c      mov.l	@r15+,r12
08cd6b1e: f6 69      mov.l	@r15+,r9
08cd6b20: 0b 00      rts
08cd6b22: f6 68      mov.l	@r15+,r8
08cd6b24: 80 00      .word 0x0080
08cd6b26: 84 00      mov.b	r8,@(r0,r0)
08cd6b28: 3c c6      mov.l	@(240,gbr),r0
08cd6b2a: 59 00      .word 0x0059
08cd6b2c: de fb      fmac	fr0,fr13,fr11
08cd6b2e: 04 00      mov.b	r0,@(r0,r0)
08cd6b30: 1c 42      shad	r1,r2
08cd6b32: 05 00      mov.w	r0,@(r0,r0)
08cd6b34: 18 c9      and	#24,r0
08cd6b36: 00 00      .word 0x0000
08cd6b38: f6 41      ldc.l	@r1+,dbr
08cd6b3a: 05 00      mov.w	r0,@(r0,r0)
08cd6b3c: a0 fb      fadd	fr10,fr11
08cd6b3e: 04 00      mov.b	r0,@(r0,r0)
08cd6b40: 3e 7d      add	#62,r13
08cd6b42: e8 ff      fmov	@r14,fr15
08cd6b44: 34 7d      add	#52,r13
08cd6b46: e8 ff      fmov	@r14,fr15
08cd6b48: da 03      .word 0x03da
08cd6b4a: 05 00      mov.w	r0,@(r0,r0)
08cd6b4c: d0 03      .word 0x03d0
08cd6b4e: 05 00      mov.w	r0,@(r0,r0)
08cd6b50: 52 f1      fmul	fr5,fr1
08cd6b52: 04 00      mov.b	r0,@(r0,r0)
08cd6b54: 86 2f      mov.l	r8,@-r15
08cd6b56: 96 2f      mov.l	r9,@-r15
08cd6b58: c6 2f      mov.l	r12,@-r15
08cd6b5a: e6 2f      mov.l	r14,@-r15
08cd6b5c: 22 4f      sts.l	pr,@-r15
08cd6b5e: 0e c7      mova	0x8cd6b98,r0
08cd6b60: 0d dc      mov.l	0x8cd6b98,r12	! 59c5cc  ; =0x59c5cc
08cd6b62: 0c 3c      add	r0,r12
08cd6b64: f3 6e      mov	r15,r14
08cd6b66: 43 68      mov	r4,r8
08cd6b68: 0c d1      mov.l	0x8cd6b9c,r1	! 4fc62  ; =0x4fc62
08cd6b6a: 03 01      bsrf	r1  => CALL 0x8d267d0
08cd6b6c: 53 69      mov	r5,r9
08cd6b6e: 08 20      tst	r0,r0
08cd6b70: 07 8f      bf.s	0x8cd6b82
08cd6b72: 83 61      mov	r8,r1
08cd6b74: 83 64      mov	r8,r4
08cd6b76: 02 e5      mov	#2,r5
08cd6b78: 09 d1      mov.l	0x8cd6ba0,r1	! 4f0ea  ; =0x4f0ea
08cd6b7a: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd6b7c: 00 e6      mov	#0,r6
08cd6b7e: 04 a0      bra	0x8cd6b8a
08cd6b80: 09 00      nop
08cd6b82: 7c 71      add	#124,r1
08cd6b84: 11 61      mov.w	@r1,r1
08cd6b86: 11 29      mov.w	r1,@r9
08cd6b88: 01 e0      mov	#1,r0
08cd6b8a: e3 6f      mov	r14,r15
08cd6b8c: 26 4f      lds.l	@r15+,pr
08cd6b8e: f6 6e      mov.l	@r15+,r14
08cd6b90: f6 6c      mov.l	@r15+,r12
08cd6b92: f6 69      mov.l	@r15+,r9
08cd6b94: 0b 00      rts
08cd6b96: f6 68      mov.l	@r15+,r8
08cd6b98: cc c5      mov.w	@(408,gbr),r0
08cd6b9a: 59 00      .word 0x0059
08cd6b9c: 62 fc      fmul	fr6,fr12
08cd6b9e: 04 00      mov.b	r0,@(r0,r0)
08cd6ba0: ea f0      fmov	fr14,@r0
08cd6ba2: 04 00      mov.b	r0,@(r0,r0)

### FktID=0x621  off=0x1c70  CCarSpeed2  vt=0x92388d4 (_ZTVN11CPxyVehicle10CCarSpeed2E)
  vslots: [0]=0x8ce7304 [1]=0x8ce72b8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd6c18 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd6c18 (160 insns) --
08cd6c18: 86 2f      mov.l	r8,@-r15
08cd6c1a: 96 2f      mov.l	r9,@-r15
08cd6c1c: c6 2f      mov.l	r12,@-r15
08cd6c1e: e6 2f      mov.l	r14,@-r15
08cd6c20: 22 4f      sts.l	pr,@-r15
08cd6c22: 24 c7      mova	0x8cd6cb4,r0
08cd6c24: 23 dc      mov.l	0x8cd6cb4,r12	! 59c4b0  ; =0x59c4b0
08cd6c26: 0c 3c      add	r0,r12
08cd6c28: f3 6e      mov	r15,r14
08cd6c2a: 43 69      mov	r4,r9
08cd6c2c: 53 61      mov	r5,r1
08cd6c2e: 08 71      add	#8,r1
08cd6c30: 10 61      mov.b	@r1,r1
08cd6c32: 1c 60      extu.b	r1,r0
08cd6c34: 0e 88      cmp/eq	#14,r0
08cd6c36: 28 8d      bt.s	0x8cd6c8a
08cd6c38: 53 68      mov	r5,r8
08cd6c3a: 0e e1      mov	#14,r1
08cd6c3c: 17 30      cmp/gt	r1,r0
08cd6c3e: 05 8d      bt.s	0x8cd6c4c
08cd6c40: 0f 88      cmp/eq	#15,r0
08cd6c42: 0c 88      cmp/eq	#12,r0
08cd6c44: 06 89      bt	0x8cd6c54
08cd6c46: 93 64      mov	r9,r4
08cd6c48: 29 a0      bra	0x8cd6c9e
08cd6c4a: 0b e5      mov	#11,r5
08cd6c4c: 22 89      bt	0x8cd6c94
08cd6c4e: 93 64      mov	r9,r4
08cd6c50: 25 a0      bra	0x8cd6c9e
08cd6c52: 0b e5      mov	#11,r5
08cd6c54: 18 d1      mov.l	0x8cd6cb8,r1	! 4fa2a  ; =0x4fa2a
08cd6c56: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6c58: 00 e5      mov	#0,r5
08cd6c5a: 83 64      mov	r8,r4
08cd6c5c: 93 65      mov	r9,r5
08cd6c5e: 17 d1      mov.l	0x8cd6cbc,r1	! 54068  ; =0x54068
08cd6c60: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6c62: 7c 75      add	#124,r5
08cd6c64: 08 20      tst	r0,r0
08cd6c66: 1d 8d      bt.s	0x8cd6ca4
08cd6c68: 00 e0      mov	#0,r0
08cd6c6a: 93 64      mov	r9,r4
08cd6c6c: 14 d1      mov.l	0x8cd6cc0,r1	! 4fa12  ; =0x4fa12
08cd6c6e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6c70: 01 e5      mov	#1,r5
08cd6c72: 93 64      mov	r9,r4
08cd6c74: 50 74      add	#80,r4
08cd6c76: 13 d1      mov.l	0x8cd6cc4,r1	! ffe87bb0  ; =0xffe87bb0
08cd6c78: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6c7a: 93 65      mov	r9,r5
08cd6c7c: 93 64      mov	r9,r4
08cd6c7e: 70 74      add	#112,r4
08cd6c80: 11 d1      mov.l	0x8cd6cc8,r1	! ffe87ba6  ; =0xffe87ba6
08cd6c82: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6c84: 93 65      mov	r9,r5
08cd6c86: 0d a0      bra	0x8cd6ca4
08cd6c88: 01 e0      mov	#1,r0
08cd6c8a: 10 d1      mov.l	0x8cd6ccc,r1	! 5024c  ; =0x5024c
08cd6c8c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6c8e: 09 00      nop
08cd6c90: 08 a0      bra	0x8cd6ca4
08cd6c92: 09 00      nop
08cd6c94: 0e d1      mov.l	0x8cd6cd0,r1	! 50242  ; =0x50242
08cd6c96: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6c98: 09 00      nop
08cd6c9a: 03 a0      bra	0x8cd6ca4
08cd6c9c: 09 00      nop
08cd6c9e: 0d d1      mov.l	0x8cd6cd4,r1	! 4efc4  ; =0x4efc4
08cd6ca0: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd6ca2: 00 e6      mov	#0,r6
08cd6ca4: e3 6f      mov	r14,r15
08cd6ca6: 26 4f      lds.l	@r15+,pr
08cd6ca8: f6 6e      mov.l	@r15+,r14
08cd6caa: f6 6c      mov.l	@r15+,r12
08cd6cac: f6 69      mov.l	@r15+,r9
08cd6cae: 0b 00      rts
08cd6cb0: f6 68      mov.l	@r15+,r8
08cd6cb2: 09 00      nop
08cd6cb4: b0 c4      mov.b	@(176,gbr),r0
08cd6cb6: 59 00      .word 0x0059
08cd6cb8: 2a fa      fmov	fr2,@r10
08cd6cba: 04 00      mov.b	r0,@(r0,r0)
08cd6cbc: 68 40      .word 0x4068
08cd6cbe: 05 00      mov.w	r0,@(r0,r0)
08cd6cc0: 12 fa      fmul	fr1,fr10
08cd6cc2: 04 00      mov.b	r0,@(r0,r0)
08cd6cc4: b0 7b      add	#-80,r11
08cd6cc6: e8 ff      fmov	@r14,fr15
08cd6cc8: a6 7b      add	#-90,r11
08cd6cca: e8 ff      fmov	@r14,fr15
08cd6ccc: 4c 02      mov.b	@(r0,r4),r2
08cd6cce: 05 00      mov.w	r0,@(r0,r0)
08cd6cd0: 42 02      stc	spc,r2
08cd6cd2: 05 00      mov.w	r0,@(r0,r0)
08cd6cd4: c4 ef      mov	#-60,r15
08cd6cd6: 04 00      mov.b	r0,@(r0,r0)
08cd6cd8: 86 2f      mov.l	r8,@-r15
08cd6cda: 96 2f      mov.l	r9,@-r15
08cd6cdc: c6 2f      mov.l	r12,@-r15
08cd6cde: e6 2f      mov.l	r14,@-r15
08cd6ce0: 22 4f      sts.l	pr,@-r15
08cd6ce2: 24 c7      mova	0x8cd6d74,r0
08cd6ce4: 23 dc      mov.l	0x8cd6d74,r12  ; =0x59c3f0
08cd6ce6: 0c 3c      add	r0,r12
08cd6ce8: f3 6e      mov	r15,r14
08cd6cea: 43 69      mov	r4,r9
08cd6cec: 53 61      mov	r5,r1
08cd6cee: 08 71      add	#8,r1
08cd6cf0: 10 61      mov.b	@r1,r1
08cd6cf2: 1c 60      extu.b	r1,r0
08cd6cf4: 0e 88      cmp/eq	#14,r0
08cd6cf6: 28 8d      bt.s	0x8cd6d4a
08cd6cf8: 53 68      mov	r5,r8
08cd6cfa: 0e e1      mov	#14,r1
08cd6cfc: 17 30      cmp/gt	r1,r0
08cd6cfe: 05 8d      bt.s	0x8cd6d0c
08cd6d00: 0f 88      cmp/eq	#15,r0
08cd6d02: 0c 88      cmp/eq	#12,r0
08cd6d04: 06 89      bt	0x8cd6d14
08cd6d06: 93 64      mov	r9,r4
08cd6d08: 29 a0      bra	0x8cd6d5e
08cd6d0a: 0b e5      mov	#11,r5
08cd6d0c: 22 89      bt	0x8cd6d54
08cd6d0e: 93 64      mov	r9,r4
08cd6d10: 25 a0      bra	0x8cd6d5e
08cd6d12: 0b e5      mov	#11,r5
08cd6d14: 18 d1      mov.l	0x8cd6d78,r1  ; =0x4f96a
08cd6d16: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6d18: 00 e5      mov	#0,r5
08cd6d1a: 83 64      mov	r8,r4
08cd6d1c: 93 65      mov	r9,r5
08cd6d1e: 17 d1      mov.l	0x8cd6d7c,r1  ; =0x53fa8
08cd6d20: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6d22: 7c 75      add	#124,r5
08cd6d24: 08 20      tst	r0,r0
08cd6d26: 1d 8d      bt.s	0x8cd6d64
08cd6d28: 00 e0      mov	#0,r0
08cd6d2a: 93 64      mov	r9,r4
08cd6d2c: 14 d1      mov.l	0x8cd6d80,r1  ; =0x4f952
08cd6d2e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6d30: 01 e5      mov	#1,r5
08cd6d32: 93 64      mov	r9,r4
08cd6d34: 50 74      add	#80,r4
08cd6d36: 13 d1      mov.l	0x8cd6d84,r1  ; =0xffe87af0
08cd6d38: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6d3a: 93 65      mov	r9,r5
08cd6d3c: 93 64      mov	r9,r4
08cd6d3e: 70 74      add	#112,r4
08cd6d40: 11 d1      mov.l	0x8cd6d88,r1  ; =0xffe87ae6
08cd6d42: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6d44: 93 65      mov	r9,r5
08cd6d46: 0d a0      bra	0x8cd6d64
08cd6d48: 01 e0      mov	#1,r0
08cd6d4a: 10 d1      mov.l	0x8cd6d8c,r1  ; =0x5018c
08cd6d4c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6d4e: 09 00      nop
08cd6d50: 08 a0      bra	0x8cd6d64
08cd6d52: 09 00      nop
08cd6d54: 0e d1      mov.l	0x8cd6d90,r1  ; =0x50182
08cd6d56: 03 01      bsrf	r1  => CALL 0x8d26edc

### FktID=0x622  off=0x1cf0  CLongitudinalAccelerationMassCenter  vt=0x9238890 (_ZTVN11CPxyVehicle35CLongitudinalAccelerationMassCenterE)
  vslots: [0]=0x8ce7394 [1]=0x8ce7348 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd6cd8 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd6cd8 (160 insns) --
08cd6cd8: 86 2f      mov.l	r8,@-r15
08cd6cda: 96 2f      mov.l	r9,@-r15
08cd6cdc: c6 2f      mov.l	r12,@-r15
08cd6cde: e6 2f      mov.l	r14,@-r15
08cd6ce0: 22 4f      sts.l	pr,@-r15
08cd6ce2: 24 c7      mova	0x8cd6d74,r0
08cd6ce4: 23 dc      mov.l	0x8cd6d74,r12	! 59c3f0  ; =0x59c3f0
08cd6ce6: 0c 3c      add	r0,r12
08cd6ce8: f3 6e      mov	r15,r14
08cd6cea: 43 69      mov	r4,r9
08cd6cec: 53 61      mov	r5,r1
08cd6cee: 08 71      add	#8,r1
08cd6cf0: 10 61      mov.b	@r1,r1
08cd6cf2: 1c 60      extu.b	r1,r0
08cd6cf4: 0e 88      cmp/eq	#14,r0
08cd6cf6: 28 8d      bt.s	0x8cd6d4a
08cd6cf8: 53 68      mov	r5,r8
08cd6cfa: 0e e1      mov	#14,r1
08cd6cfc: 17 30      cmp/gt	r1,r0
08cd6cfe: 05 8d      bt.s	0x8cd6d0c
08cd6d00: 0f 88      cmp/eq	#15,r0
08cd6d02: 0c 88      cmp/eq	#12,r0
08cd6d04: 06 89      bt	0x8cd6d14
08cd6d06: 93 64      mov	r9,r4
08cd6d08: 29 a0      bra	0x8cd6d5e
08cd6d0a: 0b e5      mov	#11,r5
08cd6d0c: 22 89      bt	0x8cd6d54
08cd6d0e: 93 64      mov	r9,r4
08cd6d10: 25 a0      bra	0x8cd6d5e
08cd6d12: 0b e5      mov	#11,r5
08cd6d14: 18 d1      mov.l	0x8cd6d78,r1	! 4f96a  ; =0x4f96a
08cd6d16: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6d18: 00 e5      mov	#0,r5
08cd6d1a: 83 64      mov	r8,r4
08cd6d1c: 93 65      mov	r9,r5
08cd6d1e: 17 d1      mov.l	0x8cd6d7c,r1	! 53fa8  ; =0x53fa8
08cd6d20: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6d22: 7c 75      add	#124,r5
08cd6d24: 08 20      tst	r0,r0
08cd6d26: 1d 8d      bt.s	0x8cd6d64
08cd6d28: 00 e0      mov	#0,r0
08cd6d2a: 93 64      mov	r9,r4
08cd6d2c: 14 d1      mov.l	0x8cd6d80,r1	! 4f952  ; =0x4f952
08cd6d2e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6d30: 01 e5      mov	#1,r5
08cd6d32: 93 64      mov	r9,r4
08cd6d34: 50 74      add	#80,r4
08cd6d36: 13 d1      mov.l	0x8cd6d84,r1	! ffe87af0  ; =0xffe87af0
08cd6d38: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6d3a: 93 65      mov	r9,r5
08cd6d3c: 93 64      mov	r9,r4
08cd6d3e: 70 74      add	#112,r4
08cd6d40: 11 d1      mov.l	0x8cd6d88,r1	! ffe87ae6  ; =0xffe87ae6
08cd6d42: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6d44: 93 65      mov	r9,r5
08cd6d46: 0d a0      bra	0x8cd6d64
08cd6d48: 01 e0      mov	#1,r0
08cd6d4a: 10 d1      mov.l	0x8cd6d8c,r1	! 5018c  ; =0x5018c
08cd6d4c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6d4e: 09 00      nop
08cd6d50: 08 a0      bra	0x8cd6d64
08cd6d52: 09 00      nop
08cd6d54: 0e d1      mov.l	0x8cd6d90,r1	! 50182  ; =0x50182
08cd6d56: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6d58: 09 00      nop
08cd6d5a: 03 a0      bra	0x8cd6d64
08cd6d5c: 09 00      nop
08cd6d5e: 0d d1      mov.l	0x8cd6d94,r1	! 4ef04  ; =0x4ef04
08cd6d60: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd6d62: 00 e6      mov	#0,r6
08cd6d64: e3 6f      mov	r14,r15
08cd6d66: 26 4f      lds.l	@r15+,pr
08cd6d68: f6 6e      mov.l	@r15+,r14
08cd6d6a: f6 6c      mov.l	@r15+,r12
08cd6d6c: f6 69      mov.l	@r15+,r9
08cd6d6e: 0b 00      rts
08cd6d70: f6 68      mov.l	@r15+,r8
08cd6d72: 09 00      nop
08cd6d74: f0 c3      trapa	#240
08cd6d76: 59 00      .word 0x0059
08cd6d78: 6a f9      fmov	fr6,@r9
08cd6d7a: 04 00      mov.b	r0,@(r0,r0)
08cd6d7c: a8 3f      sub	r10,r15
08cd6d7e: 05 00      mov.w	r0,@(r0,r0)
08cd6d80: 52 f9      fmul	fr5,fr9
08cd6d82: 04 00      mov.b	r0,@(r0,r0)
08cd6d84: f0 7a      add	#-16,r10
08cd6d86: e8 ff      fmov	@r14,fr15
08cd6d88: e6 7a      add	#-26,r10
08cd6d8a: e8 ff      fmov	@r14,fr15
08cd6d8c: 8c 01      mov.b	@(r0,r8),r1
08cd6d8e: 05 00      mov.w	r0,@(r0,r0)
08cd6d90: 82 01      stc	r0_bank,r1
08cd6d92: 05 00      mov.w	r0,@(r0,r0)
08cd6d94: 04 ef      mov	#4,r15
08cd6d96: 04 00      mov.b	r0,@(r0,r0)
08cd6d98: 86 2f      mov.l	r8,@-r15
08cd6d9a: 96 2f      mov.l	r9,@-r15
08cd6d9c: c6 2f      mov.l	r12,@-r15
08cd6d9e: e6 2f      mov.l	r14,@-r15
08cd6da0: 22 4f      sts.l	pr,@-r15
08cd6da2: 24 c7      mova	0x8cd6e34,r0
08cd6da4: 23 dc      mov.l	0x8cd6e34,r12  ; =0x59c330
08cd6da6: 0c 3c      add	r0,r12
08cd6da8: f3 6e      mov	r15,r14
08cd6daa: 43 69      mov	r4,r9
08cd6dac: 53 61      mov	r5,r1
08cd6dae: 08 71      add	#8,r1
08cd6db0: 10 61      mov.b	@r1,r1
08cd6db2: 1c 60      extu.b	r1,r0
08cd6db4: 0e 88      cmp/eq	#14,r0
08cd6db6: 28 8d      bt.s	0x8cd6e0a
08cd6db8: 53 68      mov	r5,r8
08cd6dba: 0e e1      mov	#14,r1
08cd6dbc: 17 30      cmp/gt	r1,r0
08cd6dbe: 05 8d      bt.s	0x8cd6dcc
08cd6dc0: 0f 88      cmp/eq	#15,r0
08cd6dc2: 0c 88      cmp/eq	#12,r0
08cd6dc4: 06 89      bt	0x8cd6dd4
08cd6dc6: 93 64      mov	r9,r4
08cd6dc8: 29 a0      bra	0x8cd6e1e
08cd6dca: 0b e5      mov	#11,r5
08cd6dcc: 22 89      bt	0x8cd6e14
08cd6dce: 93 64      mov	r9,r4
08cd6dd0: 25 a0      bra	0x8cd6e1e
08cd6dd2: 0b e5      mov	#11,r5
08cd6dd4: 18 d1      mov.l	0x8cd6e38,r1  ; =0x4f8aa
08cd6dd6: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6dd8: 00 e5      mov	#0,r5
08cd6dda: 83 64      mov	r8,r4
08cd6ddc: 93 65      mov	r9,r5
08cd6dde: 17 d1      mov.l	0x8cd6e3c,r1  ; =0x53ee8
08cd6de0: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6de2: 7c 75      add	#124,r5
08cd6de4: 08 20      tst	r0,r0
08cd6de6: 1d 8d      bt.s	0x8cd6e24
08cd6de8: 00 e0      mov	#0,r0
08cd6dea: 93 64      mov	r9,r4
08cd6dec: 14 d1      mov.l	0x8cd6e40,r1  ; =0x4f892
08cd6dee: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6df0: 01 e5      mov	#1,r5
08cd6df2: 93 64      mov	r9,r4
08cd6df4: 50 74      add	#80,r4
08cd6df6: 13 d1      mov.l	0x8cd6e44,r1  ; =0xffe87a30
08cd6df8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6dfa: 93 65      mov	r9,r5
08cd6dfc: 93 64      mov	r9,r4
08cd6dfe: 70 74      add	#112,r4
08cd6e00: 11 d1      mov.l	0x8cd6e48,r1  ; =0xffe87a26
08cd6e02: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6e04: 93 65      mov	r9,r5
08cd6e06: 0d a0      bra	0x8cd6e24
08cd6e08: 01 e0      mov	#1,r0
08cd6e0a: 10 d1      mov.l	0x8cd6e4c,r1  ; =0x500cc
08cd6e0c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6e0e: 09 00      nop
08cd6e10: 08 a0      bra	0x8cd6e24
08cd6e12: 09 00      nop
08cd6e14: 0e d1      mov.l	0x8cd6e50,r1  ; =0x500c2
08cd6e16: 03 01      bsrf	r1  => CALL 0x8d26edc

### FktID=0x623  off=0x1d70  CLateralAccelerationMassCenter  vt=0x923884c (_ZTVN11CPxyVehicle30CLateralAccelerationMassCenterE)
  vslots: [0]=0x8ce7424 [1]=0x8ce73d8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd6d98 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd6d98 (160 insns) --
08cd6d98: 86 2f      mov.l	r8,@-r15
08cd6d9a: 96 2f      mov.l	r9,@-r15
08cd6d9c: c6 2f      mov.l	r12,@-r15
08cd6d9e: e6 2f      mov.l	r14,@-r15
08cd6da0: 22 4f      sts.l	pr,@-r15
08cd6da2: 24 c7      mova	0x8cd6e34,r0
08cd6da4: 23 dc      mov.l	0x8cd6e34,r12	! 59c330  ; =0x59c330
08cd6da6: 0c 3c      add	r0,r12
08cd6da8: f3 6e      mov	r15,r14
08cd6daa: 43 69      mov	r4,r9
08cd6dac: 53 61      mov	r5,r1
08cd6dae: 08 71      add	#8,r1
08cd6db0: 10 61      mov.b	@r1,r1
08cd6db2: 1c 60      extu.b	r1,r0
08cd6db4: 0e 88      cmp/eq	#14,r0
08cd6db6: 28 8d      bt.s	0x8cd6e0a
08cd6db8: 53 68      mov	r5,r8
08cd6dba: 0e e1      mov	#14,r1
08cd6dbc: 17 30      cmp/gt	r1,r0
08cd6dbe: 05 8d      bt.s	0x8cd6dcc
08cd6dc0: 0f 88      cmp/eq	#15,r0
08cd6dc2: 0c 88      cmp/eq	#12,r0
08cd6dc4: 06 89      bt	0x8cd6dd4
08cd6dc6: 93 64      mov	r9,r4
08cd6dc8: 29 a0      bra	0x8cd6e1e
08cd6dca: 0b e5      mov	#11,r5
08cd6dcc: 22 89      bt	0x8cd6e14
08cd6dce: 93 64      mov	r9,r4
08cd6dd0: 25 a0      bra	0x8cd6e1e
08cd6dd2: 0b e5      mov	#11,r5
08cd6dd4: 18 d1      mov.l	0x8cd6e38,r1	! 4f8aa  ; =0x4f8aa
08cd6dd6: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6dd8: 00 e5      mov	#0,r5
08cd6dda: 83 64      mov	r8,r4
08cd6ddc: 93 65      mov	r9,r5
08cd6dde: 17 d1      mov.l	0x8cd6e3c,r1	! 53ee8  ; =0x53ee8
08cd6de0: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6de2: 7c 75      add	#124,r5
08cd6de4: 08 20      tst	r0,r0
08cd6de6: 1d 8d      bt.s	0x8cd6e24
08cd6de8: 00 e0      mov	#0,r0
08cd6dea: 93 64      mov	r9,r4
08cd6dec: 14 d1      mov.l	0x8cd6e40,r1	! 4f892  ; =0x4f892
08cd6dee: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6df0: 01 e5      mov	#1,r5
08cd6df2: 93 64      mov	r9,r4
08cd6df4: 50 74      add	#80,r4
08cd6df6: 13 d1      mov.l	0x8cd6e44,r1	! ffe87a30  ; =0xffe87a30
08cd6df8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6dfa: 93 65      mov	r9,r5
08cd6dfc: 93 64      mov	r9,r4
08cd6dfe: 70 74      add	#112,r4
08cd6e00: 11 d1      mov.l	0x8cd6e48,r1	! ffe87a26  ; =0xffe87a26
08cd6e02: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6e04: 93 65      mov	r9,r5
08cd6e06: 0d a0      bra	0x8cd6e24
08cd6e08: 01 e0      mov	#1,r0
08cd6e0a: 10 d1      mov.l	0x8cd6e4c,r1	! 500cc  ; =0x500cc
08cd6e0c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6e0e: 09 00      nop
08cd6e10: 08 a0      bra	0x8cd6e24
08cd6e12: 09 00      nop
08cd6e14: 0e d1      mov.l	0x8cd6e50,r1	! 500c2  ; =0x500c2
08cd6e16: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6e18: 09 00      nop
08cd6e1a: 03 a0      bra	0x8cd6e24
08cd6e1c: 09 00      nop
08cd6e1e: 0d d1      mov.l	0x8cd6e54,r1	! 4ee44  ; =0x4ee44
08cd6e20: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd6e22: 00 e6      mov	#0,r6
08cd6e24: e3 6f      mov	r14,r15
08cd6e26: 26 4f      lds.l	@r15+,pr
08cd6e28: f6 6e      mov.l	@r15+,r14
08cd6e2a: f6 6c      mov.l	@r15+,r12
08cd6e2c: f6 69      mov.l	@r15+,r9
08cd6e2e: 0b 00      rts
08cd6e30: f6 68      mov.l	@r15+,r8
08cd6e32: 09 00      nop
08cd6e34: 30 c3      trapa	#48
08cd6e36: 59 00      .word 0x0059
08cd6e38: aa f8      fmov	fr10,@r8
08cd6e3a: 04 00      mov.b	r0,@(r0,r0)
08cd6e3c: e8 3e      sub	r14,r14
08cd6e3e: 05 00      mov.w	r0,@(r0,r0)
08cd6e40: 92 f8      fmul	fr9,fr8
08cd6e42: 04 00      mov.b	r0,@(r0,r0)
08cd6e44: 30 7a      add	#48,r10
08cd6e46: e8 ff      fmov	@r14,fr15
08cd6e48: 26 7a      add	#38,r10
08cd6e4a: e8 ff      fmov	@r14,fr15
08cd6e4c: cc 00      mov.b	@(r0,r12),r0
08cd6e4e: 05 00      mov.w	r0,@(r0,r0)
08cd6e50: c2 00      stc	r4_bank,r0
08cd6e52: 05 00      mov.w	r0,@(r0,r0)
08cd6e54: 44 ee      mov	#68,r14
08cd6e56: 04 00      mov.b	r0,@(r0,r0)
08cd6e58: 86 2f      mov.l	r8,@-r15
08cd6e5a: 96 2f      mov.l	r9,@-r15
08cd6e5c: c6 2f      mov.l	r12,@-r15
08cd6e5e: e6 2f      mov.l	r14,@-r15
08cd6e60: 22 4f      sts.l	pr,@-r15
08cd6e62: 24 c7      mova	0x8cd6ef4,r0
08cd6e64: 23 dc      mov.l	0x8cd6ef4,r12  ; =0x59c270
08cd6e66: 0c 3c      add	r0,r12
08cd6e68: f3 6e      mov	r15,r14
08cd6e6a: 43 69      mov	r4,r9
08cd6e6c: 53 61      mov	r5,r1
08cd6e6e: 08 71      add	#8,r1
08cd6e70: 10 61      mov.b	@r1,r1
08cd6e72: 1c 60      extu.b	r1,r0
08cd6e74: 0e 88      cmp/eq	#14,r0
08cd6e76: 28 8d      bt.s	0x8cd6eca
08cd6e78: 53 68      mov	r5,r8
08cd6e7a: 0e e1      mov	#14,r1
08cd6e7c: 17 30      cmp/gt	r1,r0
08cd6e7e: 05 8d      bt.s	0x8cd6e8c
08cd6e80: 0f 88      cmp/eq	#15,r0
08cd6e82: 0c 88      cmp/eq	#12,r0
08cd6e84: 06 89      bt	0x8cd6e94
08cd6e86: 93 64      mov	r9,r4
08cd6e88: 29 a0      bra	0x8cd6ede
08cd6e8a: 0b e5      mov	#11,r5
08cd6e8c: 22 89      bt	0x8cd6ed4
08cd6e8e: 93 64      mov	r9,r4
08cd6e90: 25 a0      bra	0x8cd6ede
08cd6e92: 0b e5      mov	#11,r5
08cd6e94: 18 d1      mov.l	0x8cd6ef8,r1  ; =0x4f7ea
08cd6e96: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6e98: 00 e5      mov	#0,r5
08cd6e9a: 83 64      mov	r8,r4
08cd6e9c: 93 65      mov	r9,r5
08cd6e9e: 17 d1      mov.l	0x8cd6efc,r1  ; =0x53e28
08cd6ea0: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6ea2: 7c 75      add	#124,r5
08cd6ea4: 08 20      tst	r0,r0
08cd6ea6: 1d 8d      bt.s	0x8cd6ee4
08cd6ea8: 00 e0      mov	#0,r0
08cd6eaa: 93 64      mov	r9,r4
08cd6eac: 14 d1      mov.l	0x8cd6f00,r1  ; =0x4f7d2
08cd6eae: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6eb0: 01 e5      mov	#1,r5
08cd6eb2: 93 64      mov	r9,r4
08cd6eb4: 50 74      add	#80,r4
08cd6eb6: 13 d1      mov.l	0x8cd6f04,r1  ; =0xffe87970
08cd6eb8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6eba: 93 65      mov	r9,r5
08cd6ebc: 93 64      mov	r9,r4
08cd6ebe: 70 74      add	#112,r4
08cd6ec0: 11 d1      mov.l	0x8cd6f08,r1  ; =0xffe87966
08cd6ec2: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6ec4: 93 65      mov	r9,r5
08cd6ec6: 0d a0      bra	0x8cd6ee4
08cd6ec8: 01 e0      mov	#1,r0
08cd6eca: 10 d1      mov.l	0x8cd6f0c,r1  ; =0x5000c
08cd6ecc: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6ece: 09 00      nop
08cd6ed0: 08 a0      bra	0x8cd6ee4
08cd6ed2: 09 00      nop
08cd6ed4: 0e d1      mov.l	0x8cd6f10,r1  ; =0x50002
08cd6ed6: 03 01      bsrf	r1  => CALL 0x8d26edc

### FktID=0x624  off=0x1df0  CYawVelocityVehicle  vt=0x9238808 (_ZTVN11CPxyVehicle19CYawVelocityVehicleE)
  vslots: [0]=0x8ce74b4 [1]=0x8ce7468 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd6e58 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd6e58 (160 insns) --
08cd6e58: 86 2f      mov.l	r8,@-r15
08cd6e5a: 96 2f      mov.l	r9,@-r15
08cd6e5c: c6 2f      mov.l	r12,@-r15
08cd6e5e: e6 2f      mov.l	r14,@-r15
08cd6e60: 22 4f      sts.l	pr,@-r15
08cd6e62: 24 c7      mova	0x8cd6ef4,r0
08cd6e64: 23 dc      mov.l	0x8cd6ef4,r12	! 59c270  ; =0x59c270
08cd6e66: 0c 3c      add	r0,r12
08cd6e68: f3 6e      mov	r15,r14
08cd6e6a: 43 69      mov	r4,r9
08cd6e6c: 53 61      mov	r5,r1
08cd6e6e: 08 71      add	#8,r1
08cd6e70: 10 61      mov.b	@r1,r1
08cd6e72: 1c 60      extu.b	r1,r0
08cd6e74: 0e 88      cmp/eq	#14,r0
08cd6e76: 28 8d      bt.s	0x8cd6eca
08cd6e78: 53 68      mov	r5,r8
08cd6e7a: 0e e1      mov	#14,r1
08cd6e7c: 17 30      cmp/gt	r1,r0
08cd6e7e: 05 8d      bt.s	0x8cd6e8c
08cd6e80: 0f 88      cmp/eq	#15,r0
08cd6e82: 0c 88      cmp/eq	#12,r0
08cd6e84: 06 89      bt	0x8cd6e94
08cd6e86: 93 64      mov	r9,r4
08cd6e88: 29 a0      bra	0x8cd6ede
08cd6e8a: 0b e5      mov	#11,r5
08cd6e8c: 22 89      bt	0x8cd6ed4
08cd6e8e: 93 64      mov	r9,r4
08cd6e90: 25 a0      bra	0x8cd6ede
08cd6e92: 0b e5      mov	#11,r5
08cd6e94: 18 d1      mov.l	0x8cd6ef8,r1	! 4f7ea  ; =0x4f7ea
08cd6e96: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6e98: 00 e5      mov	#0,r5
08cd6e9a: 83 64      mov	r8,r4
08cd6e9c: 93 65      mov	r9,r5
08cd6e9e: 17 d1      mov.l	0x8cd6efc,r1	! 53e28  ; =0x53e28
08cd6ea0: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6ea2: 7c 75      add	#124,r5
08cd6ea4: 08 20      tst	r0,r0
08cd6ea6: 1d 8d      bt.s	0x8cd6ee4
08cd6ea8: 00 e0      mov	#0,r0
08cd6eaa: 93 64      mov	r9,r4
08cd6eac: 14 d1      mov.l	0x8cd6f00,r1	! 4f7d2  ; =0x4f7d2
08cd6eae: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6eb0: 01 e5      mov	#1,r5
08cd6eb2: 93 64      mov	r9,r4
08cd6eb4: 50 74      add	#80,r4
08cd6eb6: 13 d1      mov.l	0x8cd6f04,r1	! ffe87970  ; =0xffe87970
08cd6eb8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6eba: 93 65      mov	r9,r5
08cd6ebc: 93 64      mov	r9,r4
08cd6ebe: 70 74      add	#112,r4
08cd6ec0: 11 d1      mov.l	0x8cd6f08,r1	! ffe87966  ; =0xffe87966
08cd6ec2: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd6ec4: 93 65      mov	r9,r5
08cd6ec6: 0d a0      bra	0x8cd6ee4
08cd6ec8: 01 e0      mov	#1,r0
08cd6eca: 10 d1      mov.l	0x8cd6f0c,r1	! 5000c  ; =0x5000c
08cd6ecc: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6ece: 09 00      nop
08cd6ed0: 08 a0      bra	0x8cd6ee4
08cd6ed2: 09 00      nop
08cd6ed4: 0e d1      mov.l	0x8cd6f10,r1	! 50002  ; =0x50002
08cd6ed6: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd6ed8: 09 00      nop
08cd6eda: 03 a0      bra	0x8cd6ee4
08cd6edc: 09 00      nop
08cd6ede: 0d d1      mov.l	0x8cd6f14,r1	! 4ed84  ; =0x4ed84
08cd6ee0: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd6ee2: 00 e6      mov	#0,r6
08cd6ee4: e3 6f      mov	r14,r15
08cd6ee6: 26 4f      lds.l	@r15+,pr
08cd6ee8: f6 6e      mov.l	@r15+,r14
08cd6eea: f6 6c      mov.l	@r15+,r12
08cd6eec: f6 69      mov.l	@r15+,r9
08cd6eee: 0b 00      rts
08cd6ef0: f6 68      mov.l	@r15+,r8
08cd6ef2: 09 00      nop
08cd6ef4: 70 c2      mov.l	r0,@(448,gbr)
08cd6ef6: 59 00      .word 0x0059
08cd6ef8: ea f7      fmov	fr14,@r7
08cd6efa: 04 00      mov.b	r0,@(r0,r0)
08cd6efc: 28 3e      sub	r2,r14
08cd6efe: 05 00      mov.w	r0,@(r0,r0)
08cd6f00: d2 f7      fmul	fr13,fr7
08cd6f02: 04 00      mov.b	r0,@(r0,r0)
08cd6f04: 70 79      add	#112,r9
08cd6f06: e8 ff      fmov	@r14,fr15
08cd6f08: 66 79      add	#102,r9
08cd6f0a: e8 ff      fmov	@r14,fr15
08cd6f0c: 0c 00      mov.b	@(r0,r0),r0
08cd6f0e: 05 00      mov.w	r0,@(r0,r0)
08cd6f10: 02 00      stc	sr,r0
08cd6f12: 05 00      mov.w	r0,@(r0,r0)
08cd6f14: 84 ed      mov	#-124,r13
08cd6f16: 04 00      mov.b	r0,@(r0,r0)
08cd6f18: 86 2f      mov.l	r8,@-r15
08cd6f1a: 96 2f      mov.l	r9,@-r15
08cd6f1c: c6 2f      mov.l	r12,@-r15
08cd6f1e: e6 2f      mov.l	r14,@-r15
08cd6f20: 22 4f      sts.l	pr,@-r15
08cd6f22: 2e c7      mova	0x8cd6fdc,r0
08cd6f24: 2d dc      mov.l	0x8cd6fdc,r12  ; =0x59c188
08cd6f26: 0c 3c      add	r0,r12
08cd6f28: f3 6e      mov	r15,r14
08cd6f2a: 43 69      mov	r4,r9
08cd6f2c: 53 61      mov	r5,r1
08cd6f2e: 08 71      add	#8,r1
08cd6f30: 10 61      mov.b	@r1,r1
08cd6f32: 1c 60      extu.b	r1,r0
08cd6f34: 0e 88      cmp/eq	#14,r0
08cd6f36: 3b 8d      bt.s	0x8cd6fb0
08cd6f38: 53 68      mov	r5,r8
08cd6f3a: 0e e1      mov	#14,r1
08cd6f3c: 17 30      cmp/gt	r1,r0
08cd6f3e: 05 8d      bt.s	0x8cd6f4c
08cd6f40: 0f 88      cmp/eq	#15,r0
08cd6f42: 0c 88      cmp/eq	#12,r0
08cd6f44: 06 89      bt	0x8cd6f54
08cd6f46: 93 64      mov	r9,r4
08cd6f48: 3c a0      bra	0x8cd6fc4
08cd6f4a: 0b e5      mov	#11,r5
08cd6f4c: 35 89      bt	0x8cd6fba
08cd6f4e: 93 64      mov	r9,r4
08cd6f50: 38 a0      bra	0x8cd6fc4
08cd6f52: 0b e5      mov	#11,r5
08cd6f54: 22 d1      mov.l	0x8cd6fe0,r1  ; =0x4f72a
08cd6f56: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6f58: 00 e5      mov	#0,r5
08cd6f5a: 83 64      mov	r8,r4
08cd6f5c: 93 65      mov	r9,r5
08cd6f5e: 21 d1      mov.l	0x8cd6fe4,r1  ; =0x53d68
08cd6f60: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd6f62: 7c 75      add	#124,r5
08cd6f64: 08 20      tst	r0,r0
08cd6f66: 30 8d      bt.s	0x8cd6fca
08cd6f68: 00 e0      mov	#0,r0
08cd6f6a: 83 64      mov	r8,r4
08cd6f6c: 34 91      mov.w	0x8cd6fd8,r1  ; =128 (0x80)
08cd6f6e: 93 65      mov	r9,r5
08cd6f70: 1c 35      add	r1,r5
08cd6f72: 1d d1      mov.l	0x8cd6fe8,r1  ; =0xc328
08cd6f74: 03 01      bsrf	r1  => CALL 0x8ce32a0
08cd6f76: 0f e6      mov	#15,r6
08cd6f78: 08 20      tst	r0,r0
08cd6f7a: 26 8d      bt.s	0x8cd6fca
08cd6f7c: 00 e0      mov	#0,r0
08cd6f7e: 2c 91      mov.w	0x8cd6fda,r1  ; =132 (0x84)
08cd6f80: 93 65      mov	r9,r5
08cd6f82: 1c 35      add	r1,r5
08cd6f84: 19 d1      mov.l	0x8cd6fec,r1  ; =0x53b86
08cd6f86: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cd6f88: 83 64      mov	r8,r4
08cd6f8a: 08 20      tst	r0,r0
08cd6f8c: 1d 8d      bt.s	0x8cd6fca
08cd6f8e: 00 e0      mov	#0,r0
08cd6f90: 93 64      mov	r9,r4
08cd6f92: 17 d1      mov.l	0x8cd6ff0,r1  ; =0x4f6ec
08cd6f94: 03 01      bsrf	r1  => CALL 0x8d26684
08cd6f96: 01 e5      mov	#1,r5

### FktID=0x712  off=0x2120  CWheelSpeed  vt=0x9238670 (_ZTVN11CPxyVehicle11CWheelSpeedE)
  vslots: [0]=0x8ce7814 [1]=0x8ce77c8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd7848 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd7848 (160 insns) --
08cd7848: 86 2f      mov.l	r8,@-r15
08cd784a: 96 2f      mov.l	r9,@-r15
08cd784c: c6 2f      mov.l	r12,@-r15
08cd784e: e6 2f      mov.l	r14,@-r15
08cd7850: 22 4f      sts.l	pr,@-r15
08cd7852: 3c c7      mova	0x8cd7944,r0
08cd7854: 3b dc      mov.l	0x8cd7944,r12	! 59b820  ; =0x59b820
08cd7856: 0c 3c      add	r0,r12
08cd7858: f3 6e      mov	r15,r14
08cd785a: 43 69      mov	r4,r9
08cd785c: 53 61      mov	r5,r1
08cd785e: 08 71      add	#8,r1
08cd7860: 10 61      mov.b	@r1,r1
08cd7862: 1c 60      extu.b	r1,r0
08cd7864: 0e 88      cmp/eq	#14,r0
08cd7866: 53 8d      bt.s	0x8cd7910
08cd7868: 53 68      mov	r5,r8
08cd786a: 0e e1      mov	#14,r1
08cd786c: 17 30      cmp/gt	r1,r0
08cd786e: 05 8d      bt.s	0x8cd787c
08cd7870: 0f 88      cmp/eq	#15,r0
08cd7872: 0c 88      cmp/eq	#12,r0
08cd7874: 06 89      bt	0x8cd7884
08cd7876: 93 64      mov	r9,r4
08cd7878: 54 a0      bra	0x8cd7924
08cd787a: 0b e5      mov	#11,r5
08cd787c: 4d 89      bt	0x8cd791a
08cd787e: 93 64      mov	r9,r4
08cd7880: 50 a0      bra	0x8cd7924
08cd7882: 0b e5      mov	#11,r5
08cd7884: 30 d1      mov.l	0x8cd7948,r1	! 4edfa  ; =0x4edfa
08cd7886: 03 01      bsrf	r1  => CALL 0x8d26684
08cd7888: 00 e5      mov	#0,r5
08cd788a: 83 64      mov	r8,r4
08cd788c: 93 65      mov	r9,r5
08cd788e: 2f d1      mov.l	0x8cd794c,r1	! 53438  ; =0x53438
08cd7890: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd7892: 7c 75      add	#124,r5
08cd7894: 08 20      tst	r0,r0
08cd7896: 48 8d      bt.s	0x8cd792a
08cd7898: 00 e0      mov	#0,r0
08cd789a: 83 64      mov	r8,r4
08cd789c: 93 65      mov	r9,r5
08cd789e: 4b 96      mov.w	0x8cd7938,r6	! 8000  ; =-32768 (0x8000)
08cd78a0: 4b 97      mov.w	0x8cd793a,r7	! 7fff  ; =32767 (0x7fff)
08cd78a2: 2b d1      mov.l	0x8cd7950,r1	! 534ec  ; =0x534ec
08cd78a4: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd78a6: 7e 75      add	#126,r5
08cd78a8: 08 20      tst	r0,r0
08cd78aa: 3e 8d      bt.s	0x8cd792a
08cd78ac: 00 e0      mov	#0,r0
08cd78ae: 45 91      mov.w	0x8cd793c,r1	! 80  ; =128 (0x80)
08cd78b0: 93 65      mov	r9,r5
08cd78b2: 1c 35      add	r1,r5
08cd78b4: 40 96      mov.w	0x8cd7938,r6	! 8000  ; =-32768 (0x8000)
08cd78b6: 40 97      mov.w	0x8cd793a,r7	! 7fff  ; =32767 (0x7fff)
08cd78b8: 26 d1      mov.l	0x8cd7954,r1	! 534d6  ; =0x534d6
08cd78ba: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd78bc: 83 64      mov	r8,r4
08cd78be: 08 20      tst	r0,r0
08cd78c0: 33 8d      bt.s	0x8cd792a
08cd78c2: 00 e0      mov	#0,r0
08cd78c4: 3b 91      mov.w	0x8cd793e,r1	! 82  ; =130 (0x82)
08cd78c6: 93 65      mov	r9,r5
08cd78c8: 1c 35      add	r1,r5
08cd78ca: 35 96      mov.w	0x8cd7938,r6	! 8000  ; =-32768 (0x8000)
08cd78cc: 35 97      mov.w	0x8cd793a,r7	! 7fff  ; =32767 (0x7fff)
08cd78ce: 22 d1      mov.l	0x8cd7958,r1	! 534c0  ; =0x534c0
08cd78d0: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd78d2: 83 64      mov	r8,r4
08cd78d4: 08 20      tst	r0,r0
08cd78d6: 28 8d      bt.s	0x8cd792a
08cd78d8: 00 e0      mov	#0,r0
08cd78da: 31 91      mov.w	0x8cd7940,r1	! 84  ; =132 (0x84)
08cd78dc: 93 65      mov	r9,r5
08cd78de: 1c 35      add	r1,r5
08cd78e0: 2a 96      mov.w	0x8cd7938,r6	! 8000  ; =-32768 (0x8000)
08cd78e2: 2a 97      mov.w	0x8cd793a,r7	! 7fff  ; =32767 (0x7fff)
08cd78e4: 1d d1      mov.l	0x8cd795c,r1	! 534aa  ; =0x534aa
08cd78e6: 03 01      bsrf	r1  => CALL 0x8d2ad94
08cd78e8: 83 64      mov	r8,r4
08cd78ea: 08 20      tst	r0,r0
08cd78ec: 1d 8d      bt.s	0x8cd792a
08cd78ee: 00 e0      mov	#0,r0
08cd78f0: 93 64      mov	r9,r4
08cd78f2: 1b d1      mov.l	0x8cd7960,r1	! 4ed8c  ; =0x4ed8c
08cd78f4: 03 01      bsrf	r1  => CALL 0x8d26684
08cd78f6: 01 e5      mov	#1,r5
08cd78f8: 93 64      mov	r9,r4
08cd78fa: 50 74      add	#80,r4
08cd78fc: 19 d1      mov.l	0x8cd7964,r1	! ffe86f2a  ; =0xffe86f2a
08cd78fe: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd7900: 93 65      mov	r9,r5
08cd7902: 93 64      mov	r9,r4
08cd7904: 70 74      add	#112,r4
08cd7906: 18 d1      mov.l	0x8cd7968,r1	! ffe86f20  ; =0xffe86f20
08cd7908: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd790a: 93 65      mov	r9,r5
08cd790c: 0d a0      bra	0x8cd792a
08cd790e: 01 e0      mov	#1,r0
08cd7910: 16 d1      mov.l	0x8cd796c,r1	! 4f5c6  ; =0x4f5c6
08cd7912: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd7914: 09 00      nop
08cd7916: 08 a0      bra	0x8cd792a
08cd7918: 09 00      nop
08cd791a: 15 d1      mov.l	0x8cd7970,r1	! 4f5bc  ; =0x4f5bc
08cd791c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd791e: 09 00      nop
08cd7920: 03 a0      bra	0x8cd792a
08cd7922: 09 00      nop
08cd7924: 13 d1      mov.l	0x8cd7974,r1	! 4e33e  ; =0x4e33e
08cd7926: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd7928: 00 e6      mov	#0,r6
08cd792a: e3 6f      mov	r14,r15
08cd792c: 26 4f      lds.l	@r15+,pr
08cd792e: f6 6e      mov.l	@r15+,r14
08cd7930: f6 6c      mov.l	@r15+,r12
08cd7932: f6 69      mov.l	@r15+,r9
08cd7934: 0b 00      rts
08cd7936: f6 68      mov.l	@r15+,r8
08cd7938: 00 80      mov.b	r0,@(0,r0)
08cd793a: ff 7f      add	#-1,r15
08cd793c: 80 00      .word 0x0080
08cd793e: 82 00      stc	r0_bank,r0
08cd7940: 84 00      mov.b	r8,@(r0,r0)
08cd7942: 09 00      nop
08cd7944: 20 b8      bsr	0x8cd6988
08cd7946: 59 00      .word 0x0059
08cd7948: fa ed      mov	#-6,r13
08cd794a: 04 00      mov.b	r0,@(r0,r0)
08cd794c: 38 34      sub	r3,r4
08cd794e: 05 00      mov.w	r0,@(r0,r0)
08cd7950: ec 34      add	r14,r4
08cd7952: 05 00      mov.w	r0,@(r0,r0)
08cd7954: d6 34      cmp/hi	r13,r4
08cd7956: 05 00      mov.w	r0,@(r0,r0)
08cd7958: c0 34      cmp/eq	r12,r4
08cd795a: 05 00      mov.w	r0,@(r0,r0)
08cd795c: aa 34      subc	r10,r4
08cd795e: 05 00      mov.w	r0,@(r0,r0)
08cd7960: 8c ed      mov	#-116,r13
08cd7962: 04 00      mov.b	r0,@(r0,r0)
08cd7964: 2a 6f      negc	r2,r15
08cd7966: e8 ff      fmov	@r14,fr15
08cd7968: 20 6f      mov.b	@r2,r15
08cd796a: e8 ff      fmov	@r14,fr15
08cd796c: c6 f5      fmov	@(r0,r12),fr5
08cd796e: 04 00      mov.b	r0,@(r0,r0)
08cd7970: bc f5      fmov	fr11,fr5
08cd7972: 04 00      mov.b	r0,@(r0,r0)
08cd7974: 3e e3      mov	#62,r3
08cd7976: 04 00      mov.b	r0,@(r0,r0)
08cd7978: 86 2f      mov.l	r8,@-r15
08cd797a: 96 2f      mov.l	r9,@-r15
08cd797c: c6 2f      mov.l	r12,@-r15
08cd797e: e6 2f      mov.l	r14,@-r15
08cd7980: 22 4f      sts.l	pr,@-r15
08cd7982: 0e c7      mova	0x8cd79bc,r0
08cd7984: 0d dc      mov.l	0x8cd79bc,r12  ; =0x59b7a8
08cd7986: 0c 3c      add	r0,r12

### FktID=0xc02  off=0x263c  CTyrePressure  vt=0x92383c8 (_ZTVN11CPxyVehicle13CTyrePressureE)
  vslots: [0]=0x8ce7d94 [1]=0x8ce7d48 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd8740 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd8740 (160 insns) --
08cd8740: 86 2f      mov.l	r8,@-r15
08cd8742: 96 2f      mov.l	r9,@-r15
08cd8744: c6 2f      mov.l	r12,@-r15
08cd8746: e6 2f      mov.l	r14,@-r15
08cd8748: 22 4f      sts.l	pr,@-r15
08cd874a: 2b c7      mova	0x8cd87f8,r0
08cd874c: 2a dc      mov.l	0x8cd87f8,r12	! 59a96c  ; =0x59a96c
08cd874e: 0c 3c      add	r0,r12
08cd8750: f3 6e      mov	r15,r14
08cd8752: 43 69      mov	r4,r9
08cd8754: 53 61      mov	r5,r1
08cd8756: 08 71      add	#8,r1
08cd8758: 10 61      mov.b	@r1,r1
08cd875a: 1c 60      extu.b	r1,r0
08cd875c: 0c 88      cmp/eq	#12,r0
08cd875e: 05 8d      bt.s	0x8cd876c
08cd8760: 53 68      mov	r5,r8
08cd8762: 0f 88      cmp/eq	#15,r0
08cd8764: 37 89      bt	0x8cd87d6
08cd8766: 0b e5      mov	#11,r5
08cd8768: 3a a0      bra	0x8cd87e0
08cd876a: 09 00      nop
08cd876c: 23 d1      mov.l	0x8cd87fc,r1	! 4df12  ; =0x4df12
08cd876e: 03 01      bsrf	r1  => CALL 0x8d26684
08cd8770: 00 e5      mov	#0,r5
08cd8772: 83 64      mov	r8,r4
08cd8774: 93 65      mov	r9,r5
08cd8776: 22 d1      mov.l	0x8cd8800,r1	! 52550  ; =0x52550
08cd8778: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd877a: 7c 75      add	#124,r5
08cd877c: 08 20      tst	r0,r0
08cd877e: 32 8d      bt.s	0x8cd87e6
08cd8780: 00 e0      mov	#0,r0
08cd8782: 83 64      mov	r8,r4
08cd8784: 93 65      mov	r9,r5
08cd8786: 1f d1      mov.l	0x8cd8804,r1	! 52540  ; =0x52540
08cd8788: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd878a: 7e 75      add	#126,r5
08cd878c: 08 20      tst	r0,r0
08cd878e: 2a 8d      bt.s	0x8cd87e6
08cd8790: 00 e0      mov	#0,r0
08cd8792: 2f 91      mov.w	0x8cd87f4,r1	! 80  ; =128 (0x80)
08cd8794: 93 65      mov	r9,r5
08cd8796: 1c 35      add	r1,r5
08cd8798: 1b d1      mov.l	0x8cd8808,r1	! 5252e  ; =0x5252e
08cd879a: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd879c: 83 64      mov	r8,r4
08cd879e: 08 20      tst	r0,r0
08cd87a0: 21 8d      bt.s	0x8cd87e6
08cd87a2: 00 e0      mov	#0,r0
08cd87a4: 27 91      mov.w	0x8cd87f6,r1	! 82  ; =130 (0x82)
08cd87a6: 93 65      mov	r9,r5
08cd87a8: 1c 35      add	r1,r5
08cd87aa: 18 d1      mov.l	0x8cd880c,r1	! 5251c  ; =0x5251c
08cd87ac: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd87ae: 83 64      mov	r8,r4
08cd87b0: 08 20      tst	r0,r0
08cd87b2: 18 8d      bt.s	0x8cd87e6
08cd87b4: 00 e0      mov	#0,r0
08cd87b6: 93 64      mov	r9,r4
08cd87b8: 15 d1      mov.l	0x8cd8810,r1	! 4dec6  ; =0x4dec6
08cd87ba: 03 01      bsrf	r1  => CALL 0x8d26684
08cd87bc: 01 e5      mov	#1,r5
08cd87be: 93 64      mov	r9,r4
08cd87c0: 50 74      add	#80,r4
08cd87c2: 14 d1      mov.l	0x8cd8814,r1	! ffe86064  ; =0xffe86064
08cd87c4: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd87c6: 93 65      mov	r9,r5
08cd87c8: 93 64      mov	r9,r4
08cd87ca: 70 74      add	#112,r4
08cd87cc: 12 d1      mov.l	0x8cd8818,r1	! ffe8605a  ; =0xffe8605a
08cd87ce: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd87d0: 93 65      mov	r9,r5
08cd87d2: 08 a0      bra	0x8cd87e6
08cd87d4: 01 e0      mov	#1,r0
08cd87d6: 11 d1      mov.l	0x8cd881c,r1	! 4e700  ; =0x4e700
08cd87d8: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd87da: 09 00      nop
08cd87dc: 03 a0      bra	0x8cd87e6
08cd87de: 09 00      nop
08cd87e0: 0f d1      mov.l	0x8cd8820,r1	! 4d482  ; =0x4d482
08cd87e2: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd87e4: 00 e6      mov	#0,r6
08cd87e6: e3 6f      mov	r14,r15
08cd87e8: 26 4f      lds.l	@r15+,pr
08cd87ea: f6 6e      mov.l	@r15+,r14
08cd87ec: f6 6c      mov.l	@r15+,r12
08cd87ee: f6 69      mov.l	@r15+,r9
08cd87f0: 0b 00      rts
08cd87f2: f6 68      mov.l	@r15+,r8
08cd87f4: 80 00      .word 0x0080
08cd87f6: 82 00      stc	r0_bank,r0
08cd87f8: 6c a9      bra	0x8cd7ad4
08cd87fa: 59 00      .word 0x0059
08cd87fc: 12 df      mov.l	0x8cd8848,r15	! d11765e3  ; =0xd11765e3
08cd87fe: 04 00      mov.b	r0,@(r0,r0)
08cd8800: 50 25      mov.b	r5,@r5
08cd8802: 05 00      mov.w	r0,@(r0,r0)
08cd8804: 40 25      mov.b	r4,@r5
08cd8806: 05 00      mov.w	r0,@(r0,r0)
08cd8808: 2e 25      mulu.w	r2,r5
08cd880a: 05 00      mov.w	r0,@(r0,r0)
08cd880c: 1c 25      cmp/str	r1,r5
08cd880e: 05 00      mov.w	r0,@(r0,r0)
08cd8810: c6 de      mov.l	0x8cd8b2c,r14  ; =0x103d114
08cd8812: 04 00      mov.b	r0,@(r0,r0)
08cd8814: 64 60      mov.b	@r6+,r0
08cd8816: e8 ff      fmov	@r14,fr15
08cd8818: 5a 60      negc	r5,r0
08cd881a: e8 ff      fmov	@r14,fr15
08cd881c: 00 e7      mov	#0,r7
08cd881e: 04 00      mov.b	r0,@(r0,r0)
08cd8820: 82 d4      mov.l	0x8cd8a2c,r4  ; =0x6ef64f26
08cd8822: 04 00      mov.b	r0,@(r0,r0)
08cd8824: 86 2f      mov.l	r8,@-r15
08cd8826: 96 2f      mov.l	r9,@-r15
08cd8828: c6 2f      mov.l	r12,@-r15
08cd882a: e6 2f      mov.l	r14,@-r15
08cd882c: cb ff      fmov	fr12,@-r15
08cd882e: 22 4f      sts.l	pr,@-r15
08cd8830: 1b c7      mova	0x8cd88a0,r0
08cd8832: 1b dc      mov.l	0x8cd88a0,r12  ; =0x59a8c4
08cd8834: 0c 3c      add	r0,r12
08cd8836: d8 7f      add	#-40,r15
08cd8838: f3 6e      mov	r15,r14
08cd883a: 43 69      mov	r4,r9
08cd883c: 53 68      mov	r5,r8
08cd883e: e3 64      mov	r14,r4
08cd8840: 18 d1      mov.l	0x8cd88a4,r1  ; =0x529ea
08cd8842: 03 01      bsrf	r1  => CALL 0x8d2b230
08cd8844: ff e5      mov	#-1,r5
08cd8846: 93 64      mov	r9,r4
08cd8848: e3 65      mov	r14,r5
08cd884a: 17 d1      mov.l	0x8cd88a8,r1  ; =0x4e484
08cd884c: 03 01      bsrf	r1  => CALL 0x8d26cd4
08cd884e: 00 e6      mov	#0,r6
08cd8850: 08 20      tst	r0,r0
08cd8852: 04 8b      bf	0x8cd885e
08cd8854: 15 d1      mov.l	0x8cd88ac,r1  ; =0xff5366da
08cd8856: 03 01      bsrf	r1  => CALL 0x820ef34
08cd8858: e3 64      mov	r14,r4
08cd885a: 17 a0      bra	0x8cd888c
08cd885c: 00 e0      mov	#0,r0
08cd885e: e3 64      mov	r14,r4
08cd8860: 1d 96      mov.w	0x8cd889e,r6  ; =255 (0xff)
08cd8862: 13 d1      mov.l	0x8cd88b0,r1  ; =0xb158
08cd8864: 03 01      bsrf	r1  => CALL 0x8ce39c0
08cd8866: 83 65      mov	r8,r5
08cd8868: 08 20      tst	r0,r0
08cd886a: 04 8b      bf	0x8cd8876
08cd886c: 11 d1      mov.l	0x8cd88b4,r1  ; =0xff5366c2
08cd886e: 03 01      bsrf	r1  => CALL 0x820ef34
08cd8870: e3 64      mov	r14,r4
08cd8872: 0b a0      bra	0x8cd888c
08cd8874: 00 e0      mov	#0,r0
08cd8876: 93 64      mov	r9,r4
08cd8878: 0f d1      mov.l	0x8cd88b8,r1  ; =0x4e53e
08cd887a: 03 01      bsrf	r1  => CALL 0x8d26dbc
08cd887c: e3 65      mov	r14,r5
08cd887e: 5a 40      lds	r0,fpul

### FktID=0xc09  off=0x28b0  CTyreTemperature  vt=0x9238274 (_ZTVN11CPxyVehicle16CTyreTemperatureE)
  vslots: [0]=0x8ce8044 [1]=0x8ce7ff8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cd8da0 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cd8da0 (160 insns) --
08cd8da0: 86 2f      mov.l	r8,@-r15
08cd8da2: 96 2f      mov.l	r9,@-r15
08cd8da4: c6 2f      mov.l	r12,@-r15
08cd8da6: e6 2f      mov.l	r14,@-r15
08cd8da8: 22 4f      sts.l	pr,@-r15
08cd8daa: 2b c7      mova	0x8cd8e58,r0
08cd8dac: 2a dc      mov.l	0x8cd8e58,r12	! 59a30c  ; =0x59a30c
08cd8dae: 0c 3c      add	r0,r12
08cd8db0: f3 6e      mov	r15,r14
08cd8db2: 43 69      mov	r4,r9
08cd8db4: 53 61      mov	r5,r1
08cd8db6: 08 71      add	#8,r1
08cd8db8: 10 61      mov.b	@r1,r1
08cd8dba: 1c 60      extu.b	r1,r0
08cd8dbc: 0c 88      cmp/eq	#12,r0
08cd8dbe: 05 8d      bt.s	0x8cd8dcc
08cd8dc0: 53 68      mov	r5,r8
08cd8dc2: 0f 88      cmp/eq	#15,r0
08cd8dc4: 37 89      bt	0x8cd8e36
08cd8dc6: 0b e5      mov	#11,r5
08cd8dc8: 3a a0      bra	0x8cd8e40
08cd8dca: 09 00      nop
08cd8dcc: 23 d1      mov.l	0x8cd8e5c,r1	! 4d8b2  ; =0x4d8b2
08cd8dce: 03 01      bsrf	r1  => CALL 0x8d26684
08cd8dd0: 00 e5      mov	#0,r5
08cd8dd2: 83 64      mov	r8,r4
08cd8dd4: 93 65      mov	r9,r5
08cd8dd6: 22 d1      mov.l	0x8cd8e60,r1	! 51ef0  ; =0x51ef0
08cd8dd8: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd8dda: 7c 75      add	#124,r5
08cd8ddc: 08 20      tst	r0,r0
08cd8dde: 32 8d      bt.s	0x8cd8e46
08cd8de0: 00 e0      mov	#0,r0
08cd8de2: 83 64      mov	r8,r4
08cd8de4: 93 65      mov	r9,r5
08cd8de6: 1f d1      mov.l	0x8cd8e64,r1	! 51ee0  ; =0x51ee0
08cd8de8: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd8dea: 7e 75      add	#126,r5
08cd8dec: 08 20      tst	r0,r0
08cd8dee: 2a 8d      bt.s	0x8cd8e46
08cd8df0: 00 e0      mov	#0,r0
08cd8df2: 2f 91      mov.w	0x8cd8e54,r1	! 80  ; =128 (0x80)
08cd8df4: 93 65      mov	r9,r5
08cd8df6: 1c 35      add	r1,r5
08cd8df8: 1b d1      mov.l	0x8cd8e68,r1	! 51ece  ; =0x51ece
08cd8dfa: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd8dfc: 83 64      mov	r8,r4
08cd8dfe: 08 20      tst	r0,r0
08cd8e00: 21 8d      bt.s	0x8cd8e46
08cd8e02: 00 e0      mov	#0,r0
08cd8e04: 27 91      mov.w	0x8cd8e56,r1	! 82  ; =130 (0x82)
08cd8e06: 93 65      mov	r9,r5
08cd8e08: 1c 35      add	r1,r5
08cd8e0a: 18 d1      mov.l	0x8cd8e6c,r1	! 51ebc  ; =0x51ebc
08cd8e0c: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd8e0e: 83 64      mov	r8,r4
08cd8e10: 08 20      tst	r0,r0
08cd8e12: 18 8d      bt.s	0x8cd8e46
08cd8e14: 00 e0      mov	#0,r0
08cd8e16: 93 64      mov	r9,r4
08cd8e18: 15 d1      mov.l	0x8cd8e70,r1	! 4d866  ; =0x4d866
08cd8e1a: 03 01      bsrf	r1  => CALL 0x8d26684
08cd8e1c: 01 e5      mov	#1,r5
08cd8e1e: 93 64      mov	r9,r4
08cd8e20: 50 74      add	#80,r4
08cd8e22: 14 d1      mov.l	0x8cd8e74,r1	! ffe85a04  ; =0xffe85a04
08cd8e24: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd8e26: 93 65      mov	r9,r5
08cd8e28: 93 64      mov	r9,r4
08cd8e2a: 70 74      add	#112,r4
08cd8e2c: 12 d1      mov.l	0x8cd8e78,r1	! ffe859fa  ; =0xffe859fa
08cd8e2e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd8e30: 93 65      mov	r9,r5
08cd8e32: 08 a0      bra	0x8cd8e46
08cd8e34: 01 e0      mov	#1,r0
08cd8e36: 11 d1      mov.l	0x8cd8e7c,r1	! 4e0a0  ; =0x4e0a0
08cd8e38: 03 01      bsrf	r1  => CALL 0x8d26edc
08cd8e3a: 09 00      nop
08cd8e3c: 03 a0      bra	0x8cd8e46
08cd8e3e: 09 00      nop
08cd8e40: 0f d1      mov.l	0x8cd8e80,r1	! 4ce22  ; =0x4ce22
08cd8e42: 03 01      bsrf	r1  => CALL 0x8d25c68
08cd8e44: 00 e6      mov	#0,r6
08cd8e46: e3 6f      mov	r14,r15
08cd8e48: 26 4f      lds.l	@r15+,pr
08cd8e4a: f6 6e      mov.l	@r15+,r14
08cd8e4c: f6 6c      mov.l	@r15+,r12
08cd8e4e: f6 69      mov.l	@r15+,r9
08cd8e50: 0b 00      rts
08cd8e52: f6 68      mov.l	@r15+,r8
08cd8e54: 80 00      .word 0x0080
08cd8e56: 82 00      stc	r0_bank,r0
08cd8e58: 0c a3      bra	0x8cd9474
08cd8e5a: 59 00      .word 0x0059
08cd8e5c: b2 d8      mov.l	0x8cd9128,r8  ; =0x4dde6
08cd8e5e: 04 00      mov.b	r0,@(r0,r0)
08cd8e60: f0 1e      mov.l	r15,@(0,r14)
08cd8e62: 05 00      mov.w	r0,@(r0,r0)
08cd8e64: e0 1e      mov.l	r14,@(0,r14)
08cd8e66: 05 00      mov.w	r0,@(r0,r0)
08cd8e68: ce 1e      mov.l	r12,@(56,r14)
08cd8e6a: 05 00      mov.w	r0,@(r0,r0)
08cd8e6c: bc 1e      mov.l	r11,@(48,r14)
08cd8e6e: 05 00      mov.w	r0,@(r0,r0)
08cd8e70: 66 d8      mov.l	0x8cd900c,r8  ; =0x59a158
08cd8e72: 04 00      mov.b	r0,@(r0,r0)
08cd8e74: 04 5a      mov.l	@(16,r0),r10
08cd8e76: e8 ff      fmov	@r14,fr15
08cd8e78: fa 59      mov.l	@(40,r15),r9
08cd8e7a: e8 ff      fmov	@r14,fr15
08cd8e7c: a0 e0      mov	#-96,r0
08cd8e7e: 04 00      mov.b	r0,@(r0,r0)
08cd8e80: 22 ce      xor.b	#34,@(r0,gbr)
08cd8e82: 04 00      mov.b	r0,@(r0,r0)
08cd8e84: 86 2f      mov.l	r8,@-r15
08cd8e86: 96 2f      mov.l	r9,@-r15
08cd8e88: c6 2f      mov.l	r12,@-r15
08cd8e8a: e6 2f      mov.l	r14,@-r15
08cd8e8c: 22 4f      sts.l	pr,@-r15
08cd8e8e: 1d c7      mova	0x8cd8f04,r0
08cd8e90: 1c dc      mov.l	0x8cd8f04,r12  ; =0x59a260
08cd8e92: 0c 3c      add	r0,r12
08cd8e94: f3 6e      mov	r15,r14
08cd8e96: 43 69      mov	r4,r9
08cd8e98: 53 61      mov	r5,r1
08cd8e9a: 08 71      add	#8,r1
08cd8e9c: 10 61      mov.b	@r1,r1
08cd8e9e: 1c 60      extu.b	r1,r0
08cd8ea0: 0c 88      cmp/eq	#12,r0
08cd8ea2: 05 8d      bt.s	0x8cd8eb0
08cd8ea4: 53 68      mov	r5,r8
08cd8ea6: 0f 88      cmp/eq	#15,r0
08cd8ea8: 1d 89      bt	0x8cd8ee6
08cd8eaa: 0b e5      mov	#11,r5
08cd8eac: 20 a0      bra	0x8cd8ef0
08cd8eae: 09 00      nop
08cd8eb0: 15 d1      mov.l	0x8cd8f08,r1  ; =0x4d7ce
08cd8eb2: 03 01      bsrf	r1  => CALL 0x8d26684
08cd8eb4: 00 e5      mov	#0,r5
08cd8eb6: 83 64      mov	r8,r4
08cd8eb8: 93 65      mov	r9,r5
08cd8eba: 14 d1      mov.l	0x8cd8f0c,r1  ; =0x51e0c
08cd8ebc: 03 01      bsrf	r1  => CALL 0x8d2accc
08cd8ebe: 7c 75      add	#124,r5
08cd8ec0: 08 20      tst	r0,r0
08cd8ec2: 18 8d      bt.s	0x8cd8ef6
08cd8ec4: 00 e0      mov	#0,r0
08cd8ec6: 93 64      mov	r9,r4
08cd8ec8: 11 d1      mov.l	0x8cd8f10,r1  ; =0x4d7b6
08cd8eca: 03 01      bsrf	r1  => CALL 0x8d26684
08cd8ecc: 01 e5      mov	#1,r5
08cd8ece: 93 64      mov	r9,r4
08cd8ed0: 50 74      add	#80,r4
08cd8ed2: 10 d1      mov.l	0x8cd8f14,r1  ; =0xffe85954
08cd8ed4: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cd8ed6: 93 65      mov	r9,r5
08cd8ed8: 93 64      mov	r9,r4
08cd8eda: 70 74      add	#112,r4
08cd8edc: 0e d1      mov.l	0x8cd8f18,r1  ; =0xffe8594a
08cd8ede: 03 01      bsrf	r1  => CALL 0x8b5e82c

### FktID=0xc73  off=0x3938  CVehicleDynamic  vt=0x9237a38 (_ZTVN11CPxyVehicle15CVehicleDynamicE)
  vslots: [0]=0x8ce9114 [1]=0x8ce90c8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cdd4f8 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cdd4f8 (160 insns) --
08cdd4f8: 86 2f      mov.l	r8,@-r15
08cdd4fa: 96 2f      mov.l	r9,@-r15
08cdd4fc: c6 2f      mov.l	r12,@-r15
08cdd4fe: e6 2f      mov.l	r14,@-r15
08cdd500: 22 4f      sts.l	pr,@-r15
08cdd502: 2e c7      mova	0x8cdd5bc,r0
08cdd504: 2d dc      mov.l	0x8cdd5bc,r12	! 595ba8  ; =0x595ba8
08cdd506: 0c 3c      add	r0,r12
08cdd508: f3 6e      mov	r15,r14
08cdd50a: 43 68      mov	r4,r8
08cdd50c: 53 61      mov	r5,r1
08cdd50e: 08 71      add	#8,r1
08cdd510: 10 61      mov.b	@r1,r1
08cdd512: 1c 60      extu.b	r1,r0
08cdd514: 0c 88      cmp/eq	#12,r0
08cdd516: 05 8d      bt.s	0x8cdd524
08cdd518: 53 69      mov	r5,r9
08cdd51a: 0f 88      cmp/eq	#15,r0
08cdd51c: 3c 89      bt	0x8cdd598
08cdd51e: 0b e5      mov	#11,r5
08cdd520: 3f a0      bra	0x8cdd5a2
08cdd522: 09 00      nop
08cdd524: 26 d1      mov.l	0x8cdd5c0,r1	! 4915a  ; =0x4915a
08cdd526: 03 01      bsrf	r1  => CALL 0x8d26684
08cdd528: 00 e5      mov	#0,r5
08cdd52a: 93 64      mov	r9,r4
08cdd52c: 83 65      mov	r8,r5
08cdd52e: 7c 75      add	#124,r5
08cdd530: 24 d1      mov.l	0x8cdd5c4,r1	! 7886  ; =0x7886
08cdd532: 03 01      bsrf	r1  => CALL 0x8ce4dbc
08cdd534: 0f e6      mov	#15,r6
08cdd536: 08 20      tst	r0,r0
08cdd538: 36 8d      bt.s	0x8cdd5a8
08cdd53a: 00 e0      mov	#0,r0
08cdd53c: 93 64      mov	r9,r4
08cdd53e: 3a 91      mov.w	0x8cdd5b6,r1	! 80  ; =128 (0x80)
08cdd540: 83 65      mov	r8,r5
08cdd542: 1c 35      add	r1,r5
08cdd544: 20 d1      mov.l	0x8cdd5c8,r1	! 78b6  ; =0x78b6
08cdd546: 03 01      bsrf	r1  => CALL 0x8ce4e00
08cdd548: 0f e6      mov	#15,r6
08cdd54a: 08 20      tst	r0,r0
08cdd54c: 2c 8d      bt.s	0x8cdd5a8
08cdd54e: 00 e0      mov	#0,r0
08cdd550: 93 64      mov	r9,r4
08cdd552: 31 91      mov.w	0x8cdd5b8,r1	! 84  ; =132 (0x84)
08cdd554: 83 65      mov	r8,r5
08cdd556: 1c 35      add	r1,r5
08cdd558: 1c d1      mov.l	0x8cdd5cc,r1	! 78e6  ; =0x78e6
08cdd55a: 03 01      bsrf	r1  => CALL 0x8ce4e44
08cdd55c: 0f e6      mov	#15,r6
08cdd55e: 08 20      tst	r0,r0
08cdd560: 22 8d      bt.s	0x8cdd5a8
08cdd562: 00 e0      mov	#0,r0
08cdd564: 93 64      mov	r9,r4
08cdd566: 28 91      mov.w	0x8cdd5ba,r1	! 88  ; =136 (0x88)
08cdd568: 83 65      mov	r8,r5
08cdd56a: 1c 35      add	r1,r5
08cdd56c: 18 d1      mov.l	0x8cdd5d0,r1	! 7916  ; =0x7916
08cdd56e: 03 01      bsrf	r1  => CALL 0x8ce4e88
08cdd570: 0f e6      mov	#15,r6
08cdd572: 08 20      tst	r0,r0
08cdd574: 18 8d      bt.s	0x8cdd5a8
08cdd576: 00 e0      mov	#0,r0
08cdd578: 83 64      mov	r8,r4
08cdd57a: 16 d1      mov.l	0x8cdd5d4,r1	! 49104  ; =0x49104
08cdd57c: 03 01      bsrf	r1  => CALL 0x8d26684
08cdd57e: 01 e5      mov	#1,r5
08cdd580: 83 64      mov	r8,r4
08cdd582: 50 74      add	#80,r4
08cdd584: 14 d1      mov.l	0x8cdd5d8,r1	! ffe812a2  ; =0xffe812a2
08cdd586: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cdd588: 83 65      mov	r8,r5
08cdd58a: 83 64      mov	r8,r4
08cdd58c: 70 74      add	#112,r4
08cdd58e: 13 d1      mov.l	0x8cdd5dc,r1	! ffe81298  ; =0xffe81298
08cdd590: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cdd592: 83 65      mov	r8,r5
08cdd594: 08 a0      bra	0x8cdd5a8
08cdd596: 01 e0      mov	#1,r0
08cdd598: 11 d1      mov.l	0x8cdd5e0,r1	! 4993e  ; =0x4993e
08cdd59a: 03 01      bsrf	r1  => CALL 0x8d26edc
08cdd59c: 09 00      nop
08cdd59e: 03 a0      bra	0x8cdd5a8
08cdd5a0: 09 00      nop
08cdd5a2: 10 d1      mov.l	0x8cdd5e4,r1	! 486c0  ; =0x486c0
08cdd5a4: 03 01      bsrf	r1  => CALL 0x8d25c68
08cdd5a6: 00 e6      mov	#0,r6
08cdd5a8: e3 6f      mov	r14,r15
08cdd5aa: 26 4f      lds.l	@r15+,pr
08cdd5ac: f6 6e      mov.l	@r15+,r14
08cdd5ae: f6 6c      mov.l	@r15+,r12
08cdd5b0: f6 69      mov.l	@r15+,r9
08cdd5b2: 0b 00      rts
08cdd5b4: f6 68      mov.l	@r15+,r8
08cdd5b6: 80 00      .word 0x0080
08cdd5b8: 84 00      mov.b	r8,@(r0,r0)
08cdd5ba: 88 00      .word 0x0088
08cdd5bc: a8 5b      mov.l	@(32,r10),r11
08cdd5be: 59 00      .word 0x0059
08cdd5c0: 5a 91      mov.w	0x8cdd678,r1  ; =25987 (0x6583)
08cdd5c2: 04 00      mov.b	r0,@(r0,r0)
08cdd5c4: 86 78      add	#-122,r8
08cdd5c6: 00 00      .word 0x0000
08cdd5c8: b6 78      add	#-74,r8
08cdd5ca: 00 00      .word 0x0000
08cdd5cc: e6 78      add	#-26,r8
08cdd5ce: 00 00      .word 0x0000
08cdd5d0: 16 79      add	#22,r9
08cdd5d2: 00 00      .word 0x0000
08cdd5d4: 04 91      mov.w	0x8cdd5e0,r1	! 993e  ; =-26306 (0x993e)
08cdd5d6: 04 00      mov.b	r0,@(r0,r0)
08cdd5d8: a2 12      mov.l	r10,@(8,r2)
08cdd5da: e8 ff      fmov	@r14,fr15
08cdd5dc: 98 12      mov.l	r9,@(32,r2)
08cdd5de: e8 ff      fmov	@r14,fr15
08cdd5e0: 3e 99      mov.w	0x8cdd660,r9  ; =-6641 (0xe60f)
08cdd5e2: 04 00      mov.b	r0,@(r0,r0)
08cdd5e4: c0 86      .word 0x86c0
08cdd5e6: 04 00      mov.b	r0,@(r0,r0)
08cdd5e8: 86 2f      mov.l	r8,@-r15
08cdd5ea: 96 2f      mov.l	r9,@-r15
08cdd5ec: c6 2f      mov.l	r12,@-r15
08cdd5ee: e6 2f      mov.l	r14,@-r15
08cdd5f0: 22 4f      sts.l	pr,@-r15
08cdd5f2: 2e c7      mova	0x8cdd6ac,r0
08cdd5f4: 2d dc      mov.l	0x8cdd6ac,r12  ; =0x595ab8
08cdd5f6: 0c 3c      add	r0,r12
08cdd5f8: f3 6e      mov	r15,r14
08cdd5fa: 43 68      mov	r4,r8
08cdd5fc: 53 61      mov	r5,r1
08cdd5fe: 08 71      add	#8,r1
08cdd600: 10 61      mov.b	@r1,r1
08cdd602: 1c 60      extu.b	r1,r0
08cdd604: 0c 88      cmp/eq	#12,r0
08cdd606: 05 8d      bt.s	0x8cdd614
08cdd608: 53 69      mov	r5,r9
08cdd60a: 0f 88      cmp/eq	#15,r0
08cdd60c: 3c 89      bt	0x8cdd688
08cdd60e: 0b e5      mov	#11,r5
08cdd610: 3f a0      bra	0x8cdd692
08cdd612: 09 00      nop
08cdd614: 26 d1      mov.l	0x8cdd6b0,r1  ; =0x4906a
08cdd616: 03 01      bsrf	r1  => CALL 0x8d26684
08cdd618: 00 e5      mov	#0,r5
08cdd61a: 93 64      mov	r9,r4
08cdd61c: 83 65      mov	r8,r5
08cdd61e: 7c 75      add	#124,r5
08cdd620: 24 d1      mov.l	0x8cdd6b4,r1  ; =0x7796
08cdd622: 03 01      bsrf	r1  => CALL 0x8ce4dbc
08cdd624: 0f e6      mov	#15,r6
08cdd626: 08 20      tst	r0,r0
08cdd628: 36 8d      bt.s	0x8cdd698
08cdd62a: 00 e0      mov	#0,r0
08cdd62c: 93 64      mov	r9,r4
08cdd62e: 3a 91      mov.w	0x8cdd6a6,r1  ; =128 (0x80)
08cdd630: 83 65      mov	r8,r5
08cdd632: 1c 35      add	r1,r5
08cdd634: 20 d1      mov.l	0x8cdd6b8,r1  ; =0x77c6
08cdd636: 03 01      bsrf	r1  => CALL 0x8ce4e00

### FktID=0xc74  off=0x39c4  CVehicleDynamicConfig  vt=0x92379f4 (_ZTVN11CPxyVehicle21CVehicleDynamicConfigE)
  vslots: [0]=0x8ce91a4 [1]=0x8ce9158 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cdd5e8 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cdd5e8 (160 insns) --
08cdd5e8: 86 2f      mov.l	r8,@-r15
08cdd5ea: 96 2f      mov.l	r9,@-r15
08cdd5ec: c6 2f      mov.l	r12,@-r15
08cdd5ee: e6 2f      mov.l	r14,@-r15
08cdd5f0: 22 4f      sts.l	pr,@-r15
08cdd5f2: 2e c7      mova	0x8cdd6ac,r0
08cdd5f4: 2d dc      mov.l	0x8cdd6ac,r12	! 595ab8  ; =0x595ab8
08cdd5f6: 0c 3c      add	r0,r12
08cdd5f8: f3 6e      mov	r15,r14
08cdd5fa: 43 68      mov	r4,r8
08cdd5fc: 53 61      mov	r5,r1
08cdd5fe: 08 71      add	#8,r1
08cdd600: 10 61      mov.b	@r1,r1
08cdd602: 1c 60      extu.b	r1,r0
08cdd604: 0c 88      cmp/eq	#12,r0
08cdd606: 05 8d      bt.s	0x8cdd614
08cdd608: 53 69      mov	r5,r9
08cdd60a: 0f 88      cmp/eq	#15,r0
08cdd60c: 3c 89      bt	0x8cdd688
08cdd60e: 0b e5      mov	#11,r5
08cdd610: 3f a0      bra	0x8cdd692
08cdd612: 09 00      nop
08cdd614: 26 d1      mov.l	0x8cdd6b0,r1	! 4906a  ; =0x4906a
08cdd616: 03 01      bsrf	r1  => CALL 0x8d26684
08cdd618: 00 e5      mov	#0,r5
08cdd61a: 93 64      mov	r9,r4
08cdd61c: 83 65      mov	r8,r5
08cdd61e: 7c 75      add	#124,r5
08cdd620: 24 d1      mov.l	0x8cdd6b4,r1	! 7796  ; =0x7796
08cdd622: 03 01      bsrf	r1  => CALL 0x8ce4dbc
08cdd624: 0f e6      mov	#15,r6
08cdd626: 08 20      tst	r0,r0
08cdd628: 36 8d      bt.s	0x8cdd698
08cdd62a: 00 e0      mov	#0,r0
08cdd62c: 93 64      mov	r9,r4
08cdd62e: 3a 91      mov.w	0x8cdd6a6,r1	! 80  ; =128 (0x80)
08cdd630: 83 65      mov	r8,r5
08cdd632: 1c 35      add	r1,r5
08cdd634: 20 d1      mov.l	0x8cdd6b8,r1	! 77c6  ; =0x77c6
08cdd636: 03 01      bsrf	r1  => CALL 0x8ce4e00
08cdd638: 0f e6      mov	#15,r6
08cdd63a: 08 20      tst	r0,r0
08cdd63c: 2c 8d      bt.s	0x8cdd698
08cdd63e: 00 e0      mov	#0,r0
08cdd640: 93 64      mov	r9,r4
08cdd642: 31 91      mov.w	0x8cdd6a8,r1	! 84  ; =132 (0x84)
08cdd644: 83 65      mov	r8,r5
08cdd646: 1c 35      add	r1,r5
08cdd648: 1c d1      mov.l	0x8cdd6bc,r1	! 77f6  ; =0x77f6
08cdd64a: 03 01      bsrf	r1  => CALL 0x8ce4e44
08cdd64c: 0f e6      mov	#15,r6
08cdd64e: 08 20      tst	r0,r0
08cdd650: 22 8d      bt.s	0x8cdd698
08cdd652: 00 e0      mov	#0,r0
08cdd654: 93 64      mov	r9,r4
08cdd656: 28 91      mov.w	0x8cdd6aa,r1	! 88  ; =136 (0x88)
08cdd658: 83 65      mov	r8,r5
08cdd65a: 1c 35      add	r1,r5
08cdd65c: 18 d1      mov.l	0x8cdd6c0,r1	! 7826  ; =0x7826
08cdd65e: 03 01      bsrf	r1  => CALL 0x8ce4e88
08cdd660: 0f e6      mov	#15,r6
08cdd662: 08 20      tst	r0,r0
08cdd664: 18 8d      bt.s	0x8cdd698
08cdd666: 00 e0      mov	#0,r0
08cdd668: 83 64      mov	r8,r4
08cdd66a: 16 d1      mov.l	0x8cdd6c4,r1	! 49014  ; =0x49014
08cdd66c: 03 01      bsrf	r1  => CALL 0x8d26684
08cdd66e: 01 e5      mov	#1,r5
08cdd670: 83 64      mov	r8,r4
08cdd672: 50 74      add	#80,r4
08cdd674: 14 d1      mov.l	0x8cdd6c8,r1	! ffe811b2  ; =0xffe811b2
08cdd676: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cdd678: 83 65      mov	r8,r5
08cdd67a: 83 64      mov	r8,r4
08cdd67c: 70 74      add	#112,r4
08cdd67e: 13 d1      mov.l	0x8cdd6cc,r1	! ffe811a8  ; =0xffe811a8
08cdd680: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cdd682: 83 65      mov	r8,r5
08cdd684: 08 a0      bra	0x8cdd698
08cdd686: 01 e0      mov	#1,r0
08cdd688: 11 d1      mov.l	0x8cdd6d0,r1	! 4984e  ; =0x4984e
08cdd68a: 03 01      bsrf	r1  => CALL 0x8d26edc
08cdd68c: 09 00      nop
08cdd68e: 03 a0      bra	0x8cdd698
08cdd690: 09 00      nop
08cdd692: 10 d1      mov.l	0x8cdd6d4,r1	! 485d0  ; =0x485d0
08cdd694: 03 01      bsrf	r1  => CALL 0x8d25c68
08cdd696: 00 e6      mov	#0,r6
08cdd698: e3 6f      mov	r14,r15
08cdd69a: 26 4f      lds.l	@r15+,pr
08cdd69c: f6 6e      mov.l	@r15+,r14
08cdd69e: f6 6c      mov.l	@r15+,r12
08cdd6a0: f6 69      mov.l	@r15+,r9
08cdd6a2: 0b 00      rts
08cdd6a4: f6 68      mov.l	@r15+,r8
08cdd6a6: 80 00      .word 0x0080
08cdd6a8: 84 00      mov.b	r8,@(r0,r0)
08cdd6aa: 88 00      .word 0x0088
08cdd6ac: b8 5a      mov.l	@(32,r11),r10
08cdd6ae: 59 00      .word 0x0059
08cdd6b0: 6a 90      mov.w	0x8cdd788,r0  ; =28403 (0x6ef3)
08cdd6b2: 04 00      mov.b	r0,@(r0,r0)
08cdd6b4: 96 77      add	#-106,r7
08cdd6b6: 00 00      .word 0x0000
08cdd6b8: c6 77      add	#-58,r7
08cdd6ba: 00 00      .word 0x0000
08cdd6bc: f6 77      add	#-10,r7
08cdd6be: 00 00      .word 0x0000
08cdd6c0: 26 78      add	#38,r8
08cdd6c2: 00 00      .word 0x0000
08cdd6c4: 14 90      mov.w	0x8cdd6f0,r0	! 6953  ; =26963 (0x6953)
08cdd6c6: 04 00      mov.b	r0,@(r0,r0)
08cdd6c8: b2 11      mov.l	r11,@(8,r1)
08cdd6ca: e8 ff      fmov	@r14,fr15
08cdd6cc: a8 11      mov.l	r10,@(32,r1)
08cdd6ce: e8 ff      fmov	@r14,fr15
08cdd6d0: 4e 98      mov.w	0x8cdd770,r8  ; =-28530 (0x908e)
08cdd6d2: 04 00      mov.b	r0,@(r0,r0)
08cdd6d4: d0 85      mov.w	@(0,r13),r0
08cdd6d6: 04 00      mov.b	r0,@(r0,r0)
08cdd6d8: 86 2f      mov.l	r8,@-r15
08cdd6da: 96 2f      mov.l	r9,@-r15
08cdd6dc: c6 2f      mov.l	r12,@-r15
08cdd6de: e6 2f      mov.l	r14,@-r15
08cdd6e0: 22 4f      sts.l	pr,@-r15
08cdd6e2: 0e c7      mova	0x8cdd71c,r0
08cdd6e4: 0d dc      mov.l	0x8cdd71c,r12	! 595a48  ; =0x595a48
08cdd6e6: 0c 3c      add	r0,r12
08cdd6e8: f3 6e      mov	r15,r14
08cdd6ea: 43 68      mov	r4,r8
08cdd6ec: 0c d1      mov.l	0x8cdd720,r1	! 490de  ; =0x490de
08cdd6ee: 03 01      bsrf	r1  => CALL 0x8d267d0
08cdd6f0: 53 69      mov	r5,r9
08cdd6f2: 08 20      tst	r0,r0
08cdd6f4: 07 8f      bf.s	0x8cdd706
08cdd6f6: 83 61      mov	r8,r1
08cdd6f8: 83 64      mov	r8,r4
08cdd6fa: 02 e5      mov	#2,r5
08cdd6fc: 09 d1      mov.l	0x8cdd724,r1	! 48566  ; =0x48566
08cdd6fe: 03 01      bsrf	r1  => CALL 0x8d25c68
08cdd700: 00 e6      mov	#0,r6
08cdd702: 04 a0      bra	0x8cdd70e
08cdd704: 09 00      nop
08cdd706: 7c 71      add	#124,r1
08cdd708: 10 61      mov.b	@r1,r1
08cdd70a: 10 29      mov.b	r1,@r9
08cdd70c: 01 e0      mov	#1,r0
08cdd70e: e3 6f      mov	r14,r15
08cdd710: 26 4f      lds.l	@r15+,pr
08cdd712: f6 6e      mov.l	@r15+,r14
08cdd714: f6 6c      mov.l	@r15+,r12
08cdd716: f6 69      mov.l	@r15+,r9
08cdd718: 0b 00      rts
08cdd71a: f6 68      mov.l	@r15+,r8
08cdd71c: 48 5a      mov.l	@(32,r4),r10
08cdd71e: 59 00      .word 0x0059
08cdd720: de 90      mov.w	0x8cdd8e0,r0  ; =-24572 (0xa004)
08cdd722: 04 00      mov.b	r0,@(r0,r0)
08cdd724: 66 85      mov.w	@(12,r6),r0
08cdd726: 04 00      mov.b	r0,@(r0,r0)

### FktID=0xc7a  off=0x3b68  CVehicleDynamicEngineScaling  vt=0x9237928 (_ZTVN11CPxyVehicle28CVehicleDynamicEngineScalingE)
  vslots: [0]=0x8ce9354 [1]=0x8ce9308 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cddf28 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cddf28 (160 insns) --
08cddf28: 86 2f      mov.l	r8,@-r15
08cddf2a: 96 2f      mov.l	r9,@-r15
08cddf2c: a6 2f      mov.l	r10,@-r15
08cddf2e: c6 2f      mov.l	r12,@-r15
08cddf30: e6 2f      mov.l	r14,@-r15
08cddf32: 22 4f      sts.l	pr,@-r15
08cddf34: 3a c7      mova	0x8cde020,r0
08cddf36: 3a dc      mov.l	0x8cde020,r12	! 595144  ; =0x595144
08cddf38: 0c 3c      add	r0,r12
08cddf3a: f3 6e      mov	r15,r14
08cddf3c: 43 69      mov	r4,r9
08cddf3e: 53 61      mov	r5,r1
08cddf40: 08 71      add	#8,r1
08cddf42: 10 61      mov.b	@r1,r1
08cddf44: 1c 60      extu.b	r1,r0
08cddf46: 0c 88      cmp/eq	#12,r0
08cddf48: 05 8d      bt.s	0x8cddf56
08cddf4a: 53 68      mov	r5,r8
08cddf4c: 0f 88      cmp/eq	#15,r0
08cddf4e: 50 89      bt	0x8cddff2
08cddf50: 0b e5      mov	#11,r5
08cddf52: 53 a0      bra	0x8cddffc
08cddf54: 09 00      nop
08cddf56: 33 d1      mov.l	0x8cde024,r1	! 48728  ; =0x48728
08cddf58: 03 01      bsrf	r1  => CALL 0x8d26684
08cddf5a: 00 e5      mov	#0,r5
08cddf5c: 83 64      mov	r8,r4
08cddf5e: 93 65      mov	r9,r5
08cddf60: 7c 75      add	#124,r5
08cddf62: 31 d1      mov.l	0x8cde028,r1	! 7084  ; =0x7084
08cddf64: 03 01      bsrf	r1  => CALL 0x8ce4fec
08cddf66: 0f e6      mov	#15,r6
08cddf68: 08 20      tst	r0,r0
08cddf6a: 31 8d      bt.s	0x8cddfd0
08cddf6c: 83 64      mov	r8,r4
08cddf6e: 50 91      mov.w	0x8cde012,r1	! 80  ; =128 (0x80)
08cddf70: 93 65      mov	r9,r5
08cddf72: 1c 35      add	r1,r5
08cddf74: 2d d1      mov.l	0x8cde02c,r1	! 7072  ; =0x7072
08cddf76: 03 01      bsrf	r1  => CALL 0x8ce4fec
08cddf78: 0f e6      mov	#15,r6
08cddf7a: 08 20      tst	r0,r0
08cddf7c: 28 8d      bt.s	0x8cddfd0
08cddf7e: 83 64      mov	r8,r4
08cddf80: 48 9a      mov.w	0x8cde014,r10	! ff  ; =255 (0xff)
08cddf82: 48 91      mov.w	0x8cde016,r1	! 84  ; =132 (0x84)
08cddf84: 93 65      mov	r9,r5
08cddf86: 1c 35      add	r1,r5
08cddf88: 29 d1      mov.l	0x8cde030,r1	! 5e3a  ; =0x5e3a
08cddf8a: 03 01      bsrf	r1  => CALL 0x8ce3dc8
08cddf8c: a3 66      mov	r10,r6
08cddf8e: 08 20      tst	r0,r0
08cddf90: 1e 8d      bt.s	0x8cddfd0
08cddf92: 83 64      mov	r8,r4
08cddf94: 40 91      mov.w	0x8cde018,r1	! 88  ; =136 (0x88)
08cddf96: 93 65      mov	r9,r5
08cddf98: 1c 35      add	r1,r5
08cddf9a: 26 d1      mov.l	0x8cde034,r1	! 5e28  ; =0x5e28
08cddf9c: 03 01      bsrf	r1  => CALL 0x8ce3dc8
08cddf9e: a3 66      mov	r10,r6
08cddfa0: 08 20      tst	r0,r0
08cddfa2: 15 8d      bt.s	0x8cddfd0
08cddfa4: 83 64      mov	r8,r4
08cddfa6: 24 da      mov.l	0x8cde038,r10	! ffff  ; =0xffff
08cddfa8: 37 91      mov.w	0x8cde01a,r1	! 8c  ; =140 (0x8c)
08cddfaa: 93 65      mov	r9,r5
08cddfac: 1c 35      add	r1,r5
08cddfae: 00 e6      mov	#0,r6
08cddfb0: 22 d1      mov.l	0x8cde03c,r1	! 4cd42  ; =0x4cd42
08cddfb2: 03 01      bsrf	r1  => CALL 0x8d2acf8
08cddfb4: a3 67      mov	r10,r7
08cddfb6: 08 20      tst	r0,r0
08cddfb8: 0a 8d      bt.s	0x8cddfd0
08cddfba: 83 64      mov	r8,r4
08cddfbc: 2e 91      mov.w	0x8cde01c,r1	! 8e  ; =142 (0x8e)
08cddfbe: 93 65      mov	r9,r5
08cddfc0: 1c 35      add	r1,r5
08cddfc2: 00 e6      mov	#0,r6
08cddfc4: 1e d1      mov.l	0x8cde040,r1	! 4cd2e  ; =0x4cd2e
08cddfc6: 03 01      bsrf	r1  => CALL 0x8d2acf8
08cddfc8: a3 67      mov	r10,r7
08cddfca: 08 20      tst	r0,r0
08cddfcc: 02 8f      bf.s	0x8cddfd4
08cddfce: 93 64      mov	r9,r4
08cddfd0: 17 a0      bra	0x8cde002
08cddfd2: 00 e0      mov	#0,r0
08cddfd4: 1b d1      mov.l	0x8cde044,r1	! 486aa  ; =0x486aa
08cddfd6: 03 01      bsrf	r1  => CALL 0x8d26684
08cddfd8: 01 e5      mov	#1,r5
08cddfda: 93 64      mov	r9,r4
08cddfdc: 50 74      add	#80,r4
08cddfde: 1a d1      mov.l	0x8cde048,r1	! ffe80848  ; =0xffe80848
08cddfe0: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cddfe2: 93 65      mov	r9,r5
08cddfe4: 93 64      mov	r9,r4
08cddfe6: 70 74      add	#112,r4
08cddfe8: 18 d1      mov.l	0x8cde04c,r1	! ffe8083e  ; =0xffe8083e
08cddfea: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cddfec: 93 65      mov	r9,r5
08cddfee: 08 a0      bra	0x8cde002
08cddff0: 01 e0      mov	#1,r0
08cddff2: 17 d1      mov.l	0x8cde050,r1	! 48ee4  ; =0x48ee4
08cddff4: 03 01      bsrf	r1  => CALL 0x8d26edc
08cddff6: 09 00      nop
08cddff8: 03 a0      bra	0x8cde002
08cddffa: 09 00      nop
08cddffc: 15 d1      mov.l	0x8cde054,r1	! 47c66  ; =0x47c66
08cddffe: 03 01      bsrf	r1  => CALL 0x8d25c68
08cde000: 00 e6      mov	#0,r6
08cde002: e3 6f      mov	r14,r15
08cde004: 26 4f      lds.l	@r15+,pr
08cde006: f6 6e      mov.l	@r15+,r14
08cde008: f6 6c      mov.l	@r15+,r12
08cde00a: f6 6a      mov.l	@r15+,r10
08cde00c: f6 69      mov.l	@r15+,r9
08cde00e: 0b 00      rts
08cde010: f6 68      mov.l	@r15+,r8
08cde012: 80 00      .word 0x0080
08cde014: ff 00      mac.l	@r15+,@r0+
08cde016: 84 00      mov.b	r8,@(r0,r0)
08cde018: 88 00      .word 0x0088
08cde01a: 8c 00      mov.b	@(r0,r8),r0
08cde01c: 8e 00      mov.l	@(r0,r8),r0
08cde01e: 09 00      nop
08cde020: 44 51      mov.l	@(16,r4),r1
08cde022: 59 00      .word 0x0059
08cde024: 28 87      .word 0x8728
08cde026: 04 00      mov.b	r0,@(r0,r0)
08cde028: 84 70      add	#-124,r0
08cde02a: 00 00      .word 0x0000
08cde02c: 72 70      add	#114,r0
08cde02e: 00 00      .word 0x0000
08cde030: 3a 5e      mov.l	@(40,r3),r14
08cde032: 00 00      .word 0x0000
08cde034: 28 5e      mov.l	@(32,r2),r14
08cde036: 00 00      .word 0x0000
08cde038: ff ff      .word 0xffff
08cde03a: 00 00      .word 0x0000
08cde03c: 42 cd      and.b	#66,@(r0,gbr)
08cde03e: 04 00      mov.b	r0,@(r0,r0)
08cde040: 2e cd      and.b	#46,@(r0,gbr)
08cde042: 04 00      mov.b	r0,@(r0,r0)
08cde044: aa 86      .word 0x86aa
08cde046: 04 00      mov.b	r0,@(r0,r0)
08cde048: 48 08      .word 0x0848
08cde04a: e8 ff      fmov	@r14,fr15
08cde04c: 3e 08      mov.l	@(r0,r3),r8
08cde04e: e8 ff      fmov	@r14,fr15
08cde050: e4 8e      .word 0x8ee4
08cde052: 04 00      mov.b	r0,@(r0,r0)
08cde054: 66 7c      add	#102,r12
08cde056: 04 00      mov.b	r0,@(r0,r0)
08cde058: 86 2f      mov.l	r8,@-r15
08cde05a: 96 2f      mov.l	r9,@-r15
08cde05c: c6 2f      mov.l	r12,@-r15
08cde05e: e6 2f      mov.l	r14,@-r15
08cde060: 22 4f      sts.l	pr,@-r15
08cde062: 0e c7      mova	0x8cde09c,r0
08cde064: 0d dc      mov.l	0x8cde09c,r12  ; =0x5950c8
08cde066: 0c 3c      add	r0,r12

### FktID=0xc7b  off=0x3bf8  CVehicleDynamicEngine  vt=0x92378e4 (_ZTVN11CPxyVehicle21CVehicleDynamicEngineE)
  vslots: [0]=0x8ce93e4 [1]=0x8ce9398 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cde0f8 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cde0f8 (160 insns) --
08cde0f8: 86 2f      mov.l	r8,@-r15
08cde0fa: 96 2f      mov.l	r9,@-r15
08cde0fc: c6 2f      mov.l	r12,@-r15
08cde0fe: e6 2f      mov.l	r14,@-r15
08cde100: 22 4f      sts.l	pr,@-r15
08cde102: 21 c7      mova	0x8cde188,r0
08cde104: 20 dc      mov.l	0x8cde188,r12	! 594fdc  ; =0x594fdc
08cde106: 0c 3c      add	r0,r12
08cde108: f3 6e      mov	r15,r14
08cde10a: 43 69      mov	r4,r9
08cde10c: 53 61      mov	r5,r1
08cde10e: 08 71      add	#8,r1
08cde110: 10 61      mov.b	@r1,r1
08cde112: 1c 60      extu.b	r1,r0
08cde114: 0c 88      cmp/eq	#12,r0
08cde116: 05 8d      bt.s	0x8cde124
08cde118: 53 68      mov	r5,r8
08cde11a: 0f 88      cmp/eq	#15,r0
08cde11c: 25 89      bt	0x8cde16a
08cde11e: 0b e5      mov	#11,r5
08cde120: 28 a0      bra	0x8cde174
08cde122: 09 00      nop
08cde124: 19 d1      mov.l	0x8cde18c,r1	! 4855a  ; =0x4855a
08cde126: 03 01      bsrf	r1  => CALL 0x8d26684
08cde128: 00 e5      mov	#0,r5
08cde12a: 83 64      mov	r8,r4
08cde12c: 93 65      mov	r9,r5
08cde12e: 18 d1      mov.l	0x8cde190,r1	! 4c9dc  ; =0x4c9dc
08cde130: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cde132: 7c 75      add	#124,r5
08cde134: 08 20      tst	r0,r0
08cde136: 20 8d      bt.s	0x8cde17a
08cde138: 00 e0      mov	#0,r0
08cde13a: 83 64      mov	r8,r4
08cde13c: 93 65      mov	r9,r5
08cde13e: 15 d1      mov.l	0x8cde194,r1	! 4c9cc  ; =0x4c9cc
08cde140: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cde142: 7d 75      add	#125,r5
08cde144: 08 20      tst	r0,r0
08cde146: 18 8d      bt.s	0x8cde17a
08cde148: 00 e0      mov	#0,r0
08cde14a: 93 64      mov	r9,r4
08cde14c: 12 d1      mov.l	0x8cde198,r1	! 48532  ; =0x48532
08cde14e: 03 01      bsrf	r1  => CALL 0x8d26684
08cde150: 01 e5      mov	#1,r5
08cde152: 93 64      mov	r9,r4
08cde154: 50 74      add	#80,r4
08cde156: 11 d1      mov.l	0x8cde19c,r1	! ffe806d0  ; =0xffe806d0
08cde158: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cde15a: 93 65      mov	r9,r5
08cde15c: 93 64      mov	r9,r4
08cde15e: 70 74      add	#112,r4
08cde160: 0f d1      mov.l	0x8cde1a0,r1	! ffe806c6  ; =0xffe806c6
08cde162: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cde164: 93 65      mov	r9,r5
08cde166: 08 a0      bra	0x8cde17a
08cde168: 01 e0      mov	#1,r0
08cde16a: 0e d1      mov.l	0x8cde1a4,r1	! 48d6c  ; =0x48d6c
08cde16c: 03 01      bsrf	r1  => CALL 0x8d26edc
08cde16e: 09 00      nop
08cde170: 03 a0      bra	0x8cde17a
08cde172: 09 00      nop
08cde174: 0c d1      mov.l	0x8cde1a8,r1	! 47aee  ; =0x47aee
08cde176: 03 01      bsrf	r1  => CALL 0x8d25c68
08cde178: 00 e6      mov	#0,r6
08cde17a: e3 6f      mov	r14,r15
08cde17c: 26 4f      lds.l	@r15+,pr
08cde17e: f6 6e      mov.l	@r15+,r14
08cde180: f6 6c      mov.l	@r15+,r12
08cde182: f6 69      mov.l	@r15+,r9
08cde184: 0b 00      rts
08cde186: f6 68      mov.l	@r15+,r8
08cde188: dc 4f      shad	r13,r15
08cde18a: 59 00      .word 0x0059
08cde18c: 5a 85      mov.w	@(20,r5),r0
08cde18e: 04 00      mov.b	r0,@(r0,r0)
08cde190: dc c9      and	#220,r0
08cde192: 04 00      mov.b	r0,@(r0,r0)
08cde194: cc c9      and	#204,r0
08cde196: 04 00      mov.b	r0,@(r0,r0)
08cde198: 32 85      mov.w	@(4,r3),r0
08cde19a: 04 00      mov.b	r0,@(r0,r0)
08cde19c: d0 06      .word 0x06d0
08cde19e: e8 ff      fmov	@r14,fr15
08cde1a0: c6 06      mov.l	r12,@(r0,r6)
08cde1a2: e8 ff      fmov	@r14,fr15
08cde1a4: 6c 8d      bt.s	0x8cde280
08cde1a6: 04 00      mov.b	r0,@(r0,r0)
08cde1a8: ee 7a      add	#-18,r10
08cde1aa: 04 00      mov.b	r0,@(r0,r0)
08cde1ac: 86 2f      mov.l	r8,@-r15
08cde1ae: 96 2f      mov.l	r9,@-r15
08cde1b0: c6 2f      mov.l	r12,@-r15
08cde1b2: e6 2f      mov.l	r14,@-r15
08cde1b4: 22 4f      sts.l	pr,@-r15
08cde1b6: 0e c7      mova	0x8cde1f0,r0
08cde1b8: 0d dc      mov.l	0x8cde1f0,r12	! 594f74  ; =0x594f74
08cde1ba: 0c 3c      add	r0,r12
08cde1bc: f3 6e      mov	r15,r14
08cde1be: 43 68      mov	r4,r8
08cde1c0: 0c d1      mov.l	0x8cde1f4,r1	! 4860a  ; =0x4860a
08cde1c2: 03 01      bsrf	r1  => CALL 0x8d267d0
08cde1c4: 53 69      mov	r5,r9
08cde1c6: 08 20      tst	r0,r0
08cde1c8: 07 8f      bf.s	0x8cde1da
08cde1ca: 83 61      mov	r8,r1
08cde1cc: 83 64      mov	r8,r4
08cde1ce: 02 e5      mov	#2,r5
08cde1d0: 09 d1      mov.l	0x8cde1f8,r1	! 47a92  ; =0x47a92
08cde1d2: 03 01      bsrf	r1  => CALL 0x8d25c68
08cde1d4: 00 e6      mov	#0,r6
08cde1d6: 04 a0      bra	0x8cde1e2
08cde1d8: 09 00      nop
08cde1da: 40 71      add	#64,r1
08cde1dc: 1f 51      mov.l	@(60,r1),r1
08cde1de: 12 29      mov.l	r1,@r9
08cde1e0: 01 e0      mov	#1,r0
08cde1e2: e3 6f      mov	r14,r15
08cde1e4: 26 4f      lds.l	@r15+,pr
08cde1e6: f6 6e      mov.l	@r15+,r14
08cde1e8: f6 6c      mov.l	@r15+,r12
08cde1ea: f6 69      mov.l	@r15+,r9
08cde1ec: 0b 00      rts
08cde1ee: f6 68      mov.l	@r15+,r8
08cde1f0: 74 4f      .word 0x4f74
08cde1f2: 59 00      .word 0x0059
08cde1f4: 0a 86      .word 0x860a
08cde1f6: 04 00      mov.b	r0,@(r0,r0)
08cde1f8: 92 7a      add	#-110,r10
08cde1fa: 04 00      mov.b	r0,@(r0,r0)
08cde1fc: 86 2f      mov.l	r8,@-r15
08cde1fe: c6 2f      mov.l	r12,@-r15
08cde200: e6 2f      mov.l	r14,@-r15
08cde202: cb ff      fmov	fr12,@-r15
08cde204: 22 4f      sts.l	pr,@-r15
08cde206: 14 c7      mova	0x8cde258,r0
08cde208: 13 dc      mov.l	0x8cde258,r12  ; =0x594f0c
08cde20a: 0c 3c      add	r0,r12
08cde20c: d8 7f      add	#-40,r15
08cde20e: f3 6e      mov	r15,r14
08cde210: 43 68      mov	r4,r8
08cde212: e3 64      mov	r14,r4
08cde214: 11 d1      mov.l	0x8cde25c,r1  ; =0x4d016
08cde216: 03 01      bsrf	r1  => CALL 0x8d2b230
08cde218: ff e5      mov	#-1,r5
08cde21a: 83 64      mov	r8,r4
08cde21c: e3 65      mov	r14,r5
08cde21e: 10 d1      mov.l	0x8cde260,r1  ; =0x48ab0
08cde220: 03 01      bsrf	r1  => CALL 0x8d26cd4
08cde222: 01 e6      mov	#1,r6
08cde224: 08 20      tst	r0,r0
08cde226: 04 8b      bf	0x8cde232
08cde228: 0e d1      mov.l	0x8cde264,r1  ; =0xff530d06
08cde22a: 03 01      bsrf	r1  => CALL 0x820ef34
08cde22c: e3 64      mov	r14,r4
08cde22e: 0b a0      bra	0x8cde248
08cde230: 00 e0      mov	#0,r0
08cde232: 83 64      mov	r8,r4
08cde234: 0c d1      mov.l	0x8cde268,r1  ; =0x48b82
08cde236: 03 01      bsrf	r1  => CALL 0x8d26dbc

### FktID=0xc77  off=0x3cf8  CWheelTorque  vt=0x923785c (_ZTVN11CPxyVehicle12CWheelTorqueE)
  vslots: [0]=0x8ce9504 [1]=0x8ce94b8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8cde4a4 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8cde4a4 (160 insns) --
08cde4a4: 86 2f      mov.l	r8,@-r15
08cde4a6: 96 2f      mov.l	r9,@-r15
08cde4a8: c6 2f      mov.l	r12,@-r15
08cde4aa: e6 2f      mov.l	r14,@-r15
08cde4ac: 22 4f      sts.l	pr,@-r15
08cde4ae: 32 c7      mova	0x8cde578,r0
08cde4b0: 31 dc      mov.l	0x8cde578,r12	! 594bec  ; =0x594bec
08cde4b2: 0c 3c      add	r0,r12
08cde4b4: f3 6e      mov	r15,r14
08cde4b6: 43 69      mov	r4,r9
08cde4b8: 53 61      mov	r5,r1
08cde4ba: 08 71      add	#8,r1
08cde4bc: 10 61      mov.b	@r1,r1
08cde4be: 1c 60      extu.b	r1,r0
08cde4c0: 0c 88      cmp/eq	#12,r0
08cde4c2: 05 8d      bt.s	0x8cde4d0
08cde4c4: 53 68      mov	r5,r8
08cde4c6: 0f 88      cmp/eq	#15,r0
08cde4c8: 42 89      bt	0x8cde550
08cde4ca: 0b e5      mov	#11,r5
08cde4cc: 45 a0      bra	0x8cde55a
08cde4ce: 09 00      nop
08cde4d0: 2a d1      mov.l	0x8cde57c,r1	! 481ae  ; =0x481ae
08cde4d2: 03 01      bsrf	r1  => CALL 0x8d26684
08cde4d4: 00 e5      mov	#0,r5
08cde4d6: 83 64      mov	r8,r4
08cde4d8: 93 65      mov	r9,r5
08cde4da: 7c 75      add	#124,r5
08cde4dc: 28 d1      mov.l	0x8cde580,r1	! 6b92  ; =0x6b92
08cde4de: 03 01      bsrf	r1  => CALL 0x8ce5074
08cde4e0: 0f e6      mov	#15,r6
08cde4e2: 08 20      tst	r0,r0
08cde4e4: 3c 8d      bt.s	0x8cde560
08cde4e6: 00 e0      mov	#0,r0
08cde4e8: 41 91      mov.w	0x8cde56e,r1	! 80  ; =128 (0x80)
08cde4ea: 93 65      mov	r9,r5
08cde4ec: 1c 35      add	r1,r5
08cde4ee: 25 d1      mov.l	0x8cde584,r1	! 4c61c  ; =0x4c61c
08cde4f0: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cde4f2: 83 64      mov	r8,r4
08cde4f4: 08 20      tst	r0,r0
08cde4f6: 33 8d      bt.s	0x8cde560
08cde4f8: 00 e0      mov	#0,r0
08cde4fa: 39 91      mov.w	0x8cde570,r1	! 81  ; =129 (0x81)
08cde4fc: 93 65      mov	r9,r5
08cde4fe: 1c 35      add	r1,r5
08cde500: 21 d1      mov.l	0x8cde588,r1	! 4c60a  ; =0x4c60a
08cde502: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cde504: 83 64      mov	r8,r4
08cde506: 08 20      tst	r0,r0
08cde508: 2a 8d      bt.s	0x8cde560
08cde50a: 00 e0      mov	#0,r0
08cde50c: 31 91      mov.w	0x8cde572,r1	! 82  ; =130 (0x82)
08cde50e: 93 65      mov	r9,r5
08cde510: 1c 35      add	r1,r5
08cde512: 1e d1      mov.l	0x8cde58c,r1	! 4c5f8  ; =0x4c5f8
08cde514: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cde516: 83 64      mov	r8,r4
08cde518: 08 20      tst	r0,r0
08cde51a: 21 8d      bt.s	0x8cde560
08cde51c: 00 e0      mov	#0,r0
08cde51e: 29 91      mov.w	0x8cde574,r1	! 83  ; =131 (0x83)
08cde520: 93 65      mov	r9,r5
08cde522: 1c 35      add	r1,r5
08cde524: 1a d1      mov.l	0x8cde590,r1	! 4c5e6  ; =0x4c5e6
08cde526: 03 01      bsrf	r1  => CALL 0x8d2ab10
08cde528: 83 64      mov	r8,r4
08cde52a: 08 20      tst	r0,r0
08cde52c: 18 8d      bt.s	0x8cde560
08cde52e: 00 e0      mov	#0,r0
08cde530: 93 64      mov	r9,r4
08cde532: 18 d1      mov.l	0x8cde594,r1	! 4814c  ; =0x4814c
08cde534: 03 01      bsrf	r1  => CALL 0x8d26684
08cde536: 01 e5      mov	#1,r5
08cde538: 93 64      mov	r9,r4
08cde53a: 50 74      add	#80,r4
08cde53c: 16 d1      mov.l	0x8cde598,r1	! ffe802ea  ; =0xffe802ea
08cde53e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cde540: 93 65      mov	r9,r5
08cde542: 93 64      mov	r9,r4
08cde544: 70 74      add	#112,r4
08cde546: 15 d1      mov.l	0x8cde59c,r1	! ffe802e0  ; =0xffe802e0
08cde548: 03 01      bsrf	r1  => CALL 0x8b5e82c
08cde54a: 93 65      mov	r9,r5
08cde54c: 08 a0      bra	0x8cde560
08cde54e: 01 e0      mov	#1,r0
08cde550: 13 d1      mov.l	0x8cde5a0,r1	! 48986  ; =0x48986
08cde552: 03 01      bsrf	r1  => CALL 0x8d26edc
08cde554: 09 00      nop
08cde556: 03 a0      bra	0x8cde560
08cde558: 09 00      nop
08cde55a: 12 d1      mov.l	0x8cde5a4,r1	! 47708  ; =0x47708
08cde55c: 03 01      bsrf	r1  => CALL 0x8d25c68
08cde55e: 00 e6      mov	#0,r6
08cde560: e3 6f      mov	r14,r15
08cde562: 26 4f      lds.l	@r15+,pr
08cde564: f6 6e      mov.l	@r15+,r14
08cde566: f6 6c      mov.l	@r15+,r12
08cde568: f6 69      mov.l	@r15+,r9
08cde56a: 0b 00      rts
08cde56c: f6 68      mov.l	@r15+,r8
08cde56e: 80 00      .word 0x0080
08cde570: 81 00      .word 0x0081
08cde572: 82 00      stc	r0_bank,r0
08cde574: 83 00      pref	@r0
08cde576: 09 00      nop
08cde578: ec 4b      shad	r14,r11
08cde57a: 59 00      .word 0x0059
08cde57c: ae 81      mov.w	r0,@(28,r10)
08cde57e: 04 00      mov.b	r0,@(r0,r0)
08cde580: 92 6b      mov.l	@r9,r11
08cde582: 00 00      .word 0x0000
08cde584: 1c c6      mov.l	@(112,gbr),r0
08cde586: 04 00      mov.b	r0,@(r0,r0)
08cde588: 0a c6      mov.l	@(40,gbr),r0
08cde58a: 04 00      mov.b	r0,@(r0,r0)
08cde58c: f8 c5      mov.w	@(496,gbr),r0
08cde58e: 04 00      mov.b	r0,@(r0,r0)
08cde590: e6 c5      mov.w	@(460,gbr),r0
08cde592: 04 00      mov.b	r0,@(r0,r0)
08cde594: 4c 81      mov.w	r0,@(24,r4)
08cde596: 04 00      mov.b	r0,@(r0,r0)
08cde598: ea 02      .word 0x02ea
08cde59a: e8 ff      fmov	@r14,fr15
08cde59c: e0 02      .word 0x02e0
08cde59e: e8 ff      fmov	@r14,fr15
08cde5a0: 86 89      bt	0x8cde4b0
08cde5a2: 04 00      mov.b	r0,@(r0,r0)
08cde5a4: 08 77      add	#8,r7
08cde5a6: 04 00      mov.b	r0,@(r0,r0)
08cde5a8: c6 2f      mov.l	r12,@-r15
08cde5aa: e6 2f      mov.l	r14,@-r15
08cde5ac: 22 4f      sts.l	pr,@-r15
08cde5ae: 10 c7      mova	0x8cde5f0,r0
08cde5b0: 0f dc      mov.l	0x8cde5f0,r12  ; =0x594b74
08cde5b2: 0c 3c      add	r0,r12
08cde5b4: 53 61      mov	r5,r1
08cde5b6: 08 71      add	#8,r1
08cde5b8: 10 61      mov.b	@r1,r1
08cde5ba: 1c 60      extu.b	r1,r0
08cde5bc: 0e 88      cmp/eq	#14,r0
08cde5be: 05 8d      bt.s	0x8cde5cc
08cde5c0: f3 6e      mov	r15,r14
08cde5c2: 0f 88      cmp/eq	#15,r0
08cde5c4: 07 89      bt	0x8cde5d6
08cde5c6: 0b e5      mov	#11,r5
08cde5c8: 0a a0      bra	0x8cde5e0
08cde5ca: 09 00      nop
08cde5cc: 09 d1      mov.l	0x8cde5f4,r1  ; =0x4890a
08cde5ce: 03 01      bsrf	r1  => CALL 0x8d26edc
08cde5d0: 09 00      nop
08cde5d2: 08 a0      bra	0x8cde5e6
08cde5d4: 09 00      nop
08cde5d6: 08 d1      mov.l	0x8cde5f8,r1  ; =0x48900
08cde5d8: 03 01      bsrf	r1  => CALL 0x8d26edc
08cde5da: 09 00      nop
08cde5dc: 03 a0      bra	0x8cde5e6
08cde5de: 09 00      nop
08cde5e0: 06 d1      mov.l	0x8cde5fc,r1  ; =0x47682
08cde5e2: 03 01      bsrf	r1  => CALL 0x8d25c68

### FktID=0xcb8  off=0x487c  CEngineTemperature  vt=0x9237240 (_ZTVN11CPxyVehicle18CEngineTemperatureE)
  vslots: [0]=0x8cea154 [1]=0x8cea108 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce0328 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce0328 (160 insns) --
08ce0328: 86 2f      mov.l	r8,@-r15
08ce032a: 96 2f      mov.l	r9,@-r15
08ce032c: c6 2f      mov.l	r12,@-r15
08ce032e: e6 2f      mov.l	r14,@-r15
08ce0330: 22 4f      sts.l	pr,@-r15
08ce0332: 21 c7      mova	0x8ce03b8,r0
08ce0334: 20 dc      mov.l	0x8ce03b8,r12	! 592dac  ; =0x592dac
08ce0336: 0c 3c      add	r0,r12
08ce0338: f3 6e      mov	r15,r14
08ce033a: 43 69      mov	r4,r9
08ce033c: 53 61      mov	r5,r1
08ce033e: 08 71      add	#8,r1
08ce0340: 10 61      mov.b	@r1,r1
08ce0342: 1c 60      extu.b	r1,r0
08ce0344: 0c 88      cmp/eq	#12,r0
08ce0346: 05 8d      bt.s	0x8ce0354
08ce0348: 53 68      mov	r5,r8
08ce034a: 0f 88      cmp/eq	#15,r0
08ce034c: 25 89      bt	0x8ce039a
08ce034e: 0b e5      mov	#11,r5
08ce0350: 28 a0      bra	0x8ce03a4
08ce0352: 09 00      nop
08ce0354: 19 d1      mov.l	0x8ce03bc,r1	! 4632a  ; =0x4632a
08ce0356: 03 01      bsrf	r1  => CALL 0x8d26684
08ce0358: 00 e5      mov	#0,r5
08ce035a: 83 64      mov	r8,r4
08ce035c: 93 65      mov	r9,r5
08ce035e: 18 d1      mov.l	0x8ce03c0,r1	! 4a7ac  ; =0x4a7ac
08ce0360: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce0362: 7c 75      add	#124,r5
08ce0364: 08 20      tst	r0,r0
08ce0366: 20 8d      bt.s	0x8ce03aa
08ce0368: 00 e0      mov	#0,r0
08ce036a: 83 64      mov	r8,r4
08ce036c: 93 65      mov	r9,r5
08ce036e: 15 d1      mov.l	0x8ce03c4,r1	! 4a79c  ; =0x4a79c
08ce0370: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce0372: 7d 75      add	#125,r5
08ce0374: 08 20      tst	r0,r0
08ce0376: 18 8d      bt.s	0x8ce03aa
08ce0378: 00 e0      mov	#0,r0
08ce037a: 93 64      mov	r9,r4
08ce037c: 12 d1      mov.l	0x8ce03c8,r1	! 46302  ; =0x46302
08ce037e: 03 01      bsrf	r1  => CALL 0x8d26684
08ce0380: 01 e5      mov	#1,r5
08ce0382: 93 64      mov	r9,r4
08ce0384: 50 74      add	#80,r4
08ce0386: 11 d1      mov.l	0x8ce03cc,r1	! ffe7e4a0  ; =0xffe7e4a0
08ce0388: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce038a: 93 65      mov	r9,r5
08ce038c: 93 64      mov	r9,r4
08ce038e: 70 74      add	#112,r4
08ce0390: 0f d1      mov.l	0x8ce03d0,r1	! ffe7e496  ; =0xffe7e496
08ce0392: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce0394: 93 65      mov	r9,r5
08ce0396: 08 a0      bra	0x8ce03aa
08ce0398: 01 e0      mov	#1,r0
08ce039a: 0e d1      mov.l	0x8ce03d4,r1	! 46b3c  ; =0x46b3c
08ce039c: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce039e: 09 00      nop
08ce03a0: 03 a0      bra	0x8ce03aa
08ce03a2: 09 00      nop
08ce03a4: 0c d1      mov.l	0x8ce03d8,r1	! 458be  ; =0x458be
08ce03a6: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce03a8: 00 e6      mov	#0,r6
08ce03aa: e3 6f      mov	r14,r15
08ce03ac: 26 4f      lds.l	@r15+,pr
08ce03ae: f6 6e      mov.l	@r15+,r14
08ce03b0: f6 6c      mov.l	@r15+,r12
08ce03b2: f6 69      mov.l	@r15+,r9
08ce03b4: 0b 00      rts
08ce03b6: f6 68      mov.l	@r15+,r8
08ce03b8: ac 2d      cmp/str	r10,r13
08ce03ba: 59 00      .word 0x0059
08ce03bc: 2a 63      negc	r2,r3
08ce03be: 04 00      mov.b	r0,@(r0,r0)
08ce03c0: ac a7      bra	0x8ce131c
08ce03c2: 04 00      mov.b	r0,@(r0,r0)
08ce03c4: 9c a7      bra	0x8ce1300
08ce03c6: 04 00      mov.b	r0,@(r0,r0)
08ce03c8: 02 63      mov.l	@r0,r3
08ce03ca: 04 00      mov.b	r0,@(r0,r0)
08ce03cc: a0 e4      mov	#-96,r4
08ce03ce: e7 ff      fmov	fr14,@(r0,r15)
08ce03d0: 96 e4      mov	#-106,r4
08ce03d2: e7 ff      fmov	fr14,@(r0,r15)
08ce03d4: 3c 6b      extu.b	r3,r11
08ce03d6: 04 00      mov.b	r0,@(r0,r0)
08ce03d8: be 58      mov.l	@(56,r11),r8
08ce03da: 04 00      mov.b	r0,@(r0,r0)
08ce03dc: 86 2f      mov.l	r8,@-r15
08ce03de: 96 2f      mov.l	r9,@-r15
08ce03e0: c6 2f      mov.l	r12,@-r15
08ce03e2: e6 2f      mov.l	r14,@-r15
08ce03e4: 22 4f      sts.l	pr,@-r15
08ce03e6: 0e c7      mova	0x8ce0420,r0
08ce03e8: 0d dc      mov.l	0x8ce0420,r12	! 592d44  ; =0x592d44
08ce03ea: 0c 3c      add	r0,r12
08ce03ec: f3 6e      mov	r15,r14
08ce03ee: 43 68      mov	r4,r8
08ce03f0: 0c d1      mov.l	0x8ce0424,r1	! 463da  ; =0x463da
08ce03f2: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce03f4: 53 69      mov	r5,r9
08ce03f6: 08 20      tst	r0,r0
08ce03f8: 07 8f      bf.s	0x8ce040a
08ce03fa: 83 61      mov	r8,r1
08ce03fc: 83 64      mov	r8,r4
08ce03fe: 02 e5      mov	#2,r5
08ce0400: 09 d1      mov.l	0x8ce0428,r1	! 45862  ; =0x45862
08ce0402: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce0404: 00 e6      mov	#0,r6
08ce0406: 04 a0      bra	0x8ce0412
08ce0408: 09 00      nop
08ce040a: 7c 71      add	#124,r1
08ce040c: 10 61      mov.b	@r1,r1
08ce040e: 10 29      mov.b	r1,@r9
08ce0410: 01 e0      mov	#1,r0
08ce0412: e3 6f      mov	r14,r15
08ce0414: 26 4f      lds.l	@r15+,pr
08ce0416: f6 6e      mov.l	@r15+,r14
08ce0418: f6 6c      mov.l	@r15+,r12
08ce041a: f6 69      mov.l	@r15+,r9
08ce041c: 0b 00      rts
08ce041e: f6 68      mov.l	@r15+,r8
08ce0420: 44 2d      mov.b	r4,@-r13
08ce0422: 59 00      .word 0x0059
08ce0424: da 63      negc	r13,r3
08ce0426: 04 00      mov.b	r0,@(r0,r0)
08ce0428: 62 58      mov.l	@(8,r6),r8
08ce042a: 04 00      mov.b	r0,@(r0,r0)
08ce042c: 86 2f      mov.l	r8,@-r15
08ce042e: c6 2f      mov.l	r12,@-r15
08ce0430: e6 2f      mov.l	r14,@-r15
08ce0432: cb ff      fmov	fr12,@-r15
08ce0434: 22 4f      sts.l	pr,@-r15
08ce0436: 14 c7      mova	0x8ce0488,r0
08ce0438: 13 dc      mov.l	0x8ce0488,r12  ; =0x592cdc
08ce043a: 0c 3c      add	r0,r12
08ce043c: d8 7f      add	#-40,r15
08ce043e: f3 6e      mov	r15,r14
08ce0440: 43 68      mov	r4,r8
08ce0442: e3 64      mov	r14,r4
08ce0444: 11 d1      mov.l	0x8ce048c,r1  ; =0x4ade6
08ce0446: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce0448: ff e5      mov	#-1,r5
08ce044a: 83 64      mov	r8,r4
08ce044c: e3 65      mov	r14,r5
08ce044e: 10 d1      mov.l	0x8ce0490,r1  ; =0x46880
08ce0450: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce0452: 01 e6      mov	#1,r6
08ce0454: 08 20      tst	r0,r0
08ce0456: 04 8b      bf	0x8ce0462
08ce0458: 0e d1      mov.l	0x8ce0494,r1  ; =0xff52ead6
08ce045a: 03 01      bsrf	r1  => CALL 0x820ef34
08ce045c: e3 64      mov	r14,r4
08ce045e: 0b a0      bra	0x8ce0478
08ce0460: 00 e0      mov	#0,r0
08ce0462: 83 64      mov	r8,r4
08ce0464: 0c d1      mov.l	0x8ce0498,r1  ; =0x46952
08ce0466: 03 01      bsrf	r1  => CALL 0x8d26dbc

### FktID=0xcb9  off=0x48fc  CAngleAcceleratorPedal  vt=0x92371fc (_ZTVN11CPxyVehicle22CAngleAcceleratorPedalE)
  vslots: [0]=0x8cea1e4 [1]=0x8cea198 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce04a0 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce04a0 (160 insns) --
08ce04a0: 86 2f      mov.l	r8,@-r15
08ce04a2: 96 2f      mov.l	r9,@-r15
08ce04a4: c6 2f      mov.l	r12,@-r15
08ce04a6: e6 2f      mov.l	r14,@-r15
08ce04a8: 22 4f      sts.l	pr,@-r15
08ce04aa: 1d c7      mova	0x8ce0520,r0
08ce04ac: 1c dc      mov.l	0x8ce0520,r12	! 592c44  ; =0x592c44
08ce04ae: 0c 3c      add	r0,r12
08ce04b0: f3 6e      mov	r15,r14
08ce04b2: 43 69      mov	r4,r9
08ce04b4: 53 61      mov	r5,r1
08ce04b6: 08 71      add	#8,r1
08ce04b8: 10 61      mov.b	@r1,r1
08ce04ba: 1c 60      extu.b	r1,r0
08ce04bc: 0c 88      cmp/eq	#12,r0
08ce04be: 05 8d      bt.s	0x8ce04cc
08ce04c0: 53 68      mov	r5,r8
08ce04c2: 0f 88      cmp/eq	#15,r0
08ce04c4: 1d 89      bt	0x8ce0502
08ce04c6: 0b e5      mov	#11,r5
08ce04c8: 20 a0      bra	0x8ce050c
08ce04ca: 09 00      nop
08ce04cc: 15 d1      mov.l	0x8ce0524,r1	! 461b2  ; =0x461b2
08ce04ce: 03 01      bsrf	r1  => CALL 0x8d26684
08ce04d0: 00 e5      mov	#0,r5
08ce04d2: 83 64      mov	r8,r4
08ce04d4: 93 65      mov	r9,r5
08ce04d6: 14 d1      mov.l	0x8ce0528,r1	! 4a634  ; =0x4a634
08ce04d8: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce04da: 7c 75      add	#124,r5
08ce04dc: 08 20      tst	r0,r0
08ce04de: 18 8d      bt.s	0x8ce0512
08ce04e0: 00 e0      mov	#0,r0
08ce04e2: 93 64      mov	r9,r4
08ce04e4: 11 d1      mov.l	0x8ce052c,r1	! 4619a  ; =0x4619a
08ce04e6: 03 01      bsrf	r1  => CALL 0x8d26684
08ce04e8: 01 e5      mov	#1,r5
08ce04ea: 93 64      mov	r9,r4
08ce04ec: 50 74      add	#80,r4
08ce04ee: 10 d1      mov.l	0x8ce0530,r1	! ffe7e338  ; =0xffe7e338
08ce04f0: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce04f2: 93 65      mov	r9,r5
08ce04f4: 93 64      mov	r9,r4
08ce04f6: 70 74      add	#112,r4
08ce04f8: 0e d1      mov.l	0x8ce0534,r1	! ffe7e32e  ; =0xffe7e32e
08ce04fa: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce04fc: 93 65      mov	r9,r5
08ce04fe: 08 a0      bra	0x8ce0512
08ce0500: 01 e0      mov	#1,r0
08ce0502: 0d d1      mov.l	0x8ce0538,r1	! 469d4  ; =0x469d4
08ce0504: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce0506: 09 00      nop
08ce0508: 03 a0      bra	0x8ce0512
08ce050a: 09 00      nop
08ce050c: 0b d1      mov.l	0x8ce053c,r1	! 45756  ; =0x45756
08ce050e: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce0510: 00 e6      mov	#0,r6
08ce0512: e3 6f      mov	r14,r15
08ce0514: 26 4f      lds.l	@r15+,pr
08ce0516: f6 6e      mov.l	@r15+,r14
08ce0518: f6 6c      mov.l	@r15+,r12
08ce051a: f6 69      mov.l	@r15+,r9
08ce051c: 0b 00      rts
08ce051e: f6 68      mov.l	@r15+,r8
08ce0520: 44 2c      mov.b	r4,@-r12
08ce0522: 59 00      .word 0x0059
08ce0524: b2 61      mov.l	@r11,r1
08ce0526: 04 00      mov.b	r0,@(r0,r0)
08ce0528: 34 a6      bra	0x8ce1194
08ce052a: 04 00      mov.b	r0,@(r0,r0)
08ce052c: 9a 61      negc	r9,r1
08ce052e: 04 00      mov.b	r0,@(r0,r0)
08ce0530: 38 e3      mov	#56,r3
08ce0532: e7 ff      fmov	fr14,@(r0,r15)
08ce0534: 2e e3      mov	#46,r3
08ce0536: e7 ff      fmov	fr14,@(r0,r15)
08ce0538: d4 69      mov.b	@r13+,r9
08ce053a: 04 00      mov.b	r0,@(r0,r0)
08ce053c: 56 57      mov.l	@(24,r5),r7
08ce053e: 04 00      mov.b	r0,@(r0,r0)
08ce0540: 86 2f      mov.l	r8,@-r15
08ce0542: 96 2f      mov.l	r9,@-r15
08ce0544: c6 2f      mov.l	r12,@-r15
08ce0546: e6 2f      mov.l	r14,@-r15
08ce0548: 22 4f      sts.l	pr,@-r15
08ce054a: 0e c7      mova	0x8ce0584,r0
08ce054c: 0d dc      mov.l	0x8ce0584,r12	! 592be0  ; =0x592be0
08ce054e: 0c 3c      add	r0,r12
08ce0550: f3 6e      mov	r15,r14
08ce0552: 43 68      mov	r4,r8
08ce0554: 0c d1      mov.l	0x8ce0588,r1	! 46276  ; =0x46276
08ce0556: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce0558: 53 69      mov	r5,r9
08ce055a: 08 20      tst	r0,r0
08ce055c: 07 8f      bf.s	0x8ce056e
08ce055e: 83 61      mov	r8,r1
08ce0560: 83 64      mov	r8,r4
08ce0562: 02 e5      mov	#2,r5
08ce0564: 09 d1      mov.l	0x8ce058c,r1	! 456fe  ; =0x456fe
08ce0566: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce0568: 00 e6      mov	#0,r6
08ce056a: 04 a0      bra	0x8ce0576
08ce056c: 09 00      nop
08ce056e: 40 71      add	#64,r1
08ce0570: 1f 51      mov.l	@(60,r1),r1
08ce0572: 12 29      mov.l	r1,@r9
08ce0574: 01 e0      mov	#1,r0
08ce0576: e3 6f      mov	r14,r15
08ce0578: 26 4f      lds.l	@r15+,pr
08ce057a: f6 6e      mov.l	@r15+,r14
08ce057c: f6 6c      mov.l	@r15+,r12
08ce057e: f6 69      mov.l	@r15+,r9
08ce0580: 0b 00      rts
08ce0582: f6 68      mov.l	@r15+,r8
08ce0584: e0 2b      mov.b	r14,@r11
08ce0586: 59 00      .word 0x0059
08ce0588: 76 62      mov.l	@r7+,r2
08ce058a: 04 00      mov.b	r0,@(r0,r0)
08ce058c: fe 56      mov.l	@(56,r15),r6
08ce058e: 04 00      mov.b	r0,@(r0,r0)
08ce0590: 86 2f      mov.l	r8,@-r15
08ce0592: c6 2f      mov.l	r12,@-r15
08ce0594: e6 2f      mov.l	r14,@-r15
08ce0596: cb ff      fmov	fr12,@-r15
08ce0598: 22 4f      sts.l	pr,@-r15
08ce059a: 14 c7      mova	0x8ce05ec,r0
08ce059c: 13 dc      mov.l	0x8ce05ec,r12  ; =0x592b78
08ce059e: 0c 3c      add	r0,r12
08ce05a0: d8 7f      add	#-40,r15
08ce05a2: f3 6e      mov	r15,r14
08ce05a4: 43 68      mov	r4,r8
08ce05a6: e3 64      mov	r14,r4
08ce05a8: 11 d1      mov.l	0x8ce05f0,r1  ; =0x4ac82
08ce05aa: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce05ac: ff e5      mov	#-1,r5
08ce05ae: 83 64      mov	r8,r4
08ce05b0: e3 65      mov	r14,r5
08ce05b2: 10 d1      mov.l	0x8ce05f4,r1  ; =0x4671c
08ce05b4: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce05b6: 01 e6      mov	#1,r6
08ce05b8: 08 20      tst	r0,r0
08ce05ba: 04 8b      bf	0x8ce05c6
08ce05bc: 0e d1      mov.l	0x8ce05f8,r1  ; =0xff52e972
08ce05be: 03 01      bsrf	r1  => CALL 0x820ef34
08ce05c0: e3 64      mov	r14,r4
08ce05c2: 0b a0      bra	0x8ce05dc
08ce05c4: 00 e0      mov	#0,r0
08ce05c6: 83 64      mov	r8,r4
08ce05c8: 0c d1      mov.l	0x8ce05fc,r1  ; =0x467ee
08ce05ca: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce05cc: e3 65      mov	r14,r5
08ce05ce: 5a 40      lds	r0,fpul
08ce05d0: 0d fc      fsts	fpul,fr12
08ce05d2: 0b d1      mov.l	0x8ce0600,r1  ; =0xff52e95c
08ce05d4: 03 01      bsrf	r1  => CALL 0x820ef34
08ce05d6: e3 64      mov	r14,r4
08ce05d8: 1d fc      flds	fr12,fpul
08ce05da: 5a 00      sts	fpul,r0
08ce05dc: 28 7e      add	#40,r14
08ce05de: e3 6f      mov	r14,r15

### FktID=0xcbe  off=0x4b88  CEngineSpeed  vt=0x92370a8 (_ZTVN11CPxyVehicle12CEngineSpeedE)
  vslots: [0]=0x8cea4b4 [1]=0x8cea468 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce0d40 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce0d40 (160 insns) --
08ce0d40: 86 2f      mov.l	r8,@-r15
08ce0d42: 96 2f      mov.l	r9,@-r15
08ce0d44: c6 2f      mov.l	r12,@-r15
08ce0d46: e6 2f      mov.l	r14,@-r15
08ce0d48: 22 4f      sts.l	pr,@-r15
08ce0d4a: 1d c7      mova	0x8ce0dc0,r0
08ce0d4c: 1c dc      mov.l	0x8ce0dc0,r12	! 5923a4  ; =0x5923a4
08ce0d4e: 0c 3c      add	r0,r12
08ce0d50: f3 6e      mov	r15,r14
08ce0d52: 43 69      mov	r4,r9
08ce0d54: 53 61      mov	r5,r1
08ce0d56: 08 71      add	#8,r1
08ce0d58: 10 61      mov.b	@r1,r1
08ce0d5a: 1c 60      extu.b	r1,r0
08ce0d5c: 0c 88      cmp/eq	#12,r0
08ce0d5e: 05 8d      bt.s	0x8ce0d6c
08ce0d60: 53 68      mov	r5,r8
08ce0d62: 0f 88      cmp/eq	#15,r0
08ce0d64: 1d 89      bt	0x8ce0da2
08ce0d66: 0b e5      mov	#11,r5
08ce0d68: 20 a0      bra	0x8ce0dac
08ce0d6a: 09 00      nop
08ce0d6c: 15 d1      mov.l	0x8ce0dc4,r1	! 45912  ; =0x45912
08ce0d6e: 03 01      bsrf	r1  => CALL 0x8d26684
08ce0d70: 00 e5      mov	#0,r5
08ce0d72: 83 64      mov	r8,r4
08ce0d74: 93 65      mov	r9,r5
08ce0d76: 14 d1      mov.l	0x8ce0dc8,r1	! 49f50  ; =0x49f50
08ce0d78: 03 01      bsrf	r1  => CALL 0x8d2accc
08ce0d7a: 7c 75      add	#124,r5
08ce0d7c: 08 20      tst	r0,r0
08ce0d7e: 18 8d      bt.s	0x8ce0db2
08ce0d80: 00 e0      mov	#0,r0
08ce0d82: 93 64      mov	r9,r4
08ce0d84: 11 d1      mov.l	0x8ce0dcc,r1	! 458fa  ; =0x458fa
08ce0d86: 03 01      bsrf	r1  => CALL 0x8d26684
08ce0d88: 01 e5      mov	#1,r5
08ce0d8a: 93 64      mov	r9,r4
08ce0d8c: 50 74      add	#80,r4
08ce0d8e: 10 d1      mov.l	0x8ce0dd0,r1	! ffe7da98  ; =0xffe7da98
08ce0d90: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce0d92: 93 65      mov	r9,r5
08ce0d94: 93 64      mov	r9,r4
08ce0d96: 70 74      add	#112,r4
08ce0d98: 0e d1      mov.l	0x8ce0dd4,r1	! ffe7da8e  ; =0xffe7da8e
08ce0d9a: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce0d9c: 93 65      mov	r9,r5
08ce0d9e: 08 a0      bra	0x8ce0db2
08ce0da0: 01 e0      mov	#1,r0
08ce0da2: 0d d1      mov.l	0x8ce0dd8,r1	! 46134  ; =0x46134
08ce0da4: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce0da6: 09 00      nop
08ce0da8: 03 a0      bra	0x8ce0db2
08ce0daa: 09 00      nop
08ce0dac: 0b d1      mov.l	0x8ce0ddc,r1	! 44eb6  ; =0x44eb6
08ce0dae: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce0db0: 00 e6      mov	#0,r6
08ce0db2: e3 6f      mov	r14,r15
08ce0db4: 26 4f      lds.l	@r15+,pr
08ce0db6: f6 6e      mov.l	@r15+,r14
08ce0db8: f6 6c      mov.l	@r15+,r12
08ce0dba: f6 69      mov.l	@r15+,r9
08ce0dbc: 0b 00      rts
08ce0dbe: f6 68      mov.l	@r15+,r8
08ce0dc0: a4 23      mov.b	r10,@-r3
08ce0dc2: 59 00      .word 0x0059
08ce0dc4: 12 59      mov.l	@(8,r1),r9
08ce0dc6: 04 00      mov.b	r0,@(r0,r0)
08ce0dc8: 50 9f      mov.w	0x8ce0e6c,r15	! 65e3  ; =26083 (0x65e3)
08ce0dca: 04 00      mov.b	r0,@(r0,r0)
08ce0dcc: fa 58      mov.l	@(40,r15),r8
08ce0dce: 04 00      mov.b	r0,@(r0,r0)
08ce0dd0: 98 da      mov.l	0x8ce1034,r10  ; =0x69436ef3
08ce0dd2: e7 ff      fmov	fr14,@(r0,r15)
08ce0dd4: 8e da      mov.l	0x8ce1010,r10  ; =0x4a262
08ce0dd6: e7 ff      fmov	fr14,@(r0,r15)
08ce0dd8: 34 61      mov.b	@r3+,r1
08ce0dda: 04 00      mov.b	r0,@(r0,r0)
08ce0ddc: b6 4e      .word 0x4eb6
08ce0dde: 04 00      mov.b	r0,@(r0,r0)
08ce0de0: 86 2f      mov.l	r8,@-r15
08ce0de2: 96 2f      mov.l	r9,@-r15
08ce0de4: c6 2f      mov.l	r12,@-r15
08ce0de6: e6 2f      mov.l	r14,@-r15
08ce0de8: 22 4f      sts.l	pr,@-r15
08ce0dea: 0e c7      mova	0x8ce0e24,r0
08ce0dec: 0d dc      mov.l	0x8ce0e24,r12	! 592340  ; =0x592340
08ce0dee: 0c 3c      add	r0,r12
08ce0df0: f3 6e      mov	r15,r14
08ce0df2: 43 68      mov	r4,r8
08ce0df4: 0c d1      mov.l	0x8ce0e28,r1	! 459d6  ; =0x459d6
08ce0df6: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce0df8: 53 69      mov	r5,r9
08ce0dfa: 08 20      tst	r0,r0
08ce0dfc: 07 8f      bf.s	0x8ce0e0e
08ce0dfe: 83 61      mov	r8,r1
08ce0e00: 83 64      mov	r8,r4
08ce0e02: 02 e5      mov	#2,r5
08ce0e04: 09 d1      mov.l	0x8ce0e2c,r1	! 44e5e  ; =0x44e5e
08ce0e06: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce0e08: 00 e6      mov	#0,r6
08ce0e0a: 04 a0      bra	0x8ce0e16
08ce0e0c: 09 00      nop
08ce0e0e: 7c 71      add	#124,r1
08ce0e10: 11 51      mov.l	@(4,r1),r1
08ce0e12: 12 29      mov.l	r1,@r9
08ce0e14: 01 e0      mov	#1,r0
08ce0e16: e3 6f      mov	r14,r15
08ce0e18: 26 4f      lds.l	@r15+,pr
08ce0e1a: f6 6e      mov.l	@r15+,r14
08ce0e1c: f6 6c      mov.l	@r15+,r12
08ce0e1e: f6 69      mov.l	@r15+,r9
08ce0e20: 0b 00      rts
08ce0e22: f6 68      mov.l	@r15+,r8
08ce0e24: 40 23      mov.b	r4,@r3
08ce0e26: 59 00      .word 0x0059
08ce0e28: d6 59      mov.l	@(24,r13),r9
08ce0e2a: 04 00      mov.b	r0,@(r0,r0)
08ce0e2c: 5e 4e      .word 0x4e5e
08ce0e2e: 04 00      mov.b	r0,@(r0,r0)
08ce0e30: 86 2f      mov.l	r8,@-r15
08ce0e32: c6 2f      mov.l	r12,@-r15
08ce0e34: e6 2f      mov.l	r14,@-r15
08ce0e36: cb ff      fmov	fr12,@-r15
08ce0e38: 22 4f      sts.l	pr,@-r15
08ce0e3a: 14 c7      mova	0x8ce0e8c,r0
08ce0e3c: 13 dc      mov.l	0x8ce0e8c,r12  ; =0x5922d8
08ce0e3e: 0c 3c      add	r0,r12
08ce0e40: d8 7f      add	#-40,r15
08ce0e42: f3 6e      mov	r15,r14
08ce0e44: 43 68      mov	r4,r8
08ce0e46: e3 64      mov	r14,r4
08ce0e48: 11 d1      mov.l	0x8ce0e90,r1  ; =0x4a3e2
08ce0e4a: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce0e4c: ff e5      mov	#-1,r5
08ce0e4e: 83 64      mov	r8,r4
08ce0e50: e3 65      mov	r14,r5
08ce0e52: 10 d1      mov.l	0x8ce0e94,r1  ; =0x45e7c
08ce0e54: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce0e56: 01 e6      mov	#1,r6
08ce0e58: 08 20      tst	r0,r0
08ce0e5a: 04 8b      bf	0x8ce0e66
08ce0e5c: 0e d1      mov.l	0x8ce0e98,r1  ; =0xff52e0d2
08ce0e5e: 03 01      bsrf	r1  => CALL 0x820ef34
08ce0e60: e3 64      mov	r14,r4
08ce0e62: 0b a0      bra	0x8ce0e7c
08ce0e64: 00 e0      mov	#0,r0
08ce0e66: 83 64      mov	r8,r4
08ce0e68: 0c d1      mov.l	0x8ce0e9c,r1  ; =0x45f4e
08ce0e6a: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce0e6c: e3 65      mov	r14,r5
08ce0e6e: 5a 40      lds	r0,fpul
08ce0e70: 0d fc      fsts	fpul,fr12
08ce0e72: 0b d1      mov.l	0x8ce0ea0,r1  ; =0xff52e0bc
08ce0e74: 03 01      bsrf	r1  => CALL 0x820ef34
08ce0e76: e3 64      mov	r14,r4
08ce0e78: 1d fc      flds	fr12,fpul
08ce0e7a: 5a 00      sts	fpul,r0
08ce0e7c: 28 7e      add	#40,r14
08ce0e7e: e3 6f      mov	r14,r15

### FktID=0xcc2  off=0x4d0c  CGearIndicator  vt=0x9236fdc (_ZTVN11CPxyVehicle14CGearIndicatorE)
  vslots: [0]=0x8cea664 [1]=0x8cea618 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce118c [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce118c (160 insns) --
08ce118c: 86 2f      mov.l	r8,@-r15
08ce118e: 96 2f      mov.l	r9,@-r15
08ce1190: c6 2f      mov.l	r12,@-r15
08ce1192: e6 2f      mov.l	r14,@-r15
08ce1194: 22 4f      sts.l	pr,@-r15
08ce1196: 1e c7      mova	0x8ce1210,r0
08ce1198: 1d dc      mov.l	0x8ce1210,r12	! 591f54  ; =0x591f54
08ce119a: 0c 3c      add	r0,r12
08ce119c: f3 6e      mov	r15,r14
08ce119e: 43 69      mov	r4,r9
08ce11a0: 53 61      mov	r5,r1
08ce11a2: 08 71      add	#8,r1
08ce11a4: 10 61      mov.b	@r1,r1
08ce11a6: 1c 60      extu.b	r1,r0
08ce11a8: 0c 88      cmp/eq	#12,r0
08ce11aa: 05 8d      bt.s	0x8ce11b8
08ce11ac: 53 68      mov	r5,r8
08ce11ae: 0f 88      cmp/eq	#15,r0
08ce11b0: 1e 89      bt	0x8ce11f0
08ce11b2: 0b e5      mov	#11,r5
08ce11b4: 21 a0      bra	0x8ce11fa
08ce11b6: 09 00      nop
08ce11b8: 16 d1      mov.l	0x8ce1214,r1	! 454c6  ; =0x454c6
08ce11ba: 03 01      bsrf	r1  => CALL 0x8d26684
08ce11bc: 00 e5      mov	#0,r5
08ce11be: 83 64      mov	r8,r4
08ce11c0: 93 65      mov	r9,r5
08ce11c2: 7c 75      add	#124,r5
08ce11c4: 14 d1      mov.l	0x8ce1218,r1	! 46ca  ; =0x46ca
08ce11c6: 03 01      bsrf	r1  => CALL 0x8ce5894
08ce11c8: 03 e6      mov	#3,r6
08ce11ca: 08 20      tst	r0,r0
08ce11cc: 18 8d      bt.s	0x8ce1200
08ce11ce: 00 e0      mov	#0,r0
08ce11d0: 93 64      mov	r9,r4
08ce11d2: 12 d1      mov.l	0x8ce121c,r1	! 454ac  ; =0x454ac
08ce11d4: 03 01      bsrf	r1  => CALL 0x8d26684
08ce11d6: 01 e5      mov	#1,r5
08ce11d8: 93 64      mov	r9,r4
08ce11da: 50 74      add	#80,r4
08ce11dc: 10 d1      mov.l	0x8ce1220,r1	! ffe7d64a  ; =0xffe7d64a
08ce11de: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce11e0: 93 65      mov	r9,r5
08ce11e2: 93 64      mov	r9,r4
08ce11e4: 70 74      add	#112,r4
08ce11e6: 0f d1      mov.l	0x8ce1224,r1	! ffe7d640  ; =0xffe7d640
08ce11e8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce11ea: 93 65      mov	r9,r5
08ce11ec: 08 a0      bra	0x8ce1200
08ce11ee: 01 e0      mov	#1,r0
08ce11f0: 0d d1      mov.l	0x8ce1228,r1	! 45ce6  ; =0x45ce6
08ce11f2: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce11f4: 09 00      nop
08ce11f6: 03 a0      bra	0x8ce1200
08ce11f8: 09 00      nop
08ce11fa: 0c d1      mov.l	0x8ce122c,r1	! 44a68  ; =0x44a68
08ce11fc: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce11fe: 00 e6      mov	#0,r6
08ce1200: e3 6f      mov	r14,r15
08ce1202: 26 4f      lds.l	@r15+,pr
08ce1204: f6 6e      mov.l	@r15+,r14
08ce1206: f6 6c      mov.l	@r15+,r12
08ce1208: f6 69      mov.l	@r15+,r9
08ce120a: 0b 00      rts
08ce120c: f6 68      mov.l	@r15+,r8
08ce120e: 09 00      nop
08ce1210: 54 1f      mov.l	r5,@(16,r15)
08ce1212: 59 00      .word 0x0059
08ce1214: c6 54      mov.l	@(24,r12),r4
08ce1216: 04 00      mov.b	r0,@(r0,r0)
08ce1218: ca 46      .word 0x46ca
08ce121a: 00 00      .word 0x0000
08ce121c: ac 54      mov.l	@(48,r10),r4
08ce121e: 04 00      mov.b	r0,@(r0,r0)
08ce1220: 4a d6      mov.l	0x8ce134c,r6  ; =0x103d10e
08ce1222: e7 ff      fmov	fr14,@(r0,r15)
08ce1224: 40 d6      mov.l	0x8ce1328,r6  ; =0xd1146593
08ce1226: e7 ff      fmov	fr14,@(r0,r15)
08ce1228: e6 5c      mov.l	@(24,r14),r12
08ce122a: 04 00      mov.b	r0,@(r0,r0)
08ce122c: 68 4a      .word 0x4a68
08ce122e: 04 00      mov.b	r0,@(r0,r0)
08ce1230: 86 2f      mov.l	r8,@-r15
08ce1232: 96 2f      mov.l	r9,@-r15
08ce1234: c6 2f      mov.l	r12,@-r15
08ce1236: e6 2f      mov.l	r14,@-r15
08ce1238: 22 4f      sts.l	pr,@-r15
08ce123a: 0e c7      mova	0x8ce1274,r0
08ce123c: 0d dc      mov.l	0x8ce1274,r12	! 591ef0  ; =0x591ef0
08ce123e: 0c 3c      add	r0,r12
08ce1240: f3 6e      mov	r15,r14
08ce1242: 43 68      mov	r4,r8
08ce1244: 0c d1      mov.l	0x8ce1278,r1	! 45586  ; =0x45586
08ce1246: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce1248: 53 69      mov	r5,r9
08ce124a: 08 20      tst	r0,r0
08ce124c: 07 8f      bf.s	0x8ce125e
08ce124e: 83 61      mov	r8,r1
08ce1250: 83 64      mov	r8,r4
08ce1252: 02 e5      mov	#2,r5
08ce1254: 09 d1      mov.l	0x8ce127c,r1	! 44a0e  ; =0x44a0e
08ce1256: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1258: 00 e6      mov	#0,r6
08ce125a: 04 a0      bra	0x8ce1266
08ce125c: 09 00      nop
08ce125e: 7c 71      add	#124,r1
08ce1260: 11 61      mov.w	@r1,r1
08ce1262: 11 29      mov.w	r1,@r9
08ce1264: 01 e0      mov	#1,r0
08ce1266: e3 6f      mov	r14,r15
08ce1268: 26 4f      lds.l	@r15+,pr
08ce126a: f6 6e      mov.l	@r15+,r14
08ce126c: f6 6c      mov.l	@r15+,r12
08ce126e: f6 69      mov.l	@r15+,r9
08ce1270: 0b 00      rts
08ce1272: f6 68      mov.l	@r15+,r8
08ce1274: f0 1e      mov.l	r15,@(0,r14)
08ce1276: 59 00      .word 0x0059
08ce1278: 86 55      mov.l	@(24,r8),r5
08ce127a: 04 00      mov.b	r0,@(r0,r0)
08ce127c: 0e 4a      ldc	r10,sr
08ce127e: 04 00      mov.b	r0,@(r0,r0)
08ce1280: 86 2f      mov.l	r8,@-r15
08ce1282: c6 2f      mov.l	r12,@-r15
08ce1284: e6 2f      mov.l	r14,@-r15
08ce1286: cb ff      fmov	fr12,@-r15
08ce1288: 22 4f      sts.l	pr,@-r15
08ce128a: 14 c7      mova	0x8ce12dc,r0
08ce128c: 13 dc      mov.l	0x8ce12dc,r12  ; =0x591e88
08ce128e: 0c 3c      add	r0,r12
08ce1290: d8 7f      add	#-40,r15
08ce1292: f3 6e      mov	r15,r14
08ce1294: 43 68      mov	r4,r8
08ce1296: e3 64      mov	r14,r4
08ce1298: 11 d1      mov.l	0x8ce12e0,r1  ; =0x49f92
08ce129a: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce129c: ff e5      mov	#-1,r5
08ce129e: 83 64      mov	r8,r4
08ce12a0: e3 65      mov	r14,r5
08ce12a2: 10 d1      mov.l	0x8ce12e4,r1  ; =0x45a2c
08ce12a4: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce12a6: 01 e6      mov	#1,r6
08ce12a8: 08 20      tst	r0,r0
08ce12aa: 04 8b      bf	0x8ce12b6
08ce12ac: 0e d1      mov.l	0x8ce12e8,r1  ; =0xff52dc82
08ce12ae: 03 01      bsrf	r1  => CALL 0x820ef34
08ce12b0: e3 64      mov	r14,r4
08ce12b2: 0b a0      bra	0x8ce12cc
08ce12b4: 00 e0      mov	#0,r0
08ce12b6: 83 64      mov	r8,r4
08ce12b8: 0c d1      mov.l	0x8ce12ec,r1  ; =0x45afe
08ce12ba: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce12bc: e3 65      mov	r14,r5
08ce12be: 5a 40      lds	r0,fpul
08ce12c0: 0d fc      fsts	fpul,fr12
08ce12c2: 0b d1      mov.l	0x8ce12f0,r1  ; =0xff52dc6c
08ce12c4: 03 01      bsrf	r1  => CALL 0x820ef34
08ce12c6: e3 64      mov	r14,r4
08ce12c8: 1d fc      flds	fr12,fpul
08ce12ca: 5a 00      sts	fpul,r0

### FktID=0xcc3  off=0x4d8c  CInjectionVolume  vt=0x9236f98 (_ZTVN11CPxyVehicle16CInjectionVolumeE)
  vslots: [0]=0x8cea6f4 [1]=0x8cea6a8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce12f4 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce12f4 (160 insns) --
08ce12f4: 86 2f      mov.l	r8,@-r15
08ce12f6: 96 2f      mov.l	r9,@-r15
08ce12f8: c6 2f      mov.l	r12,@-r15
08ce12fa: e6 2f      mov.l	r14,@-r15
08ce12fc: 22 4f      sts.l	pr,@-r15
08ce12fe: 1d c7      mova	0x8ce1374,r0
08ce1300: 1c dc      mov.l	0x8ce1374,r12	! 591df0  ; =0x591df0
08ce1302: 0c 3c      add	r0,r12
08ce1304: f3 6e      mov	r15,r14
08ce1306: 43 69      mov	r4,r9
08ce1308: 53 61      mov	r5,r1
08ce130a: 08 71      add	#8,r1
08ce130c: 10 61      mov.b	@r1,r1
08ce130e: 1c 60      extu.b	r1,r0
08ce1310: 0c 88      cmp/eq	#12,r0
08ce1312: 05 8d      bt.s	0x8ce1320
08ce1314: 53 68      mov	r5,r8
08ce1316: 0f 88      cmp/eq	#15,r0
08ce1318: 1d 89      bt	0x8ce1356
08ce131a: 0b e5      mov	#11,r5
08ce131c: 20 a0      bra	0x8ce1360
08ce131e: 09 00      nop
08ce1320: 15 d1      mov.l	0x8ce1378,r1	! 4535e  ; =0x4535e
08ce1322: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1324: 00 e5      mov	#0,r5
08ce1326: 83 64      mov	r8,r4
08ce1328: 93 65      mov	r9,r5
08ce132a: 14 d1      mov.l	0x8ce137c,r1	! 4999c  ; =0x4999c
08ce132c: 03 01      bsrf	r1  => CALL 0x8d2accc
08ce132e: 7c 75      add	#124,r5
08ce1330: 08 20      tst	r0,r0
08ce1332: 18 8d      bt.s	0x8ce1366
08ce1334: 00 e0      mov	#0,r0
08ce1336: 93 64      mov	r9,r4
08ce1338: 11 d1      mov.l	0x8ce1380,r1	! 45346  ; =0x45346
08ce133a: 03 01      bsrf	r1  => CALL 0x8d26684
08ce133c: 01 e5      mov	#1,r5
08ce133e: 93 64      mov	r9,r4
08ce1340: 50 74      add	#80,r4
08ce1342: 10 d1      mov.l	0x8ce1384,r1	! ffe7d4e4  ; =0xffe7d4e4
08ce1344: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1346: 93 65      mov	r9,r5
08ce1348: 93 64      mov	r9,r4
08ce134a: 70 74      add	#112,r4
08ce134c: 0e d1      mov.l	0x8ce1388,r1	! ffe7d4da  ; =0xffe7d4da
08ce134e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1350: 93 65      mov	r9,r5
08ce1352: 08 a0      bra	0x8ce1366
08ce1354: 01 e0      mov	#1,r0
08ce1356: 0d d1      mov.l	0x8ce138c,r1	! 45b80  ; =0x45b80
08ce1358: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce135a: 09 00      nop
08ce135c: 03 a0      bra	0x8ce1366
08ce135e: 09 00      nop
08ce1360: 0b d1      mov.l	0x8ce1390,r1	! 44902  ; =0x44902
08ce1362: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1364: 00 e6      mov	#0,r6
08ce1366: e3 6f      mov	r14,r15
08ce1368: 26 4f      lds.l	@r15+,pr
08ce136a: f6 6e      mov.l	@r15+,r14
08ce136c: f6 6c      mov.l	@r15+,r12
08ce136e: f6 69      mov.l	@r15+,r9
08ce1370: 0b 00      rts
08ce1372: f6 68      mov.l	@r15+,r8
08ce1374: f0 1d      mov.l	r15,@(0,r13)
08ce1376: 59 00      .word 0x0059
08ce1378: 5e 53      mov.l	@(56,r5),r3
08ce137a: 04 00      mov.b	r0,@(r0,r0)
08ce137c: 9c 99      mov.w	0x8ce14b8,r9  ; =-24568 (0xa008)
08ce137e: 04 00      mov.b	r0,@(r0,r0)
08ce1380: 46 53      mov.l	@(24,r4),r3
08ce1382: 04 00      mov.b	r0,@(r0,r0)
08ce1384: e4 d4      mov.l	0x8ce1718,r4  ; =0x455f8
08ce1386: e7 ff      fmov	fr14,@(r0,r15)
08ce1388: da d4      mov.l	0x8ce16f4,r4  ; =0xd10bfc0d
08ce138a: e7 ff      fmov	fr14,@(r0,r15)
08ce138c: 80 5b      mov.l	@(0,r8),r11
08ce138e: 04 00      mov.b	r0,@(r0,r0)
08ce1390: 02 49      sts.l	mach,@-r9
08ce1392: 04 00      mov.b	r0,@(r0,r0)
08ce1394: 86 2f      mov.l	r8,@-r15
08ce1396: 96 2f      mov.l	r9,@-r15
08ce1398: c6 2f      mov.l	r12,@-r15
08ce139a: e6 2f      mov.l	r14,@-r15
08ce139c: 22 4f      sts.l	pr,@-r15
08ce139e: 0e c7      mova	0x8ce13d8,r0
08ce13a0: 0d dc      mov.l	0x8ce13d8,r12	! 591d8c  ; =0x591d8c
08ce13a2: 0c 3c      add	r0,r12
08ce13a4: f3 6e      mov	r15,r14
08ce13a6: 43 68      mov	r4,r8
08ce13a8: 0c d1      mov.l	0x8ce13dc,r1	! 45422  ; =0x45422
08ce13aa: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce13ac: 53 69      mov	r5,r9
08ce13ae: 08 20      tst	r0,r0
08ce13b0: 07 8f      bf.s	0x8ce13c2
08ce13b2: 83 61      mov	r8,r1
08ce13b4: 83 64      mov	r8,r4
08ce13b6: 02 e5      mov	#2,r5
08ce13b8: 09 d1      mov.l	0x8ce13e0,r1	! 448aa  ; =0x448aa
08ce13ba: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce13bc: 00 e6      mov	#0,r6
08ce13be: 04 a0      bra	0x8ce13ca
08ce13c0: 09 00      nop
08ce13c2: 40 71      add	#64,r1
08ce13c4: 1f 51      mov.l	@(60,r1),r1
08ce13c6: 12 29      mov.l	r1,@r9
08ce13c8: 01 e0      mov	#1,r0
08ce13ca: e3 6f      mov	r14,r15
08ce13cc: 26 4f      lds.l	@r15+,pr
08ce13ce: f6 6e      mov.l	@r15+,r14
08ce13d0: f6 6c      mov.l	@r15+,r12
08ce13d2: f6 69      mov.l	@r15+,r9
08ce13d4: 0b 00      rts
08ce13d6: f6 68      mov.l	@r15+,r8
08ce13d8: 8c 1d      mov.l	r8,@(48,r13)
08ce13da: 59 00      .word 0x0059
08ce13dc: 22 54      mov.l	@(8,r2),r4
08ce13de: 04 00      mov.b	r0,@(r0,r0)
08ce13e0: aa 48      .word 0x48aa
08ce13e2: 04 00      mov.b	r0,@(r0,r0)
08ce13e4: 86 2f      mov.l	r8,@-r15
08ce13e6: c6 2f      mov.l	r12,@-r15
08ce13e8: e6 2f      mov.l	r14,@-r15
08ce13ea: cb ff      fmov	fr12,@-r15
08ce13ec: 22 4f      sts.l	pr,@-r15
08ce13ee: 14 c7      mova	0x8ce1440,r0
08ce13f0: 13 dc      mov.l	0x8ce1440,r12  ; =0x591d24
08ce13f2: 0c 3c      add	r0,r12
08ce13f4: d8 7f      add	#-40,r15
08ce13f6: f3 6e      mov	r15,r14
08ce13f8: 43 68      mov	r4,r8
08ce13fa: e3 64      mov	r14,r4
08ce13fc: 11 d1      mov.l	0x8ce1444,r1  ; =0x49e2e
08ce13fe: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce1400: ff e5      mov	#-1,r5
08ce1402: 83 64      mov	r8,r4
08ce1404: e3 65      mov	r14,r5
08ce1406: 10 d1      mov.l	0x8ce1448,r1  ; =0x458c8
08ce1408: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce140a: 01 e6      mov	#1,r6
08ce140c: 08 20      tst	r0,r0
08ce140e: 04 8b      bf	0x8ce141a
08ce1410: 0e d1      mov.l	0x8ce144c,r1  ; =0xff52db1e
08ce1412: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1414: e3 64      mov	r14,r4
08ce1416: 0b a0      bra	0x8ce1430
08ce1418: 00 e0      mov	#0,r0
08ce141a: 83 64      mov	r8,r4
08ce141c: 0c d1      mov.l	0x8ce1450,r1  ; =0x4599a
08ce141e: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce1420: e3 65      mov	r14,r5
08ce1422: 5a 40      lds	r0,fpul
08ce1424: 0d fc      fsts	fpul,fr12
08ce1426: 0b d1      mov.l	0x8ce1454,r1  ; =0xff52db08
08ce1428: 03 01      bsrf	r1  => CALL 0x820ef34
08ce142a: e3 64      mov	r14,r4
08ce142c: 1d fc      flds	fr12,fpul
08ce142e: 5a 00      sts	fpul,r0
08ce1430: 28 7e      add	#40,r14
08ce1432: e3 6f      mov	r14,r15

### FktID=0xcc9  off=0x500c  CDSCLight  vt=0x9236e44 (_ZTVN11CPxyVehicle9CDSCLightE)
  vslots: [0]=0x8cea9c4 [1]=0x8cea978 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce19f4 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce19f4 (160 insns) --
08ce19f4: 86 2f      mov.l	r8,@-r15
08ce19f6: 96 2f      mov.l	r9,@-r15
08ce19f8: c6 2f      mov.l	r12,@-r15
08ce19fa: e6 2f      mov.l	r14,@-r15
08ce19fc: 22 4f      sts.l	pr,@-r15
08ce19fe: 1e c7      mova	0x8ce1a78,r0
08ce1a00: 1d dc      mov.l	0x8ce1a78,r12	! 5916ec  ; =0x5916ec
08ce1a02: 0c 3c      add	r0,r12
08ce1a04: f3 6e      mov	r15,r14
08ce1a06: 43 69      mov	r4,r9
08ce1a08: 53 61      mov	r5,r1
08ce1a0a: 08 71      add	#8,r1
08ce1a0c: 10 61      mov.b	@r1,r1
08ce1a0e: 1c 60      extu.b	r1,r0
08ce1a10: 0c 88      cmp/eq	#12,r0
08ce1a12: 05 8d      bt.s	0x8ce1a20
08ce1a14: 53 68      mov	r5,r8
08ce1a16: 0f 88      cmp/eq	#15,r0
08ce1a18: 1e 89      bt	0x8ce1a58
08ce1a1a: 0b e5      mov	#11,r5
08ce1a1c: 21 a0      bra	0x8ce1a62
08ce1a1e: 09 00      nop
08ce1a20: 16 d1      mov.l	0x8ce1a7c,r1	! 44c5e  ; =0x44c5e
08ce1a22: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1a24: 00 e5      mov	#0,r5
08ce1a26: 83 64      mov	r8,r4
08ce1a28: 93 65      mov	r9,r5
08ce1a2a: 7c 75      add	#124,r5
08ce1a2c: 14 d1      mov.l	0x8ce1a80,r1	! 3eea  ; =0x3eea
08ce1a2e: 03 01      bsrf	r1  => CALL 0x8ce591c
08ce1a30: 03 e6      mov	#3,r6
08ce1a32: 08 20      tst	r0,r0
08ce1a34: 18 8d      bt.s	0x8ce1a68
08ce1a36: 00 e0      mov	#0,r0
08ce1a38: 93 64      mov	r9,r4
08ce1a3a: 12 d1      mov.l	0x8ce1a84,r1	! 44c44  ; =0x44c44
08ce1a3c: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1a3e: 01 e5      mov	#1,r5
08ce1a40: 93 64      mov	r9,r4
08ce1a42: 50 74      add	#80,r4
08ce1a44: 10 d1      mov.l	0x8ce1a88,r1	! ffe7cde2  ; =0xffe7cde2
08ce1a46: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1a48: 93 65      mov	r9,r5
08ce1a4a: 93 64      mov	r9,r4
08ce1a4c: 70 74      add	#112,r4
08ce1a4e: 0f d1      mov.l	0x8ce1a8c,r1	! ffe7cdd8  ; =0xffe7cdd8
08ce1a50: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1a52: 93 65      mov	r9,r5
08ce1a54: 08 a0      bra	0x8ce1a68
08ce1a56: 01 e0      mov	#1,r0
08ce1a58: 0d d1      mov.l	0x8ce1a90,r1	! 4547e  ; =0x4547e
08ce1a5a: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce1a5c: 09 00      nop
08ce1a5e: 03 a0      bra	0x8ce1a68
08ce1a60: 09 00      nop
08ce1a62: 0c d1      mov.l	0x8ce1a94,r1	! 44200  ; =0x44200
08ce1a64: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1a66: 00 e6      mov	#0,r6
08ce1a68: e3 6f      mov	r14,r15
08ce1a6a: 26 4f      lds.l	@r15+,pr
08ce1a6c: f6 6e      mov.l	@r15+,r14
08ce1a6e: f6 6c      mov.l	@r15+,r12
08ce1a70: f6 69      mov.l	@r15+,r9
08ce1a72: 0b 00      rts
08ce1a74: f6 68      mov.l	@r15+,r8
08ce1a76: 09 00      nop
08ce1a78: ec 16      mov.l	r14,@(48,r6)
08ce1a7a: 59 00      .word 0x0059
08ce1a7c: 5e 4c      .word 0x4c5e
08ce1a7e: 04 00      mov.b	r0,@(r0,r0)
08ce1a80: ea 3e      subc	r14,r14
08ce1a82: 00 00      .word 0x0000
08ce1a84: 44 4c      .word 0x4c44
08ce1a86: 04 00      mov.b	r0,@(r0,r0)
08ce1a88: e2 cd      and.b	#226,@(r0,gbr)
08ce1a8a: e7 ff      fmov	fr14,@(r0,r15)
08ce1a8c: d8 cd      and.b	#216,@(r0,gbr)
08ce1a8e: e7 ff      fmov	fr14,@(r0,r15)
08ce1a90: 7e 54      mov.l	@(56,r7),r4
08ce1a92: 04 00      mov.b	r0,@(r0,r0)
08ce1a94: 00 42      shll	r2
08ce1a96: 04 00      mov.b	r0,@(r0,r0)
08ce1a98: 86 2f      mov.l	r8,@-r15
08ce1a9a: 96 2f      mov.l	r9,@-r15
08ce1a9c: c6 2f      mov.l	r12,@-r15
08ce1a9e: e6 2f      mov.l	r14,@-r15
08ce1aa0: 22 4f      sts.l	pr,@-r15
08ce1aa2: 0e c7      mova	0x8ce1adc,r0
08ce1aa4: 0d dc      mov.l	0x8ce1adc,r12	! 591688  ; =0x591688
08ce1aa6: 0c 3c      add	r0,r12
08ce1aa8: f3 6e      mov	r15,r14
08ce1aaa: 43 68      mov	r4,r8
08ce1aac: 0c d1      mov.l	0x8ce1ae0,r1	! 44d1e  ; =0x44d1e
08ce1aae: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce1ab0: 53 69      mov	r5,r9
08ce1ab2: 08 20      tst	r0,r0
08ce1ab4: 07 8f      bf.s	0x8ce1ac6
08ce1ab6: 83 61      mov	r8,r1
08ce1ab8: 83 64      mov	r8,r4
08ce1aba: 02 e5      mov	#2,r5
08ce1abc: 09 d1      mov.l	0x8ce1ae4,r1	! 441a6  ; =0x441a6
08ce1abe: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1ac0: 00 e6      mov	#0,r6
08ce1ac2: 04 a0      bra	0x8ce1ace
08ce1ac4: 09 00      nop
08ce1ac6: 40 71      add	#64,r1
08ce1ac8: 1f 51      mov.l	@(60,r1),r1
08ce1aca: 12 29      mov.l	r1,@r9
08ce1acc: 01 e0      mov	#1,r0
08ce1ace: e3 6f      mov	r14,r15
08ce1ad0: 26 4f      lds.l	@r15+,pr
08ce1ad2: f6 6e      mov.l	@r15+,r14
08ce1ad4: f6 6c      mov.l	@r15+,r12
08ce1ad6: f6 69      mov.l	@r15+,r9
08ce1ad8: 0b 00      rts
08ce1ada: f6 68      mov.l	@r15+,r8
08ce1adc: 88 16      mov.l	r8,@(32,r6)
08ce1ade: 59 00      .word 0x0059
08ce1ae0: 1e 4d      ldc	r13,gbr
08ce1ae2: 04 00      mov.b	r0,@(r0,r0)
08ce1ae4: a6 41      .word 0x41a6
08ce1ae6: 04 00      mov.b	r0,@(r0,r0)
08ce1ae8: 86 2f      mov.l	r8,@-r15
08ce1aea: c6 2f      mov.l	r12,@-r15
08ce1aec: e6 2f      mov.l	r14,@-r15
08ce1aee: cb ff      fmov	fr12,@-r15
08ce1af0: 22 4f      sts.l	pr,@-r15
08ce1af2: 14 c7      mova	0x8ce1b44,r0
08ce1af4: 13 dc      mov.l	0x8ce1b44,r12  ; =0x591620
08ce1af6: 0c 3c      add	r0,r12
08ce1af8: d8 7f      add	#-40,r15
08ce1afa: f3 6e      mov	r15,r14
08ce1afc: 43 68      mov	r4,r8
08ce1afe: e3 64      mov	r14,r4
08ce1b00: 11 d1      mov.l	0x8ce1b48,r1  ; =0x4972a
08ce1b02: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce1b04: ff e5      mov	#-1,r5
08ce1b06: 83 64      mov	r8,r4
08ce1b08: e3 65      mov	r14,r5
08ce1b0a: 10 d1      mov.l	0x8ce1b4c,r1  ; =0x451c4
08ce1b0c: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce1b0e: 01 e6      mov	#1,r6
08ce1b10: 08 20      tst	r0,r0
08ce1b12: 04 8b      bf	0x8ce1b1e
08ce1b14: 0e d1      mov.l	0x8ce1b50,r1  ; =0xff52d41a
08ce1b16: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1b18: e3 64      mov	r14,r4
08ce1b1a: 0b a0      bra	0x8ce1b34
08ce1b1c: 00 e0      mov	#0,r0
08ce1b1e: 83 64      mov	r8,r4
08ce1b20: 0c d1      mov.l	0x8ce1b54,r1  ; =0x45296
08ce1b22: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce1b24: e3 65      mov	r14,r5
08ce1b26: 5a 40      lds	r0,fpul
08ce1b28: 0d fc      fsts	fpul,fr12
08ce1b2a: 0b d1      mov.l	0x8ce1b58,r1  ; =0xff52d404
08ce1b2c: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1b2e: e3 64      mov	r14,r4
08ce1b30: 1d fc      flds	fr12,fpul
08ce1b32: 5a 00      sts	fpul,r0

### FktID=0xccb  off=0x510c  CActualValueTorque  vt=0x9236dbc (_ZTVN11CPxyVehicle18CActualValueTorqueE)
  vslots: [0]=0x8ceaae4 [1]=0x8ceaa98 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce1cc4 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce1cc4 (160 insns) --
08ce1cc4: 86 2f      mov.l	r8,@-r15
08ce1cc6: 96 2f      mov.l	r9,@-r15
08ce1cc8: c6 2f      mov.l	r12,@-r15
08ce1cca: e6 2f      mov.l	r14,@-r15
08ce1ccc: 22 4f      sts.l	pr,@-r15
08ce1cce: 1f c7      mova	0x8ce1d4c,r0
08ce1cd0: 1e dc      mov.l	0x8ce1d4c,r12	! 591418  ; =0x591418
08ce1cd2: 0c 3c      add	r0,r12
08ce1cd4: f3 6e      mov	r15,r14
08ce1cd6: 43 69      mov	r4,r9
08ce1cd8: 53 61      mov	r5,r1
08ce1cda: 08 71      add	#8,r1
08ce1cdc: 10 61      mov.b	@r1,r1
08ce1cde: 1c 60      extu.b	r1,r0
08ce1ce0: 0c 88      cmp/eq	#12,r0
08ce1ce2: 05 8d      bt.s	0x8ce1cf0
08ce1ce4: 53 68      mov	r5,r8
08ce1ce6: 0f 88      cmp/eq	#15,r0
08ce1ce8: 1f 89      bt	0x8ce1d2a
08ce1cea: 0b e5      mov	#11,r5
08ce1cec: 22 a0      bra	0x8ce1d34
08ce1cee: 09 00      nop
08ce1cf0: 17 d1      mov.l	0x8ce1d50,r1	! 4498e  ; =0x4498e
08ce1cf2: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1cf4: 00 e5      mov	#0,r5
08ce1cf6: 83 64      mov	r8,r4
08ce1cf8: 93 65      mov	r9,r5
08ce1cfa: 25 96      mov.w	0x8ce1d48,r6	! 8000  ; =-32768 (0x8000)
08ce1cfc: 25 97      mov.w	0x8ce1d4a,r7	! 7fff  ; =32767 (0x7fff)
08ce1cfe: 15 d1      mov.l	0x8ce1d54,r1	! 49090  ; =0x49090
08ce1d00: 03 01      bsrf	r1  => CALL 0x8d2ad94
08ce1d02: 7c 75      add	#124,r5
08ce1d04: 08 20      tst	r0,r0
08ce1d06: 18 8d      bt.s	0x8ce1d3a
08ce1d08: 00 e0      mov	#0,r0
08ce1d0a: 93 64      mov	r9,r4
08ce1d0c: 12 d1      mov.l	0x8ce1d58,r1	! 44972  ; =0x44972
08ce1d0e: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1d10: 01 e5      mov	#1,r5
08ce1d12: 93 64      mov	r9,r4
08ce1d14: 50 74      add	#80,r4
08ce1d16: 11 d1      mov.l	0x8ce1d5c,r1	! ffe7cb10  ; =0xffe7cb10
08ce1d18: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1d1a: 93 65      mov	r9,r5
08ce1d1c: 93 64      mov	r9,r4
08ce1d1e: 70 74      add	#112,r4
08ce1d20: 0f d1      mov.l	0x8ce1d60,r1	! ffe7cb06  ; =0xffe7cb06
08ce1d22: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1d24: 93 65      mov	r9,r5
08ce1d26: 08 a0      bra	0x8ce1d3a
08ce1d28: 01 e0      mov	#1,r0
08ce1d2a: 0e d1      mov.l	0x8ce1d64,r1	! 451ac  ; =0x451ac
08ce1d2c: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce1d2e: 09 00      nop
08ce1d30: 03 a0      bra	0x8ce1d3a
08ce1d32: 09 00      nop
08ce1d34: 0c d1      mov.l	0x8ce1d68,r1	! 43f2e  ; =0x43f2e
08ce1d36: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1d38: 00 e6      mov	#0,r6
08ce1d3a: e3 6f      mov	r14,r15
08ce1d3c: 26 4f      lds.l	@r15+,pr
08ce1d3e: f6 6e      mov.l	@r15+,r14
08ce1d40: f6 6c      mov.l	@r15+,r12
08ce1d42: f6 69      mov.l	@r15+,r9
08ce1d44: 0b 00      rts
08ce1d46: f6 68      mov.l	@r15+,r8
08ce1d48: 00 80      mov.b	r0,@(0,r0)
08ce1d4a: ff 7f      add	#-1,r15
08ce1d4c: 18 14      mov.l	r1,@(32,r4)
08ce1d4e: 59 00      .word 0x0059
08ce1d50: 8e 49      ldc	r9,r0_bank
08ce1d52: 04 00      mov.b	r0,@(r0,r0)
08ce1d54: 90 90      mov.w	0x8ce1e78,r0  ; =-12014 (0xd112)
08ce1d56: 04 00      mov.b	r0,@(r0,r0)
08ce1d58: 72 49      .word 0x4972
08ce1d5a: 04 00      mov.b	r0,@(r0,r0)
08ce1d5c: 10 cb      or	#16,r0
08ce1d5e: e7 ff      fmov	fr14,@(r0,r15)
08ce1d60: 06 cb      or	#6,r0
08ce1d62: e7 ff      fmov	fr14,@(r0,r15)
08ce1d64: ac 51      mov.l	@(48,r10),r1
08ce1d66: 04 00      mov.b	r0,@(r0,r0)
08ce1d68: 2e 3f      addc	r2,r15
08ce1d6a: 04 00      mov.b	r0,@(r0,r0)
08ce1d6c: 86 2f      mov.l	r8,@-r15
08ce1d6e: 96 2f      mov.l	r9,@-r15
08ce1d70: c6 2f      mov.l	r12,@-r15
08ce1d72: e6 2f      mov.l	r14,@-r15
08ce1d74: 22 4f      sts.l	pr,@-r15
08ce1d76: 0e c7      mova	0x8ce1db0,r0
08ce1d78: 0d dc      mov.l	0x8ce1db0,r12	! 5913b4  ; =0x5913b4
08ce1d7a: 0c 3c      add	r0,r12
08ce1d7c: f3 6e      mov	r15,r14
08ce1d7e: 43 68      mov	r4,r8
08ce1d80: 0c d1      mov.l	0x8ce1db4,r1	! 44a4a  ; =0x44a4a
08ce1d82: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce1d84: 53 69      mov	r5,r9
08ce1d86: 08 20      tst	r0,r0
08ce1d88: 07 8f      bf.s	0x8ce1d9a
08ce1d8a: 83 61      mov	r8,r1
08ce1d8c: 83 64      mov	r8,r4
08ce1d8e: 02 e5      mov	#2,r5
08ce1d90: 09 d1      mov.l	0x8ce1db8,r1	! 43ed2  ; =0x43ed2
08ce1d92: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1d94: 00 e6      mov	#0,r6
08ce1d96: 04 a0      bra	0x8ce1da2
08ce1d98: 09 00      nop
08ce1d9a: 7c 71      add	#124,r1
08ce1d9c: 11 61      mov.w	@r1,r1
08ce1d9e: 11 29      mov.w	r1,@r9
08ce1da0: 01 e0      mov	#1,r0
08ce1da2: e3 6f      mov	r14,r15
08ce1da4: 26 4f      lds.l	@r15+,pr
08ce1da6: f6 6e      mov.l	@r15+,r14
08ce1da8: f6 6c      mov.l	@r15+,r12
08ce1daa: f6 69      mov.l	@r15+,r9
08ce1dac: 0b 00      rts
08ce1dae: f6 68      mov.l	@r15+,r8
08ce1db0: b4 13      mov.l	r11,@(16,r3)
08ce1db2: 59 00      .word 0x0059
08ce1db4: 4a 4a      .word 0x4a4a
08ce1db6: 04 00      mov.b	r0,@(r0,r0)
08ce1db8: d2 3e      cmp/hs	r13,r14
08ce1dba: 04 00      mov.b	r0,@(r0,r0)
08ce1dbc: 86 2f      mov.l	r8,@-r15
08ce1dbe: c6 2f      mov.l	r12,@-r15
08ce1dc0: e6 2f      mov.l	r14,@-r15
08ce1dc2: cb ff      fmov	fr12,@-r15
08ce1dc4: 22 4f      sts.l	pr,@-r15
08ce1dc6: 14 c7      mova	0x8ce1e18,r0
08ce1dc8: 13 dc      mov.l	0x8ce1e18,r12  ; =0x59134c
08ce1dca: 0c 3c      add	r0,r12
08ce1dcc: d8 7f      add	#-40,r15
08ce1dce: f3 6e      mov	r15,r14
08ce1dd0: 43 68      mov	r4,r8
08ce1dd2: e3 64      mov	r14,r4
08ce1dd4: 11 d1      mov.l	0x8ce1e1c,r1  ; =0x49456
08ce1dd6: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce1dd8: ff e5      mov	#-1,r5
08ce1dda: 83 64      mov	r8,r4
08ce1ddc: e3 65      mov	r14,r5
08ce1dde: 10 d1      mov.l	0x8ce1e20,r1  ; =0x44ef0
08ce1de0: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce1de2: 01 e6      mov	#1,r6
08ce1de4: 08 20      tst	r0,r0
08ce1de6: 04 8b      bf	0x8ce1df2
08ce1de8: 0e d1      mov.l	0x8ce1e24,r1  ; =0xff52d146
08ce1dea: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1dec: e3 64      mov	r14,r4
08ce1dee: 0b a0      bra	0x8ce1e08
08ce1df0: 00 e0      mov	#0,r0
08ce1df2: 83 64      mov	r8,r4
08ce1df4: 0c d1      mov.l	0x8ce1e28,r1  ; =0x44fc2
08ce1df6: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce1df8: e3 65      mov	r14,r5
08ce1dfa: 5a 40      lds	r0,fpul
08ce1dfc: 0d fc      fsts	fpul,fr12
08ce1dfe: 0b d1      mov.l	0x8ce1e2c,r1  ; =0xff52d130
08ce1e00: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1e02: e3 64      mov	r14,r4

### FktID=0xccc  off=0x518c  CActualValueMaxTorque  vt=0x9236d78 (_ZTVN11CPxyVehicle21CActualValueMaxTorqueE)
  vslots: [0]=0x8ceab74 [1]=0x8ceab28 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce1e30 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce1e30 (160 insns) --
08ce1e30: 86 2f      mov.l	r8,@-r15
08ce1e32: 96 2f      mov.l	r9,@-r15
08ce1e34: c6 2f      mov.l	r12,@-r15
08ce1e36: e6 2f      mov.l	r14,@-r15
08ce1e38: 22 4f      sts.l	pr,@-r15
08ce1e3a: 1f c7      mova	0x8ce1eb8,r0
08ce1e3c: 1e dc      mov.l	0x8ce1eb8,r12	! 5912ac  ; =0x5912ac
08ce1e3e: 0c 3c      add	r0,r12
08ce1e40: f3 6e      mov	r15,r14
08ce1e42: 43 69      mov	r4,r9
08ce1e44: 53 61      mov	r5,r1
08ce1e46: 08 71      add	#8,r1
08ce1e48: 10 61      mov.b	@r1,r1
08ce1e4a: 1c 60      extu.b	r1,r0
08ce1e4c: 0c 88      cmp/eq	#12,r0
08ce1e4e: 05 8d      bt.s	0x8ce1e5c
08ce1e50: 53 68      mov	r5,r8
08ce1e52: 0f 88      cmp/eq	#15,r0
08ce1e54: 1f 89      bt	0x8ce1e96
08ce1e56: 0b e5      mov	#11,r5
08ce1e58: 22 a0      bra	0x8ce1ea0
08ce1e5a: 09 00      nop
08ce1e5c: 17 d1      mov.l	0x8ce1ebc,r1	! 44822  ; =0x44822
08ce1e5e: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1e60: 00 e5      mov	#0,r5
08ce1e62: 83 64      mov	r8,r4
08ce1e64: 93 65      mov	r9,r5
08ce1e66: 25 96      mov.w	0x8ce1eb4,r6	! f800  ; =-2048 (0xf800)
08ce1e68: 25 97      mov.w	0x8ce1eb6,r7	! 7ff  ; =2047 (0x7ff)
08ce1e6a: 15 d1      mov.l	0x8ce1ec0,r1	! 48f24  ; =0x48f24
08ce1e6c: 03 01      bsrf	r1  => CALL 0x8d2ad94
08ce1e6e: 7c 75      add	#124,r5
08ce1e70: 08 20      tst	r0,r0
08ce1e72: 18 8d      bt.s	0x8ce1ea6
08ce1e74: 00 e0      mov	#0,r0
08ce1e76: 93 64      mov	r9,r4
08ce1e78: 12 d1      mov.l	0x8ce1ec4,r1	! 44806  ; =0x44806
08ce1e7a: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1e7c: 01 e5      mov	#1,r5
08ce1e7e: 93 64      mov	r9,r4
08ce1e80: 50 74      add	#80,r4
08ce1e82: 11 d1      mov.l	0x8ce1ec8,r1	! ffe7c9a4  ; =0xffe7c9a4
08ce1e84: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1e86: 93 65      mov	r9,r5
08ce1e88: 93 64      mov	r9,r4
08ce1e8a: 70 74      add	#112,r4
08ce1e8c: 0f d1      mov.l	0x8ce1ecc,r1	! ffe7c99a  ; =0xffe7c99a
08ce1e8e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1e90: 93 65      mov	r9,r5
08ce1e92: 08 a0      bra	0x8ce1ea6
08ce1e94: 01 e0      mov	#1,r0
08ce1e96: 0e d1      mov.l	0x8ce1ed0,r1	! 45040  ; =0x45040
08ce1e98: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce1e9a: 09 00      nop
08ce1e9c: 03 a0      bra	0x8ce1ea6
08ce1e9e: 09 00      nop
08ce1ea0: 0c d1      mov.l	0x8ce1ed4,r1	! 43dc2  ; =0x43dc2
08ce1ea2: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1ea4: 00 e6      mov	#0,r6
08ce1ea6: e3 6f      mov	r14,r15
08ce1ea8: 26 4f      lds.l	@r15+,pr
08ce1eaa: f6 6e      mov.l	@r15+,r14
08ce1eac: f6 6c      mov.l	@r15+,r12
08ce1eae: f6 69      mov.l	@r15+,r9
08ce1eb0: 0b 00      rts
08ce1eb2: f6 68      mov.l	@r15+,r8
08ce1eb4: 00 f8      fadd	fr0,fr8
08ce1eb6: ff 07      mac.l	@r15+,@r7+
08ce1eb8: ac 12      mov.l	r10,@(48,r2)
08ce1eba: 59 00      .word 0x0059
08ce1ebc: 22 48      sts.l	pr,@-r8
08ce1ebe: 04 00      mov.b	r0,@(r0,r0)
08ce1ec0: 24 8f      bf.s	0x8ce1f0c
08ce1ec2: 04 00      mov.b	r0,@(r0,r0)
08ce1ec4: 06 48      lds.l	@r8+,mach
08ce1ec6: 04 00      mov.b	r0,@(r0,r0)
08ce1ec8: a4 c9      and	#164,r0
08ce1eca: e7 ff      fmov	fr14,@(r0,r15)
08ce1ecc: 9a c9      and	#154,r0
08ce1ece: e7 ff      fmov	fr14,@(r0,r15)
08ce1ed0: 40 50      mov.l	@(0,r4),r0
08ce1ed2: 04 00      mov.b	r0,@(r0,r0)
08ce1ed4: c2 3d      cmp/hs	r12,r13
08ce1ed6: 04 00      mov.b	r0,@(r0,r0)
08ce1ed8: 86 2f      mov.l	r8,@-r15
08ce1eda: 96 2f      mov.l	r9,@-r15
08ce1edc: c6 2f      mov.l	r12,@-r15
08ce1ede: e6 2f      mov.l	r14,@-r15
08ce1ee0: 22 4f      sts.l	pr,@-r15
08ce1ee2: 0e c7      mova	0x8ce1f1c,r0
08ce1ee4: 0d dc      mov.l	0x8ce1f1c,r12	! 591248  ; =0x591248
08ce1ee6: 0c 3c      add	r0,r12
08ce1ee8: f3 6e      mov	r15,r14
08ce1eea: 43 68      mov	r4,r8
08ce1eec: 0c d1      mov.l	0x8ce1f20,r1	! 448de  ; =0x448de
08ce1eee: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce1ef0: 53 69      mov	r5,r9
08ce1ef2: 08 20      tst	r0,r0
08ce1ef4: 07 8f      bf.s	0x8ce1f06
08ce1ef6: 83 61      mov	r8,r1
08ce1ef8: 83 64      mov	r8,r4
08ce1efa: 02 e5      mov	#2,r5
08ce1efc: 09 d1      mov.l	0x8ce1f24,r1	! 43d66  ; =0x43d66
08ce1efe: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce1f00: 00 e6      mov	#0,r6
08ce1f02: 04 a0      bra	0x8ce1f0e
08ce1f04: 09 00      nop
08ce1f06: 40 71      add	#64,r1
08ce1f08: 1f 51      mov.l	@(60,r1),r1
08ce1f0a: 12 29      mov.l	r1,@r9
08ce1f0c: 01 e0      mov	#1,r0
08ce1f0e: e3 6f      mov	r14,r15
08ce1f10: 26 4f      lds.l	@r15+,pr
08ce1f12: f6 6e      mov.l	@r15+,r14
08ce1f14: f6 6c      mov.l	@r15+,r12
08ce1f16: f6 69      mov.l	@r15+,r9
08ce1f18: 0b 00      rts
08ce1f1a: f6 68      mov.l	@r15+,r8
08ce1f1c: 48 12      mov.l	r4,@(32,r2)
08ce1f1e: 59 00      .word 0x0059
08ce1f20: de 48      ldc	r8,r5_bank
08ce1f22: 04 00      mov.b	r0,@(r0,r0)
08ce1f24: 66 3d      cmp/hi	r6,r13
08ce1f26: 04 00      mov.b	r0,@(r0,r0)
08ce1f28: 86 2f      mov.l	r8,@-r15
08ce1f2a: c6 2f      mov.l	r12,@-r15
08ce1f2c: e6 2f      mov.l	r14,@-r15
08ce1f2e: cb ff      fmov	fr12,@-r15
08ce1f30: 22 4f      sts.l	pr,@-r15
08ce1f32: 14 c7      mova	0x8ce1f84,r0
08ce1f34: 13 dc      mov.l	0x8ce1f84,r12  ; =0x5911e0
08ce1f36: 0c 3c      add	r0,r12
08ce1f38: d8 7f      add	#-40,r15
08ce1f3a: f3 6e      mov	r15,r14
08ce1f3c: 43 68      mov	r4,r8
08ce1f3e: e3 64      mov	r14,r4
08ce1f40: 11 d1      mov.l	0x8ce1f88,r1  ; =0x492ea
08ce1f42: 03 01      bsrf	r1  => CALL 0x8d2b230
08ce1f44: ff e5      mov	#-1,r5
08ce1f46: 83 64      mov	r8,r4
08ce1f48: e3 65      mov	r14,r5
08ce1f4a: 10 d1      mov.l	0x8ce1f8c,r1  ; =0x44d84
08ce1f4c: 03 01      bsrf	r1  => CALL 0x8d26cd4
08ce1f4e: 01 e6      mov	#1,r6
08ce1f50: 08 20      tst	r0,r0
08ce1f52: 04 8b      bf	0x8ce1f5e
08ce1f54: 0e d1      mov.l	0x8ce1f90,r1  ; =0xff52cfda
08ce1f56: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1f58: e3 64      mov	r14,r4
08ce1f5a: 0b a0      bra	0x8ce1f74
08ce1f5c: 00 e0      mov	#0,r0
08ce1f5e: 83 64      mov	r8,r4
08ce1f60: 0c d1      mov.l	0x8ce1f94,r1  ; =0x44e56
08ce1f62: 03 01      bsrf	r1  => CALL 0x8d26dbc
08ce1f64: e3 65      mov	r14,r5
08ce1f66: 5a 40      lds	r0,fpul
08ce1f68: 0d fc      fsts	fpul,fr12
08ce1f6a: 0b d1      mov.l	0x8ce1f98,r1  ; =0xff52cfc4
08ce1f6c: 03 01      bsrf	r1  => CALL 0x820ef34
08ce1f6e: e3 64      mov	r14,r4

### FktID=0xccd  off=0x520c  CSwitchClutch  vt=0x9236d34 (_ZTVN11CPxyVehicle13CSwitchClutchE)
  vslots: [0]=0x8ceac04 [1]=0x8ceabb8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce1f9c [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce1f9c (160 insns) --
08ce1f9c: 86 2f      mov.l	r8,@-r15
08ce1f9e: 96 2f      mov.l	r9,@-r15
08ce1fa0: c6 2f      mov.l	r12,@-r15
08ce1fa2: e6 2f      mov.l	r14,@-r15
08ce1fa4: 22 4f      sts.l	pr,@-r15
08ce1fa6: 1e c7      mova	0x8ce2020,r0
08ce1fa8: 1d dc      mov.l	0x8ce2020,r12	! 591144  ; =0x591144
08ce1faa: 0c 3c      add	r0,r12
08ce1fac: f3 6e      mov	r15,r14
08ce1fae: 43 69      mov	r4,r9
08ce1fb0: 53 61      mov	r5,r1
08ce1fb2: 08 71      add	#8,r1
08ce1fb4: 10 61      mov.b	@r1,r1
08ce1fb6: 1c 60      extu.b	r1,r0
08ce1fb8: 0c 88      cmp/eq	#12,r0
08ce1fba: 05 8d      bt.s	0x8ce1fc8
08ce1fbc: 53 68      mov	r5,r8
08ce1fbe: 0f 88      cmp/eq	#15,r0
08ce1fc0: 1e 89      bt	0x8ce2000
08ce1fc2: 0b e5      mov	#11,r5
08ce1fc4: 21 a0      bra	0x8ce200a
08ce1fc6: 09 00      nop
08ce1fc8: 16 d1      mov.l	0x8ce2024,r1	! 446b6  ; =0x446b6
08ce1fca: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1fcc: 00 e5      mov	#0,r5
08ce1fce: 83 64      mov	r8,r4
08ce1fd0: 93 65      mov	r9,r5
08ce1fd2: 7c 75      add	#124,r5
08ce1fd4: 14 d1      mov.l	0x8ce2028,r1	! 39ca  ; =0x39ca
08ce1fd6: 03 01      bsrf	r1  => CALL 0x8ce59a4
08ce1fd8: 03 e6      mov	#3,r6
08ce1fda: 08 20      tst	r0,r0
08ce1fdc: 18 8d      bt.s	0x8ce2010
08ce1fde: 00 e0      mov	#0,r0
08ce1fe0: 93 64      mov	r9,r4
08ce1fe2: 12 d1      mov.l	0x8ce202c,r1	! 4469c  ; =0x4469c
08ce1fe4: 03 01      bsrf	r1  => CALL 0x8d26684
08ce1fe6: 01 e5      mov	#1,r5
08ce1fe8: 93 64      mov	r9,r4
08ce1fea: 50 74      add	#80,r4
08ce1fec: 10 d1      mov.l	0x8ce2030,r1	! ffe7c83a  ; =0xffe7c83a
08ce1fee: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1ff0: 93 65      mov	r9,r5
08ce1ff2: 93 64      mov	r9,r4
08ce1ff4: 70 74      add	#112,r4
08ce1ff6: 0f d1      mov.l	0x8ce2034,r1	! ffe7c830  ; =0xffe7c830
08ce1ff8: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce1ffa: 93 65      mov	r9,r5
08ce1ffc: 08 a0      bra	0x8ce2010
08ce1ffe: 01 e0      mov	#1,r0
08ce2000: 0d d1      mov.l	0x8ce2038,r1	! 44ed6  ; =0x44ed6
08ce2002: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce2004: 09 00      nop
08ce2006: 03 a0      bra	0x8ce2010
08ce2008: 09 00      nop
08ce200a: 0c d1      mov.l	0x8ce203c,r1	! 43c58  ; =0x43c58
08ce200c: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce200e: 00 e6      mov	#0,r6
08ce2010: e3 6f      mov	r14,r15
08ce2012: 26 4f      lds.l	@r15+,pr
08ce2014: f6 6e      mov.l	@r15+,r14
08ce2016: f6 6c      mov.l	@r15+,r12
08ce2018: f6 69      mov.l	@r15+,r9
08ce201a: 0b 00      rts
08ce201c: f6 68      mov.l	@r15+,r8
08ce201e: 09 00      nop
08ce2020: 44 11      mov.l	r4,@(16,r1)
08ce2022: 59 00      .word 0x0059
08ce2024: b6 46      .word 0x46b6
08ce2026: 04 00      mov.b	r0,@(r0,r0)
08ce2028: ca 39      subc	r12,r9
08ce202a: 00 00      .word 0x0000
08ce202c: 9c 46      shad	r9,r6
08ce202e: 04 00      mov.b	r0,@(r0,r0)
08ce2030: 3a c8      tst	#58,r0
08ce2032: e7 ff      fmov	fr14,@(r0,r15)
08ce2034: 30 c8      tst	#48,r0
08ce2036: e7 ff      fmov	fr14,@(r0,r15)
08ce2038: d6 4e      .word 0x4ed6
08ce203a: 04 00      mov.b	r0,@(r0,r0)
08ce203c: 58 3c      sub	r5,r12
08ce203e: 04 00      mov.b	r0,@(r0,r0)
08ce2040: 86 2f      mov.l	r8,@-r15
08ce2042: 96 2f      mov.l	r9,@-r15
08ce2044: c6 2f      mov.l	r12,@-r15
08ce2046: e6 2f      mov.l	r14,@-r15
08ce2048: 22 4f      sts.l	pr,@-r15
08ce204a: 0e c7      mova	0x8ce2084,r0
08ce204c: 0d dc      mov.l	0x8ce2084,r12	! 5910e0  ; =0x5910e0
08ce204e: 0c 3c      add	r0,r12
08ce2050: f3 6e      mov	r15,r14
08ce2052: 43 68      mov	r4,r8
08ce2054: 0c d1      mov.l	0x8ce2088,r1	! 44776  ; =0x44776
08ce2056: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce2058: 53 69      mov	r5,r9
08ce205a: 08 20      tst	r0,r0
08ce205c: 07 8f      bf.s	0x8ce206e
08ce205e: 83 61      mov	r8,r1
08ce2060: 83 64      mov	r8,r4
08ce2062: 02 e5      mov	#2,r5
08ce2064: 09 d1      mov.l	0x8ce208c,r1	! 43bfe  ; =0x43bfe
08ce2066: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce2068: 00 e6      mov	#0,r6
08ce206a: 04 a0      bra	0x8ce2076
08ce206c: 09 00      nop
08ce206e: 7c 71      add	#124,r1
08ce2070: 10 61      mov.b	@r1,r1
08ce2072: 10 29      mov.b	r1,@r9
08ce2074: 01 e0      mov	#1,r0
08ce2076: e3 6f      mov	r14,r15
08ce2078: 26 4f      lds.l	@r15+,pr
08ce207a: f6 6e      mov.l	@r15+,r14
08ce207c: f6 6c      mov.l	@r15+,r12
08ce207e: f6 69      mov.l	@r15+,r9
08ce2080: 0b 00      rts
08ce2082: f6 68      mov.l	@r15+,r8
08ce2084: e0 10      mov.l	r14,@(0,r0)
08ce2086: 59 00      .word 0x0059
08ce2088: 76 47      .word 0x4776
08ce208a: 04 00      mov.b	r0,@(r0,r0)
08ce208c: fe 3b      addc	r15,r11
08ce208e: 04 00      mov.b	r0,@(r0,r0)
08ce2090: 86 2f      mov.l	r8,@-r15
08ce2092: 96 2f      mov.l	r9,@-r15
08ce2094: c6 2f      mov.l	r12,@-r15
08ce2096: e6 2f      mov.l	r14,@-r15
08ce2098: 22 4f      sts.l	pr,@-r15
08ce209a: 0e c7      mova	0x8ce20d4,r0
08ce209c: 0d dc      mov.l	0x8ce20d4,r12	! 591090  ; =0x591090
08ce209e: 0c 3c      add	r0,r12
08ce20a0: f3 6e      mov	r15,r14
08ce20a2: 43 68      mov	r4,r8
08ce20a4: 0c d1      mov.l	0x8ce20d8,r1	! 44726  ; =0x44726
08ce20a6: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce20a8: 53 69      mov	r5,r9
08ce20aa: 08 20      tst	r0,r0
08ce20ac: 07 8f      bf.s	0x8ce20be
08ce20ae: 83 61      mov	r8,r1
08ce20b0: 83 64      mov	r8,r4
08ce20b2: 02 e5      mov	#2,r5
08ce20b4: 09 d1      mov.l	0x8ce20dc,r1  ; =0x43bae
08ce20b6: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce20b8: 00 e6      mov	#0,r6
08ce20ba: 04 a0      bra	0x8ce20c6
08ce20bc: 09 00      nop
08ce20be: 7d 71      add	#125,r1
08ce20c0: 10 61      mov.b	@r1,r1
08ce20c2: 10 29      mov.b	r1,@r9
08ce20c4: 01 e0      mov	#1,r0
08ce20c6: e3 6f      mov	r14,r15
08ce20c8: 26 4f      lds.l	@r15+,pr
08ce20ca: f6 6e      mov.l	@r15+,r14
08ce20cc: f6 6c      mov.l	@r15+,r12
08ce20ce: f6 69      mov.l	@r15+,r9
08ce20d0: 0b 00      rts
08ce20d2: f6 68      mov.l	@r15+,r8
08ce20d4: 90 10      mov.l	r9,@(0,r0)
08ce20d6: 59 00      .word 0x0059
08ce20d8: 26 47      lds.l	@r7+,pr
08ce20da: 04 00      mov.b	r0,@(r0,r0)

### FktID=0xcce  off=0x528c  CBrakePressure  vt=0x9236cf0 (_ZTVN11CPxyVehicle14CBrakePressureE)
  vslots: [0]=0x8ceac94 [1]=0x8ceac48 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce21f4 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce21f4 (160 insns) --
08ce21f4: 86 2f      mov.l	r8,@-r15
08ce21f6: 96 2f      mov.l	r9,@-r15
08ce21f8: c6 2f      mov.l	r12,@-r15
08ce21fa: e6 2f      mov.l	r14,@-r15
08ce21fc: 22 4f      sts.l	pr,@-r15
08ce21fe: 29 c7      mova	0x8ce22a4,r0
08ce2200: 28 dc      mov.l	0x8ce22a4,r12	! 590ec0  ; =0x590ec0
08ce2202: 0c 3c      add	r0,r12
08ce2204: f3 6e      mov	r15,r14
08ce2206: 43 69      mov	r4,r9
08ce2208: 53 61      mov	r5,r1
08ce220a: 08 71      add	#8,r1
08ce220c: 10 61      mov.b	@r1,r1
08ce220e: 1c 60      extu.b	r1,r0
08ce2210: 0c 88      cmp/eq	#12,r0
08ce2212: 05 8d      bt.s	0x8ce2220
08ce2214: 53 68      mov	r5,r8
08ce2216: 0f 88      cmp/eq	#15,r0
08ce2218: 35 89      bt	0x8ce2286
08ce221a: 0b e5      mov	#11,r5
08ce221c: 38 a0      bra	0x8ce2290
08ce221e: 09 00      nop
08ce2220: 21 d1      mov.l	0x8ce22a8,r1	! 4445e  ; =0x4445e
08ce2222: 03 01      bsrf	r1  => CALL 0x8d26684
08ce2224: 00 e5      mov	#0,r5
08ce2226: 83 64      mov	r8,r4
08ce2228: 93 65      mov	r9,r5
08ce222a: 20 d1      mov.l	0x8ce22ac,r1	! 488e0  ; =0x488e0
08ce222c: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce222e: 7c 75      add	#124,r5
08ce2230: 08 20      tst	r0,r0
08ce2232: 30 8d      bt.s	0x8ce2296
08ce2234: 00 e0      mov	#0,r0
08ce2236: 83 64      mov	r8,r4
08ce2238: 93 65      mov	r9,r5
08ce223a: 1d d1      mov.l	0x8ce22b0,r1	! 488d0  ; =0x488d0
08ce223c: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce223e: 7d 75      add	#125,r5
08ce2240: 08 20      tst	r0,r0
08ce2242: 28 8d      bt.s	0x8ce2296
08ce2244: 00 e0      mov	#0,r0
08ce2246: 83 64      mov	r8,r4
08ce2248: 93 65      mov	r9,r5
08ce224a: 1a d1      mov.l	0x8ce22b4,r1	! 488c0  ; =0x488c0
08ce224c: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce224e: 7e 75      add	#126,r5
08ce2250: 08 20      tst	r0,r0
08ce2252: 20 8d      bt.s	0x8ce2296
08ce2254: 00 e0      mov	#0,r0
08ce2256: 83 64      mov	r8,r4
08ce2258: 93 65      mov	r9,r5
08ce225a: 17 d1      mov.l	0x8ce22b8,r1	! 488b0  ; =0x488b0
08ce225c: 03 01      bsrf	r1  => CALL 0x8d2ab10
08ce225e: 7f 75      add	#127,r5
08ce2260: 08 20      tst	r0,r0
08ce2262: 18 8d      bt.s	0x8ce2296
08ce2264: 00 e0      mov	#0,r0
08ce2266: 93 64      mov	r9,r4
08ce2268: 14 d1      mov.l	0x8ce22bc,r1	! 44416  ; =0x44416
08ce226a: 03 01      bsrf	r1  => CALL 0x8d26684
08ce226c: 01 e5      mov	#1,r5
08ce226e: 93 64      mov	r9,r4
08ce2270: 50 74      add	#80,r4
08ce2272: 13 d1      mov.l	0x8ce22c0,r1	! ffe7c5b4  ; =0xffe7c5b4
08ce2274: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce2276: 93 65      mov	r9,r5
08ce2278: 93 64      mov	r9,r4
08ce227a: 70 74      add	#112,r4
08ce227c: 11 d1      mov.l	0x8ce22c4,r1	! ffe7c5aa  ; =0xffe7c5aa
08ce227e: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce2280: 93 65      mov	r9,r5
08ce2282: 08 a0      bra	0x8ce2296
08ce2284: 01 e0      mov	#1,r0
08ce2286: 10 d1      mov.l	0x8ce22c8,r1	! 44c50  ; =0x44c50
08ce2288: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce228a: 09 00      nop
08ce228c: 03 a0      bra	0x8ce2296
08ce228e: 09 00      nop
08ce2290: 0e d1      mov.l	0x8ce22cc,r1	! 439d2  ; =0x439d2
08ce2292: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce2294: 00 e6      mov	#0,r6
08ce2296: e3 6f      mov	r14,r15
08ce2298: 26 4f      lds.l	@r15+,pr
08ce229a: f6 6e      mov.l	@r15+,r14
08ce229c: f6 6c      mov.l	@r15+,r12
08ce229e: f6 69      mov.l	@r15+,r9
08ce22a0: 0b 00      rts
08ce22a2: f6 68      mov.l	@r15+,r8
08ce22a4: c0 0e      .word 0x0ec0
08ce22a6: 59 00      .word 0x0059
08ce22a8: 5e 44      .word 0x445e
08ce22aa: 04 00      mov.b	r0,@(r0,r0)
08ce22ac: e0 88      cmp/eq	#-32,r0
08ce22ae: 04 00      mov.b	r0,@(r0,r0)
08ce22b0: d0 88      cmp/eq	#-48,r0
08ce22b2: 04 00      mov.b	r0,@(r0,r0)
08ce22b4: c0 88      cmp/eq	#-64,r0
08ce22b6: 04 00      mov.b	r0,@(r0,r0)
08ce22b8: b0 88      cmp/eq	#-80,r0
08ce22ba: 04 00      mov.b	r0,@(r0,r0)
08ce22bc: 16 44      lds.l	@r4+,macl
08ce22be: 04 00      mov.b	r0,@(r0,r0)
08ce22c0: b4 c5      mov.w	@(360,gbr),r0
08ce22c2: e7 ff      fmov	fr14,@(r0,r15)
08ce22c4: aa c5      mov.w	@(340,gbr),r0
08ce22c6: e7 ff      fmov	fr14,@(r0,r15)
08ce22c8: 50 4c      .word 0x4c50
08ce22ca: 04 00      mov.b	r0,@(r0,r0)
08ce22cc: d2 39      cmp/hs	r13,r9
08ce22ce: 04 00      mov.b	r0,@(r0,r0)
08ce22d0: 86 2f      mov.l	r8,@-r15
08ce22d2: 96 2f      mov.l	r9,@-r15
08ce22d4: c6 2f      mov.l	r12,@-r15
08ce22d6: e6 2f      mov.l	r14,@-r15
08ce22d8: 22 4f      sts.l	pr,@-r15
08ce22da: 0e c7      mova	0x8ce2314,r0
08ce22dc: 0d dc      mov.l	0x8ce2314,r12	! 590e50  ; =0x590e50
08ce22de: 0c 3c      add	r0,r12
08ce22e0: f3 6e      mov	r15,r14
08ce22e2: 43 68      mov	r4,r8
08ce22e4: 0c d1      mov.l	0x8ce2318,r1	! 444e6  ; =0x444e6
08ce22e6: 03 01      bsrf	r1  => CALL 0x8d267d0
08ce22e8: 53 69      mov	r5,r9
08ce22ea: 08 20      tst	r0,r0
08ce22ec: 07 8f      bf.s	0x8ce22fe
08ce22ee: 83 61      mov	r8,r1
08ce22f0: 83 64      mov	r8,r4
08ce22f2: 02 e5      mov	#2,r5
08ce22f4: 09 d1      mov.l	0x8ce231c,r1	! 4396e  ; =0x4396e
08ce22f6: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce22f8: 00 e6      mov	#0,r6
08ce22fa: 04 a0      bra	0x8ce2306
08ce22fc: 09 00      nop
08ce22fe: 40 71      add	#64,r1
08ce2300: 1f 51      mov.l	@(60,r1),r1
08ce2302: 12 29      mov.l	r1,@r9
08ce2304: 01 e0      mov	#1,r0
08ce2306: e3 6f      mov	r14,r15
08ce2308: 26 4f      lds.l	@r15+,pr
08ce230a: f6 6e      mov.l	@r15+,r14
08ce230c: f6 6c      mov.l	@r15+,r12
08ce230e: f6 69      mov.l	@r15+,r9
08ce2310: 0b 00      rts
08ce2312: f6 68      mov.l	@r15+,r8
08ce2314: 50 0e      .word 0x0e50
08ce2316: 59 00      .word 0x0059
08ce2318: e6 44      .word 0x44e6
08ce231a: 04 00      mov.b	r0,@(r0,r0)
08ce231c: 6e 39      addc	r6,r9
08ce231e: 04 00      mov.b	r0,@(r0,r0)
08ce2320: 86 2f      mov.l	r8,@-r15
08ce2322: c6 2f      mov.l	r12,@-r15
08ce2324: e6 2f      mov.l	r14,@-r15
08ce2326: cb ff      fmov	fr12,@-r15
08ce2328: 22 4f      sts.l	pr,@-r15
08ce232a: 14 c7      mova	0x8ce237c,r0
08ce232c: 13 dc      mov.l	0x8ce237c,r12  ; =0x590de8
08ce232e: 0c 3c      add	r0,r12
08ce2330: d8 7f      add	#-40,r15
08ce2332: f3 6e      mov	r15,r14

### FktID=0xccf  off=0x530c  CContactBrakepedalDME  vt=0x9236cac (_ZTVN11CPxyVehicle21CContactBrakepedalDMEE)
  vslots: [0]=0x8cead24 [1]=0x8ceacd8 [2]=0x8d26634 [3]=0x8d25a04 [4]=0x8d25bc4 [5]=0x8d25bd8 [6]=0x8ce2394 [7]=0x8d25c18 [8]=0x8d25c28 [9]=0x8d270e8 [10]=0x8d2712c [11]=0x8d26060 [12]=0x8d26e90 [13]=0x8d26b54
  -- slot[6] @ 0x8ce2394 (160 insns) --
08ce2394: 86 2f      mov.l	r8,@-r15
08ce2396: 96 2f      mov.l	r9,@-r15
08ce2398: c6 2f      mov.l	r12,@-r15
08ce239a: e6 2f      mov.l	r14,@-r15
08ce239c: 22 4f      sts.l	pr,@-r15
08ce239e: 1e c7      mova	0x8ce2418,r0
08ce23a0: 1d dc      mov.l	0x8ce2418,r12	! 590d4c  ; =0x590d4c
08ce23a2: 0c 3c      add	r0,r12
08ce23a4: f3 6e      mov	r15,r14
08ce23a6: 43 69      mov	r4,r9
08ce23a8: 53 61      mov	r5,r1
08ce23aa: 08 71      add	#8,r1
08ce23ac: 10 61      mov.b	@r1,r1
08ce23ae: 1c 60      extu.b	r1,r0
08ce23b0: 0c 88      cmp/eq	#12,r0
08ce23b2: 05 8d      bt.s	0x8ce23c0
08ce23b4: 53 68      mov	r5,r8
08ce23b6: 0f 88      cmp/eq	#15,r0
08ce23b8: 1e 89      bt	0x8ce23f8
08ce23ba: 0b e5      mov	#11,r5
08ce23bc: 21 a0      bra	0x8ce2402
08ce23be: 09 00      nop
08ce23c0: 16 d1      mov.l	0x8ce241c,r1	! 442be  ; =0x442be
08ce23c2: 03 01      bsrf	r1  => CALL 0x8d26684
08ce23c4: 00 e5      mov	#0,r5
08ce23c6: 83 64      mov	r8,r4
08ce23c8: 93 65      mov	r9,r5
08ce23ca: 7c 75      add	#124,r5
08ce23cc: 14 d1      mov.l	0x8ce2420,r1	! 3616  ; =0x3616
08ce23ce: 03 01      bsrf	r1  => CALL 0x8ce59e8
08ce23d0: 07 e6      mov	#7,r6
08ce23d2: 08 20      tst	r0,r0
08ce23d4: 18 8d      bt.s	0x8ce2408
08ce23d6: 00 e0      mov	#0,r0
08ce23d8: 93 64      mov	r9,r4
08ce23da: 12 d1      mov.l	0x8ce2424,r1	! 442a4  ; =0x442a4
08ce23dc: 03 01      bsrf	r1  => CALL 0x8d26684
08ce23de: 01 e5      mov	#1,r5
08ce23e0: 93 64      mov	r9,r4
08ce23e2: 50 74      add	#80,r4
08ce23e4: 10 d1      mov.l	0x8ce2428,r1	! ffe7c442  ; =0xffe7c442
08ce23e6: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce23e8: 93 65      mov	r9,r5
08ce23ea: 93 64      mov	r9,r4
08ce23ec: 70 74      add	#112,r4
08ce23ee: 0f d1      mov.l	0x8ce242c,r1	! ffe7c438  ; =0xffe7c438
08ce23f0: 03 01      bsrf	r1  => CALL 0x8b5e82c
08ce23f2: 93 65      mov	r9,r5
08ce23f4: 08 a0      bra	0x8ce2408
08ce23f6: 01 e0      mov	#1,r0
08ce23f8: 0d d1      mov.l	0x8ce2430,r1	! 44ade  ; =0x44ade
08ce23fa: 03 01      bsrf	r1  => CALL 0x8d26edc
08ce23fc: 09 00      nop
08ce23fe: 03 a0      bra	0x8ce2408
08ce2400: 09 00      nop
08ce2402: 0c d1      mov.l	0x8ce2434,r1	! 43860  ; =0x43860
08ce2404: 03 01      bsrf	r1  => CALL 0x8d25c68
08ce2406: 00 e6      mov	#0,r6
08ce2408: e3 6f      mov	r14,r15
08ce240a: 26 4f      lds.l	@r15+,pr
08ce240c: f6 6e      mov.l	@r15+,r14
08ce240e: f6 6c      mov.l	@r15+,r12
08ce2410: f6 69      mov.l	@r15+,r9
08ce2412: 0b 00      rts
08ce2414: f6 68      mov.l	@r15+,r8
08ce2416: 09 00      nop
08ce2418: 4c 0d      mov.b	@(r0,r4),r13
08ce241a: 59 00      .word 0x0059
08ce241c: be 42      ldc	r2,r3_bank
08ce241e: 04 00      mov.b	r0,@(r0,r0)
08ce2420: 16 36      cmp/hi	r1,r6
08ce2422: 00 00      .word 0x0000
08ce2424: a4 42      .word 0x42a4
08ce2426: 04 00      mov.b	r0,@(r0,r0)
08ce2428: 42 c4      mov.b	@(66,gbr),r0
08ce242a: e7 ff      fmov	fr14,@(r0,r15)
08ce242c: 38 c4      mov.b	@(56,gbr),r0
08ce242e: e7 ff      fmov	fr14,@(r0,r15)
08ce2430: de 4a      ldc	r10,r5_bank
08ce2432: 04 00      mov.b	r0,@(r0,r0)
08ce2434: 60 38      cmp/eq	r6,r8
08ce2436: 04 00      mov.b	r0,@(r0,r0)
08ce2438: c6 2f      mov.l	r12,@-r15
08ce243a: e6 2f      mov.l	r14,@-r15
08ce243c: 22 4f      sts.l	pr,@-r15
08ce243e: 07 c7      mova	0x8ce245c,r0
08ce2440: 06 dc      mov.l	0x8ce245c,r12	! 590d08  ; =0x590d08
08ce2442: 0c 3c      add	r0,r12
08ce2444: f3 6e      mov	r15,r14
08ce2446: 63 67      mov	r6,r7
08ce2448: 5c 65      extu.b	r5,r5
08ce244a: 05 d1      mov.l	0x8ce2460,r1	! 4833c  ; =0x4833c
08ce244c: 03 01      bsrf	r1  => CALL 0x8d2a78c
08ce244e: 00 e6      mov	#0,r6
08ce2450: e3 6f      mov	r14,r15
08ce2452: 26 4f      lds.l	@r15+,pr
08ce2454: f6 6e      mov.l	@r15+,r14
08ce2456: 0b 00      rts
08ce2458: f6 6c      mov.l	@r15+,r12
08ce245a: 09 00      nop
08ce245c: 08 0d      .word 0x0d08
08ce245e: 59 00      .word 0x0059
08ce2460: 3c 83      .word 0x833c
08ce2462: 04 00      mov.b	r0,@(r0,r0)
08ce2464: c6 2f      mov.l	r12,@-r15
08ce2466: e6 2f      mov.l	r14,@-r15
08ce2468: 22 4f      sts.l	pr,@-r15
08ce246a: 07 c7      mova	0x8ce2488,r0
08ce246c: 06 dc      mov.l	0x8ce2488,r12	! 590cdc  ; =0x590cdc
08ce246e: 0c 3c      add	r0,r12
08ce2470: f3 6e      mov	r15,r14
08ce2472: 63 67      mov	r6,r7
08ce2474: 5c 65      extu.b	r5,r5
08ce2476: 05 d1      mov.l	0x8ce248c,r1	! 48310  ; =0x48310
08ce2478: 03 01      bsrf	r1  => CALL 0x8d2a78c
08ce247a: 00 e6      mov	#0,r6
08ce247c: e3 6f      mov	r14,r15
08ce247e: 26 4f      lds.l	@r15+,pr
08ce2480: f6 6e      mov.l	@r15+,r14
08ce2482: 0b 00      rts
08ce2484: f6 6c      mov.l	@r15+,r12
08ce2486: 09 00      nop
08ce2488: dc 0c      mov.b	@(r0,r13),r12
08ce248a: 59 00      .word 0x0059
08ce248c: 10 83      .word 0x8310
08ce248e: 04 00      mov.b	r0,@(r0,r0)
08ce2490: c6 2f      mov.l	r12,@-r15
08ce2492: e6 2f      mov.l	r14,@-r15
08ce2494: 22 4f      sts.l	pr,@-r15
08ce2496: 07 c7      mova	0x8ce24b4,r0
08ce2498: 06 dc      mov.l	0x8ce24b4,r12	! 590cb0  ; =0x590cb0
08ce249a: 0c 3c      add	r0,r12
08ce249c: f3 6e      mov	r15,r14
08ce249e: 63 67      mov	r6,r7
08ce24a0: 5c 65      extu.b	r5,r5
08ce24a2: 05 d1      mov.l	0x8ce24b8,r1	! 482e4  ; =0x482e4
08ce24a4: 03 01      bsrf	r1  => CALL 0x8d2a78c
08ce24a6: 00 e6      mov	#0,r6
08ce24a8: e3 6f      mov	r14,r15
08ce24aa: 26 4f      lds.l	@r15+,pr
08ce24ac: f6 6e      mov.l	@r15+,r14
08ce24ae: 0b 00      rts
08ce24b0: f6 6c      mov.l	@r15+,r12
08ce24b2: 09 00      nop
08ce24b4: b0 0c      .word 0x0cb0
08ce24b6: 59 00      .word 0x0059
08ce24b8: e4 82      .word 0x82e4
08ce24ba: 04 00      mov.b	r0,@(r0,r0)
08ce24bc: c6 2f      mov.l	r12,@-r15
08ce24be: e6 2f      mov.l	r14,@-r15
08ce24c0: 22 4f      sts.l	pr,@-r15
08ce24c2: 07 c7      mova	0x8ce24e0,r0
08ce24c4: 06 dc      mov.l	0x8ce24e0,r12  ; =0x590c84
08ce24c6: 0c 3c      add	r0,r12
08ce24c8: f3 6e      mov	r15,r14
08ce24ca: 63 67      mov	r6,r7
08ce24cc: 5c 65      extu.b	r5,r5
08ce24ce: 05 d1      mov.l	0x8ce24e4,r1  ; =0x482b8
08ce24d0: 03 01      bsrf	r1  => CALL 0x8d2a78c
08ce24d2: 00 e6      mov	#0,r6
