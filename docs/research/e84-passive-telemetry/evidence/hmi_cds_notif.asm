=== CSvcFunctionProxy_8d25a04 ===
08d25a04: 86 2f      mov.l	r8,@-r15
08d25a06: 96 2f      mov.l	r9,@-r15
08d25a08: c6 2f      mov.l	r12,@-r15
08d25a0a: e6 2f      mov.l	r14,@-r15
08d25a0c: 22 4f      sts.l	pr,@-r15
08d25a0e: 13 c7      mova	0x8d25a5c,r0
08d25a10: 12 dc      mov.l	0x8d25a5c,r12	! 54d708  ; =0x54d708
08d25a12: 0c 3c      add	r0,r12
08d25a14: f3 6e      mov	r15,r14
08d25a16: 43 68      mov	r4,r8
08d25a18: 63 69      mov	r6,r9
08d25a1a: 55 14      mov.l	r5,@(20,r4)
08d25a1c: 43 61      mov	r4,r1
08d25a1e: 1c 71      add	#28,r1
08d25a20: 78 27      tst	r7,r7
08d25a22: 13 8d      bt.s	0x8d25a4c
08d25a24: 61 21      mov.w	r6,@r1
08d25a26: 58 25      tst	r5,r5
08d25a28: 09 8f      bf.s	0x8d25a3e
08d25a2a: c3 64      mov	r12,r4
08d25a2c: 0c d1      mov.l	0x8d25a60,r1	! ffeb7edc  ; =0xffeb7edc
08d25a2e: 1c 34      add	r1,r4
08d25a30: 0c d1      mov.l	0x8d25a64,r1	! ffeb7ef0  ; =0xffeb7ef0
08d25a32: c3 65      mov	r12,r5
08d25a34: 1c 35      add	r1,r5
08d25a36: 48 e6      mov	#72,r6
08d25a38: 0b d1      mov.l	0x8d25a68,r1	! 5bf16  ; =0x5bf16
08d25a3a: 03 01      bsrf	r1  => CALL 0x8d81954
08d25a3c: 00 e7      mov	#0,r7
08d25a3e: 85 54      mov.l	@(20,r8),r4
08d25a40: 48 24      tst	r4,r4
08d25a42: 03 8d      bt.s	0x8d25a4c
08d25a44: 93 65      mov	r9,r5
08d25a46: 09 d1      mov.l	0x8d25a6c,r1	! ffffcb94  ; =0xffffcb94
08d25a48: 03 01      bsrf	r1  => CALL 0x8d225e0
08d25a4a: 83 66      mov	r8,r6
08d25a4c: e3 6f      mov	r14,r15
08d25a4e: 26 4f      lds.l	@r15+,pr
08d25a50: f6 6e      mov.l	@r15+,r14
08d25a52: f6 6c      mov.l	@r15+,r12
08d25a54: f6 69      mov.l	@r15+,r9
08d25a56: 0b 00      rts
08d25a58: f6 68      mov.l	@r15+,r8
08d25a5a: 09 00      nop
08d25a5c: 08 d7      mov.l	0x8d25a80,r7	! 21185145  ; =0x21185145
08d25a5e: 54 00      mov.b	r5,@(r0,r0)
08d25a60: dc 7e      add	#-36,r14
08d25a62: eb ff      fmov	fr14,@-r15
08d25a64: f0 7e      add	#-16,r14
08d25a66: eb ff      fmov	fr14,@-r15
08d25a68: 16 bf      bsr	0x8d25898
08d25a6a: 05 00      mov.w	r0,@(r0,r0)
08d25a6c: 94 cb      or	#148,r0
08d25a6e: ff ff      .word 0xffff
08d25a70: 86 2f      mov.l	r8,@-r15
08d25a72: c6 2f      mov.l	r12,@-r15
08d25a74: e6 2f      mov.l	r14,@-r15
08d25a76: 22 4f      sts.l	pr,@-r15
08d25a78: 13 c7      mova	0x8d25ac8,r0
08d25a7a: 13 dc      mov.l	0x8d25ac8,r12  ; =0x54d69c
08d25a7c: 0c 3c      add	r0,r12
08d25a7e: f3 6e      mov	r15,r14
08d25a80: 45 51      mov.l	@(20,r4),r1
08d25a82: 18 21      tst	r1,r1
08d25a84: 0a 8f      bf.s	0x8d25a9c
08d25a86: 43 68      mov	r4,r8
08d25a88: 10 d1      mov.l	0x8d25acc,r1  ; =0xffeb7edc
08d25a8a: c3 64      mov	r12,r4
08d25a8c: 1c 34      add	r1,r4
08d25a8e: 10 d1      mov.l	0x8d25ad0,r1  ; =0xffeb7ef0
08d25a90: c3 65      mov	r12,r5
08d25a92: 1c 35      add	r1,r5
08d25a94: 54 e6      mov	#84,r6
08d25a96: 0f d1      mov.l	0x8d25ad4,r1  ; =0x5beb8
08d25a98: 03 01      bsrf	r1  => CALL 0x8d81954
08d25a9a: 00 e7      mov	#0,r7
08d25a9c: 85 54      mov.l	@(20,r8),r4
08d25a9e: 48 24      tst	r4,r4
=== CSvcFunctionProxy_8d26b54 ===
08d26b54: 86 2f      mov.l	r8,@-r15
08d26b56: 96 2f      mov.l	r9,@-r15
08d26b58: a6 2f      mov.l	r10,@-r15
08d26b5a: b6 2f      mov.l	r11,@-r15
08d26b5c: c6 2f      mov.l	r12,@-r15
08d26b5e: d6 2f      mov.l	r13,@-r15
08d26b60: e6 2f      mov.l	r14,@-r15
08d26b62: cb ff      fmov	fr12,@-r15
08d26b64: 22 4f      sts.l	pr,@-r15
08d26b66: 46 c7      mova	0x8d26c80,r0
08d26b68: 45 dc      mov.l	0x8d26c80,r12  ; =0x54c4e4
08d26b6a: 0c 3c      add	r0,r12
08d26b6c: e8 7f      add	#-24,r15
08d26b6e: f3 6e      mov	r15,r14
08d26b70: 45 51      mov.l	@(20,r4),r1
08d26b72: 18 21      tst	r1,r1
08d26b74: 06 8f      bf.s	0x8d26b84
08d26b76: 43 6b      mov	r4,r11
08d26b78: 04 e5      mov	#4,r5
08d26b7a: 42 d1      mov.l	0x8d26c84,r1  ; =0xfffff0e8
08d26b7c: 03 01      bsrf	r1  => CALL 0x8d25c68
08d26b7e: 00 e6      mov	#0,r6
08d26b80: 71 a0      bra	0x8d26c66
08d26b82: 18 7e      add	#24,r14
08d26b84: 40 71      add	#64,r1
08d26b86: 16 50      mov.l	@(24,r1),r0
08d26b88: 02 88      cmp/eq	#2,r0
08d26b8a: 6b 8f      bf.s	0x8d26c64
08d26b8c: 01 e0      mov	#1,r0
08d26b8e: 3e d1      mov.l	0x8d26c88,r1  ; =0xfdb4
08d26b90: 03 01      bsrf	r1  => CALL 0x8d36948
08d26b92: e3 64      mov	r14,r4
08d26b94: b3 61      mov	r11,r1
08d26b96: 1c 71      add	#28,r1
08d26b98: 11 65      mov.w	@r1,r5
08d26b9a: e3 64      mov	r14,r4
08d26b9c: 3b d1      mov.l	0x8d26c8c,r1  ; =0x58da0
08d26b9e: 03 01      bsrf	r1  => CALL 0x8d7f942
08d26ba0: 5d 65      extu.w	r5,r5
08d26ba2: b5 54      mov.l	@(20,r11),r4
08d26ba4: 48 24      tst	r4,r4
08d26ba6: 08 8d      bt.s	0x8d26bba
08d26ba8: 00 ed      mov	#0,r13
08d26baa: 39 d0      mov.l	0x8d26c90,r0  ; =0x132a0
08d26bac: ce 05      mov.l	@(r0,r12),r5
08d26bae: 39 d0      mov.l	0x8d26c94,r0  ; =0xf634
08d26bb0: ce 06      mov.l	@(r0,r12),r6
08d26bb2: 39 d1      mov.l	0x8d26c98,r1  ; =0xff4cef20
08d26bb4: 03 01      bsrf	r1  => CALL __dynamic_cast
08d26bb6: 00 e7      mov	#0,r7
08d26bb8: 03 6d      mov	r0,r13
08d26bba: d8 2d      tst	r13,r13
08d26bbc: 0d 8f      bf.s	0x8d26bda
08d26bbe: b3 61      mov	r11,r1
08d26bc0: b3 64      mov	r11,r4
08d26bc2: 04 e5      mov	#4,r5
08d26bc4: 35 d1      mov.l	0x8d26c9c,r1  ; =0xfffff09e
08d26bc6: 03 01      bsrf	r1  => CALL 0x8d25c68
08d26bc8: 00 e6      mov	#0,r6
08d26bca: 5a 40      lds	r0,fpul
08d26bcc: 0d fc      fsts	fpul,fr12
08d26bce: 34 d1      mov.l	0x8d26ca0,r1  ; =0xff4cfdf4
08d26bd0: 03 01      bsrf	r1  => CALL 0x81f69c8
08d26bd2: e3 64      mov	r14,r4
08d26bd4: 1d fc      flds	fr12,fpul
08d26bd6: 45 a0      bra	0x8d26c64
08d26bd8: 5a 00      sts	fpul,r0
08d26bda: 40 71      add	#64,r1
08d26bdc: 1a 50      mov.l	@(40,r1),r0
08d26bde: ff 88      cmp/eq	#-1,r0
08d26be0: 12 89      bt	0x8d26c08
08d26be2: 00 e9      mov	#0,r9
08d26be4: 2f d0      mov.l	0x8d26ca4,r0  ; =0x63c0
08d26be6: ce 08      mov.l	@(r0,r12),r8
08d26be8: f8 7f      add	#-8,r15
08d26bea: 2f d1      mov.l	0x8d26ca8,r1  ; =0xff4d74cc
08d26bec: 03 01      bsrf	r1  => CALL 0x81fe0bc
08d26bee: 00 e4      mov	#0,r4
08d26bf0: b3 61      mov	r11,r1
08d26bf2: 68 71      add	#104,r1
08d26bf4: 12 2f      mov.l	r1,@r15
08d26bf6: 00 e1      mov	#0,r1
08d26bf8: 11 1f      mov.l	r1,@(4,r15)
08d26bfa: 03 64      mov	r0,r4
08d26bfc: b3 65      mov	r11,r5
08d26bfe: 83 66      mov	r8,r6
=== CSvcFunctionProxy_8d26e90 ===
08d26e90: 86 2f      mov.l	r8,@-r15
08d26e92: c6 2f      mov.l	r12,@-r15
08d26e94: e6 2f      mov.l	r14,@-r15
08d26e96: 22 4f      sts.l	pr,@-r15
08d26e98: 0d c7      mova	0x8d26ed0,r0
08d26e9a: 0d dc      mov.l	0x8d26ed0,r12	! 54c294  ; =0x54c294
08d26e9c: 0c 3c      add	r0,r12
08d26e9e: f3 6e      mov	r15,r14
08d26ea0: 43 68      mov	r4,r8
08d26ea2: 0c d1      mov.l	0x8d26ed4,r1	! fffffc7c  ; =0xfffffc7c
08d26ea4: 03 01      bsrf	r1  => CALL 0x8d26b24
08d26ea6: 50 74      add	#80,r4
08d26ea8: 08 20      tst	r0,r0
08d26eaa: 0b 89      bt	0x8d26ec4
08d26eac: 83 64      mov	r8,r4
08d26eae: 0a d1      mov.l	0x8d26ed8,r1	! fffff7d0  ; =0xfffff7d0
08d26eb0: 03 01      bsrf	r1  => CALL 0x8d26684
08d26eb2: 00 e5      mov	#0,r5
08d26eb4: 82 61      mov.l	@r8,r1
08d26eb6: 1e 50      mov.l	@(56,r1),r0
08d26eb8: 0b 40      jsr	@r0
08d26eba: 83 64      mov	r8,r4
08d26ebc: 82 61      mov.l	@r8,r1
08d26ebe: 1d 50      mov.l	@(52,r1),r0
08d26ec0: 0b 40      jsr	@r0
08d26ec2: 83 64      mov	r8,r4
08d26ec4: e3 6f      mov	r14,r15
08d26ec6: 26 4f      lds.l	@r15+,pr
08d26ec8: f6 6e      mov.l	@r15+,r14
08d26eca: f6 6c      mov.l	@r15+,r12
08d26ecc: 0b 00      rts
08d26ece: f6 68      mov.l	@r15+,r8
08d26ed0: 94 c2      mov.l	r0,@(592,gbr)
08d26ed2: 54 00      mov.b	r5,@(r0,r0)
08d26ed4: 7c fc      fmov	fr7,fr12
08d26ed6: ff ff      .word 0xffff
08d26ed8: d0 f7      fadd	fr13,fr7
08d26eda: ff ff      .word 0xffff
08d26edc: 86 2f      mov.l	r8,@-r15
08d26ede: 96 2f      mov.l	r9,@-r15
08d26ee0: a6 2f      mov.l	r10,@-r15
08d26ee2: b6 2f      mov.l	r11,@-r15
08d26ee4: c6 2f      mov.l	r12,@-r15
08d26ee6: d6 2f      mov.l	r13,@-r15
08d26ee8: e6 2f      mov.l	r14,@-r15
08d26eea: 22 4f      sts.l	pr,@-r15
08d26eec: 0b c7      mova	0x8d26f1c,r0
08d26eee: 0b dc      mov.l	0x8d26f1c,r12	! 54c248  ; =0x54c248
08d26ef0: 0c 3c      add	r0,r12
08d26ef2: c4 7f      add	#-60,r15
08d26ef4: f3 6e      mov	r15,r14
08d26ef6: 43 6b      mov	r4,r11
08d26ef8: 53 61      mov	r5,r1
08d26efa: 08 71      add	#8,r1
08d26efc: 10 61      mov.b	@r1,r1
08d26efe: 1c 61      extu.b	r1,r1
08d26f00: 13 62      mov	r1,r2
08d26f02: f7 72      add	#-9,r2
08d26f04: 06 e1      mov	#6,r1
08d26f06: 16 32      cmp/hi	r1,r2
08d26f08: 02 8f      bf.s	0x8d26f10
08d26f0a: 53 68      mov	r5,r8
08d26f0c: aa a0      bra	0x8d27064
08d26f0e: b3 64      mov	r11,r4
08d26f10: 03 c7      mova	0x8d26f20,r0
08d26f12: 2c 32      add	r2,r2
08d26f14: 2d 01      mov.w	@(r0,r2),r1
08d26f16: 23 01      braf	r1
08d26f18: 09 00      nop
08d26f1a: 09 00      nop
08d26f1c: 48 c2      mov.l	r0,@(288,gbr)
08d26f1e: 54 00      mov.b	r5,@(r0,r0)
08d26f20: 84 00      mov.b	r8,@(r0,r0)
08d26f22: 1a 01      sts	macl,r1
08d26f24: 3e 01      mov.l	@(r0,r3),r1
08d26f26: 48 01      .word 0x0148
08d26f28: 48 01      .word 0x0148
08d26f2a: 14 00      mov.b	r1,@(r0,r0)
08d26f2c: 18 00      sett
08d26f2e: 9f a0      bra	0x8d27070
08d26f30: 01 e0      mov	#1,r0
08d26f32: e3 69      mov	r14,r9
08d26f34: 04 79      add	#4,r9
08d26f36: 54 d1      mov.l	0x8d27088,r1  ; =0xfa0c
08d26f38: 03 01      bsrf	r1  => CALL 0x8d36948
08d26f3a: 93 64      mov	r9,r4
08d26f3c: 83 64      mov	r8,r4
08d26f3e: 53 d1      mov.l	0x8d2708c,r1  ; =0x3bcc
=== CSvcFunctionProxy_8d270e8 ===
08d270e8: 86 2f      mov.l	r8,@-r15
08d270ea: c6 2f      mov.l	r12,@-r15
08d270ec: e6 2f      mov.l	r14,@-r15
08d270ee: 22 4f      sts.l	pr,@-r15
08d270f0: 0c c7      mova	0x8d27124,r0
08d270f2: 0c dc      mov.l	0x8d27124,r12	! 54c040  ; =0x54c040
08d270f4: 0c 3c      add	r0,r12
08d270f6: f3 6e      mov	r15,r14
08d270f8: 43 68      mov	r4,r8
08d270fa: 0b d1      mov.l	0x8d27128,r1	! fffffa24  ; =0xfffffa24
08d270fc: 03 01      bsrf	r1  => CALL 0x8d26b24
08d270fe: 50 74      add	#80,r4
08d27100: 08 20      tst	r0,r0
08d27102: 07 8d      bt.s	0x8d27114
08d27104: 83 62      mov	r8,r2
08d27106: 40 72      add	#64,r2
08d27108: 0a 91      mov.w	0x8d27120,r1	! 3e80  ; =16000 (0x3e80)
08d2710a: 1b 12      mov.l	r1,@(44,r2)
08d2710c: 82 61      mov.l	@r8,r1
08d2710e: 1d 50      mov.l	@(52,r1),r0
08d27110: 0b 40      jsr	@r0
08d27112: 83 64      mov	r8,r4
08d27114: e3 6f      mov	r14,r15
08d27116: 26 4f      lds.l	@r15+,pr
08d27118: f6 6e      mov.l	@r15+,r14
08d2711a: f6 6c      mov.l	@r15+,r12
08d2711c: 0b 00      rts
08d2711e: f6 68      mov.l	@r15+,r8
08d27120: 80 3e      cmp/eq	r8,r14
08d27122: 09 00      nop
08d27124: 40 c0      mov.b	r0,@(64,gbr)
08d27126: 54 00      mov.b	r5,@(r0,r0)
08d27128: 24 fa      fcmp/eq	fr2,fr10
08d2712a: ff ff      .word 0xffff
08d2712c: c6 2f      mov.l	r12,@-r15
08d2712e: e6 2f      mov.l	r14,@-r15
08d27130: 22 4f      sts.l	pr,@-r15
08d27132: 06 c7      mova	0x8d2714c,r0
08d27134: 05 dc      mov.l	0x8d2714c,r12	! 54c018  ; =0x54c018
08d27136: 0c 3c      add	r0,r12
08d27138: f3 6e      mov	r15,r14
08d2713a: 05 d1      mov.l	0x8d27150,r1	! fffff544  ; =0xfffff544
08d2713c: 03 01      bsrf	r1  => CALL 0x8d26684
08d2713e: 00 e5      mov	#0,r5
08d27140: e3 6f      mov	r14,r15
08d27142: 26 4f      lds.l	@r15+,pr
08d27144: f6 6e      mov.l	@r15+,r14
08d27146: 0b 00      rts
08d27148: f6 6c      mov.l	@r15+,r12
08d2714a: 09 00      nop
08d2714c: 18 c0      mov.b	r0,@(24,gbr)
08d2714e: 54 00      mov.b	r5,@(r0,r0)
08d27150: 44 f5      fcmp/eq	fr4,fr5
08d27152: ff ff      .word 0xffff
08d27154: 86 2f      mov.l	r8,@-r15
08d27156: 96 2f      mov.l	r9,@-r15
08d27158: a6 2f      mov.l	r10,@-r15
08d2715a: b6 2f      mov.l	r11,@-r15
08d2715c: c6 2f      mov.l	r12,@-r15
08d2715e: e6 2f      mov.l	r14,@-r15
08d27160: 22 4f      sts.l	pr,@-r15
08d27162: 39 c7      mova	0x8d27248,r0
08d27164: 38 dc      mov.l	0x8d27248,r12  ; =0x54bf1c
08d27166: 0c 3c      add	r0,r12
08d27168: fc 7f      add	#-4,r15
08d2716a: f3 6e      mov	r15,r14
08d2716c: 43 6b      mov	r4,r11
08d2716e: e3 64      mov	r14,r4
08d27170: 36 d0      mov.l	0x8d2724c,r0  ; =0x13840
08d27172: 37 d1      mov.l	0x8d27250,r1  ; =0xff4cd2a0
08d27174: 03 01      bsrf	r1  => CALL _ZN15OTF_CppScopeUseC1EPK17tagOTF_ScopeEntry
08d27176: ce 05      mov.l	@(r0,r12),r5
08d27178: b3 62      mov	r11,r2
08d2717a: 40 72      add	#64,r2
08d2717c: ff e1      mov	#-1,r1
08d2717e: 1a 12      mov.l	r1,@(40,r2)
=== TSimpleProp_EngineSpeed_onEvent_8e0929a ===
08e0929a: 86 2f      mov.l	r8,@-r15
08e0929c: e6 2f      mov.l	r14,@-r15
08e0929e: 22 4f      sts.l	pr,@-r15
08e092a0: f3 6e      mov	r15,r14
08e092a2: 47 51      mov.l	@(28,r4),r1
08e092a4: 18 21      tst	r1,r1
08e092a6: 0a 8d      bt.s	0x8e092be
08e092a8: 43 68      mov	r4,r8
08e092aa: 42 61      mov.l	@r4,r1
08e092ac: 17 50      mov.l	@(28,r1),r0
08e092ae: 0b 40      jsr	@r0
08e092b0: 09 00      nop
08e092b2: 08 20      tst	r0,r0
08e092b4: 03 89      bt	0x8e092be
08e092b6: 82 61      mov.l	@r8,r1
08e092b8: 18 51      mov.l	@(32,r1),r1
08e092ba: 0b 41      jsr	@r1
08e092bc: 83 64      mov	r8,r4
08e092be: e3 6f      mov	r14,r15
08e092c0: 26 4f      lds.l	@r15+,pr
08e092c2: f6 6e      mov.l	@r15+,r14
08e092c4: 0b 00      rts
08e092c6: f6 68      mov.l	@r15+,r8
08e092c8: 86 2f      mov.l	r8,@-r15
08e092ca: 96 2f      mov.l	r9,@-r15
08e092cc: a6 2f      mov.l	r10,@-r15
08e092ce: b6 2f      mov.l	r11,@-r15
08e092d0: c6 2f      mov.l	r12,@-r15
08e092d2: e6 2f      mov.l	r14,@-r15
08e092d4: 22 4f      sts.l	pr,@-r15
08e092d6: 16 c7      mova	0x8e09330,r0
08e092d8: 15 dc      mov.l	0x8e09330,r12	! 469e34  ; =0x469e34
08e092da: 0c 3c      add	r0,r12
08e092dc: f3 6e      mov	r15,r14
08e092de: 15 d0      mov.l	0x8e09334,r0	! 3418  ; =0x3418
08e092e0: ce 01      mov.l	@(r0,r12),r1
08e092e2: 08 71      add	#8,r1
08e092e4: 12 24      mov.l	r1,@r4
08e092e6: 47 51      mov.l	@(28,r4),r1
08e092e8: 18 21      tst	r1,r1
08e092ea: 15 8d      bt.s	0x8e09318
08e092ec: 43 6b      mov	r4,r11
08e092ee: 12 d0      mov.l	0x8e09338,r0	! 9d58  ; =0x9d58
08e092f0: ce 0a      mov.l	@(r0,r12),r10
08e092f2: 12 d1      mov.l	0x8e0933c,r1	! ffffff90  ; =0xffffff90
08e092f4: 03 01      bsrf	r1  => CALL 0x8e09288
08e092f6: 00 e9      mov	#0,r9
08e092f8: 03 64      mov	r0,r4
08e092fa: 70 74      add	#112,r4
08e092fc: b3 65      mov	r11,r5
08e092fe: a3 66      mov	r10,r6
08e09300: 0f d1      mov.l	0x8e09340,r1	! ffffff5e  ; =0xffffff5e
08e09302: 03 01      bsrf	r1  => CALL 0x8e09264
08e09304: 93 67      mov	r9,r7
08e09306: 0f d1      mov.l	0x8e09344,r1	! ffffff7c  ; =0xffffff7c
08e09308: 03 01      bsrf	r1  => CALL 0x8e09288
08e0930a: b3 64      mov	r11,r4
08e0930c: 03 64      mov	r0,r4
08e0930e: b3 65      mov	r11,r5
08e09310: a3 66      mov	r10,r6
08e09312: 0d d1      mov.l	0x8e09348,r1	! ffffff24  ; =0xffffff24
08e09314: 03 01      bsrf	r1  => CALL 0x8e0923c
08e09316: 93 67      mov	r9,r7
08e09318: 0c d1      mov.l	0x8e0934c,r1	! ffff0ba6  ; =0xffff0ba6
08e0931a: 03 01      bsrf	r1  => CALL 0x8df9ec4
08e0931c: b3 64      mov	r11,r4
08e0931e: e3 6f      mov	r14,r15
08e09320: 26 4f      lds.l	@r15+,pr
08e09322: f6 6e      mov.l	@r15+,r14
08e09324: f6 6c      mov.l	@r15+,r12
08e09326: f6 6b      mov.l	@r15+,r11
08e09328: f6 6a      mov.l	@r15+,r10
08e0932a: f6 69      mov.l	@r15+,r9
08e0932c: 0b 00      rts
08e0932e: f6 68      mov.l	@r15+,r8
08e09330: 34 9e      mov.w	0x8e0939c,r14  ; =20258 (0x4f22)
08e09332: 46 00      mov.l	r4,@(r0,r0)
08e09334: 18 34      sub	r1,r4
08e09336: 00 00      .word 0x0000
08e09338: 58 9d      mov.w	0x8e093ec,r13  ; =27894 (0x6cf6)
08e0933a: 00 00      .word 0x0000
08e0933c: 90 ff      fadd	fr9,fr15
08e0933e: ff ff      .word 0xffff
08e09340: 5e ff      fmac	fr0,fr5,fr15
08e09342: ff ff      .word 0xffff
08e09344: 7c ff      fmov	fr7,fr15
08e09346: ff ff      .word 0xffff
08e09348: 24 ff      fcmp/eq	fr2,fr15
08e0934a: ff ff      .word 0xffff
08e0934c: a6 0b      mov.l	r10,@(r0,r11)
08e0934e: ff ff      .word 0xffff
08e09350: 86 2f      mov.l	r8,@-r15
08e09352: c6 2f      mov.l	r12,@-r15
08e09354: e6 2f      mov.l	r14,@-r15
08e09356: 22 4f      sts.l	pr,@-r15
08e09358: 09 c7      mova	0x8e09380,r0
08e0935a: 09 dc      mov.l	0x8e09380,r12  ; =0x469de4
08e0935c: 0c 3c      add	r0,r12
08e0935e: f3 6e      mov	r15,r14
=== Cds_8df9da0 ===
08df9da0: 86 2f      mov.l	r8,@-r15
08df9da2: c6 2f      mov.l	r12,@-r15
08df9da4: e6 2f      mov.l	r14,@-r15
08df9da6: 22 4f      sts.l	pr,@-r15
08df9da8: 0a c7      mova	0x8df9dd4,r0
08df9daa: 0a dc      mov.l	0x8df9dd4,r12	! 479390  ; =0x479390
08df9dac: 0c 3c      add	r0,r12
08df9dae: f3 6e      mov	r15,r14
08df9db0: 43 68      mov	r4,r8
08df9db2: 09 d0      mov.l	0x8df9dd8,r0	! b770  ; =0xb770
08df9db4: ce 01      mov.l	@(r0,r12),r1
08df9db6: 08 71      add	#8,r1
08df9db8: 12 24      mov.l	r1,@r4
08df9dba: 08 d1      mov.l	0x8df9ddc,r1	! ff401798  ; =0xff401798
08df9dbc: 03 01      bsrf	r1  => CALL 0x81fb558
08df9dbe: 04 74      add	#4,r4
08df9dc0: 07 d1      mov.l	0x8df9de0,r1	! ffff5f16  ; =0xffff5f16
08df9dc2: 03 01      bsrf	r1  => CALL 0x8defcdc
08df9dc4: 83 64      mov	r8,r4
08df9dc6: e3 6f      mov	r14,r15
08df9dc8: 26 4f      lds.l	@r15+,pr
08df9dca: f6 6e      mov.l	@r15+,r14
08df9dcc: f6 6c      mov.l	@r15+,r12
08df9dce: 0b 00      rts
08df9dd0: f6 68      mov.l	@r15+,r8
08df9dd2: 09 00      nop
08df9dd4: 90 93      mov.w	0x8df9ef8,r3	! 6483  ; =25731 (0x6483)
08df9dd6: 47 00      mul.l	r4,r0
08df9dd8: 70 b7      bsr	0x8dfacbc
08df9dda: 00 00      .word 0x0000
08df9ddc: 98 17      mov.l	r9,@(32,r7)
08df9dde: 40 ff      fadd	fr4,fr15
08df9de0: 16 5f      mov.l	@(24,r1),r15
08df9de2: ff ff      .word 0xffff
08df9de4: c6 2f      mov.l	r12,@-r15
08df9de6: e6 2f      mov.l	r14,@-r15
08df9de8: 22 4f      sts.l	pr,@-r15
08df9dea: 0a c7      mova	0x8df9e14,r0
08df9dec: 09 dc      mov.l	0x8df9e14,r12	! 479350  ; =0x479350
08df9dee: 0c 3c      add	r0,r12
08df9df0: f3 6e      mov	r15,r14
08df9df2: 09 d0      mov.l	0x8df9e18,r0	! 3fbc  ; =0x3fbc
08df9df4: ce 01      mov.l	@(r0,r12),r1
08df9df6: 08 71      add	#8,r1
08df9df8: 12 24      mov.l	r1,@r4
08df9dfa: 08 d0      mov.l	0x8df9e1c,r0	! b770  ; =0xb770
08df9dfc: ce 01      mov.l	@(r0,r12),r1
08df9dfe: 08 71      add	#8,r1
08df9e00: 12 24      mov.l	r1,@r4
08df9e02: 07 d1      mov.l	0x8df9e20,r1	! ff40ec20  ; =0xff40ec20
08df9e04: 03 01      bsrf	r1  => CALL 0x8208a28
08df9e06: 04 74      add	#4,r4
08df9e08: e3 6f      mov	r14,r15
08df9e0a: 26 4f      lds.l	@r15+,pr
08df9e0c: f6 6e      mov.l	@r15+,r14
08df9e0e: 0b 00      rts
08df9e10: f6 6c      mov.l	@r15+,r12
08df9e12: 09 00      nop
08df9e14: 50 93      mov.w	0x8df9eb8,r3	! 92ac  ; =-27988 (0x92ac)
08df9e16: 47 00      mul.l	r4,r0
08df9e18: bc 3f      add	r11,r15
08df9e1a: 00 00      .word 0x0000
08df9e1c: 70 b7      bsr	0x8dfad00
08df9e1e: 00 00      .word 0x0000
08df9e20: 20 ec      mov	#32,r12
08df9e22: 40 ff      fadd	fr4,fr15
08df9e24: 86 2f      mov.l	r8,@-r15
08df9e26: 96 2f      mov.l	r9,@-r15
08df9e28: c6 2f      mov.l	r12,@-r15
08df9e2a: e6 2f      mov.l	r14,@-r15
08df9e2c: 22 4f      sts.l	pr,@-r15
08df9e2e: 14 c7      mova	0x8df9e80,r0
08df9e30: 13 dc      mov.l	0x8df9e80,r12	! 4792e4  ; =0x4792e4
08df9e32: 0c 3c      add	r0,r12
08df9e34: f3 6e      mov	r15,r14
08df9e36: 43 69      mov	r4,r9
08df9e38: 12 d1      mov.l	0x8df9e84,r1	! ffff  ; =0xffff
08df9e3a: 10 35      cmp/eq	r1,r5
08df9e3c: 29 01      movt	r1
08df9e3e: 43 60      mov	r4,r0
08df9e40: 01 88      cmp/eq	#1,r0
08df9e42: 29 02      movt	r2
08df9e44: 29 21      and	r2,r1
08df9e46: 18 21      tst	r1,r1
08df9e48: 06 8d      bt.s	0x8df9e58
08df9e4a: 53 68      mov	r5,r8
08df9e4c: 0e d1      mov.l	0x8df9e88,r1	! 8f0ec  ; =0x8f0ec
08df9e4e: c3 64      mov	r12,r4
08df9e50: 1c 34      add	r1,r4
08df9e52: 0e d1      mov.l	0x8df9e8c,r1	! c8  ; =0xc8
08df9e54: 03 01      bsrf	r1  => CALL 0x8df9f20
08df9e56: 09 00      nop
08df9e58: 0a d1      mov.l	0x8df9e84,r1	! ffff  ; =0xffff
08df9e5a: 10 38      cmp/eq	r1,r8
08df9e5c: 29 01      movt	r1
08df9e5e: 98 29      tst	r9,r9
08df9e60: 29 02      movt	r2
08df9e62: 29 21      and	r2,r1
08df9e64: 18 21      tst	r1,r1
08df9e66: 04 89      bt	0x8df9e72
08df9e68: c3 64      mov	r12,r4
08df9e6a: 07 d1      mov.l	0x8df9e88,r1	! 8f0ec  ; =0x8f0ec
08df9e6c: 08 d0      mov.l	0x8df9e90,r0	! 22  ; =0x22
08df9e6e: 03 00      bsrf	r0  => CALL 0x8df9e94
08df9e70: 1c 34      add	r1,r4
08df9e72: e3 6f      mov	r14,r15
08df9e74: 26 4f      lds.l	@r15+,pr
08df9e76: f6 6e      mov.l	@r15+,r14
08df9e78: f6 6c      mov.l	@r15+,r12
08df9e7a: f6 69      mov.l	@r15+,r9
08df9e7c: 0b 00      rts
08df9e7e: f6 68      mov.l	@r15+,r8
08df9e80: e4 92      mov.w	0x8dfa04c,r2  ; =462 (0x1ce)
08df9e82: 47 00      mul.l	r4,r0
08df9e84: ff ff      .word 0xffff
08df9e86: 00 00      .word 0x0000
08df9e88: ec f0      fmov	fr14,fr0
08df9e8a: 08 00      clrt
08df9e8c: c8 00      .word 0x00c8
08df9e8e: 00 00      .word 0x0000
08df9e90: 22 00      stc	vbr,r0
08df9e92: 00 00      .word 0x0000
08df9e94: c6 2f      mov.l	r12,@-r15
08df9e96: e6 2f      mov.l	r14,@-r15
08df9e98: 22 4f      sts.l	pr,@-r15
08df9e9a: 07 c7      mova	0x8df9eb8,r0
08df9e9c: 06 dc      mov.l	0x8df9eb8,r12	! 4792ac  ; =0x4792ac
08df9e9e: 0c 3c      add	r0,r12
08df9ea0: 06 d0      mov.l	0x8df9ebc,r0	! bab0  ; =0xbab0
08df9ea2: ce 01      mov.l	@(r0,r12),r1
08df9ea4: 08 71      add	#8,r1
08df9ea6: 12 24      mov.l	r1,@r4
08df9ea8: 05 d1      mov.l	0x8df9ec0,r1	! 16  ; =0x16
08df9eaa: 03 01      bsrf	r1  => CALL 0x8df9ec4
08df9eac: f3 6e      mov	r15,r14
08df9eae: e3 6f      mov	r14,r15
08df9eb0: 26 4f      lds.l	@r15+,pr
08df9eb2: f6 6e      mov.l	@r15+,r14
08df9eb4: 0b 00      rts
08df9eb6: f6 6c      mov.l	@r15+,r12
08df9eb8: ac 92      mov.w	0x8dfa014,r2  ; =259 (0x103)
08df9eba: 47 00      mul.l	r4,r0
08df9ebc: b0 ba      bsr	0x8df9420
08df9ebe: 00 00      .word 0x0000
08df9ec0: 16 00      mov.l	r1,@(r0,r0)
08df9ec2: 00 00      .word 0x0000
08df9ec4: 86 2f      mov.l	r8,@-r15
08df9ec6: c6 2f      mov.l	r12,@-r15
08df9ec8: e6 2f      mov.l	r14,@-r15
08df9eca: 22 4f      sts.l	pr,@-r15
08df9ecc: 0e c7      mova	0x8df9f08,r0
08df9ece: 0e dc      mov.l	0x8df9f08,r12	! 47925c  ; =0x47925c
08df9ed0: 0c 3c      add	r0,r12
08df9ed2: f3 6e      mov	r15,r14
08df9ed4: 43 68      mov	r4,r8
08df9ed6: 0d d0      mov.l	0x8df9f0c,r0	! 4bf4  ; =0x4bf4
08df9ed8: ce 01      mov.l	@(r0,r12),r1
08df9eda: 08 71      add	#8,r1
08df9edc: 12 24      mov.l	r1,@r4
08df9ede: 0c d1      mov.l	0x8df9f10,r1	! fffecf08  ; =0xfffecf08
08df9ee0: 03 01      bsrf	r1  => CALL 0x8de6dec
08df9ee2: 3c 74      add	#60,r4
08df9ee4: 83 64      mov	r8,r4
08df9ee6: 0b d1      mov.l	0x8df9f14,r1	! fffece24  ; =0xfffece24
08df9ee8: 03 01      bsrf	r1  => CALL 0x8de6d10
08df9eea: 24 74      add	#36,r4
08df9eec: 83 64      mov	r8,r4
08df9eee: 0a d1      mov.l	0x8df9f18,r1	! ff4016bc  ; =0xff4016bc
08df9ef0: 03 01      bsrf	r1  => CALL 0x81fb5b0
08df9ef2: 20 74      add	#32,r4
08df9ef4: 09 d1      mov.l	0x8df9f1c,r1	! fff806be  ; =0xfff806be
08df9ef6: 03 01      bsrf	r1  => CALL 0x8d7a5b8
08df9ef8: 83 64      mov	r8,r4
08df9efa: e3 6f      mov	r14,r15
08df9efc: 26 4f      lds.l	@r15+,pr
08df9efe: f6 6e      mov.l	@r15+,r14
08df9f00: f6 6c      mov.l	@r15+,r12
08df9f02: 0b 00      rts
08df9f04: f6 68      mov.l	@r15+,r8
08df9f06: 09 00      nop
08df9f08: 5c 92      mov.w	0x8df9fc4,r2  ; =6884 (0x1ae4)
08df9f0a: 47 00      mul.l	r4,r0
08df9f0c: f4 4b      .word 0x4bf4
08df9f0e: 00 00      .word 0x0000
08df9f10: 08 cf      or.b	#8,@(r0,gbr)
08df9f12: fe ff      fmac	fr0,fr15,fr15
08df9f14: 24 ce      xor.b	#36,@(r0,gbr)
08df9f16: fe ff      fmac	fr0,fr15,fr15
08df9f18: bc 16      mov.l	r11,@(48,r6)
08df9f1a: 40 ff      fadd	fr4,fr15
08df9f1c: be 06      mov.l	@(r0,r11),r6
08df9f1e: f8 ff      fmov	@r15,fr15
08df9f20: 86 2f      mov.l	r8,@-r15
08df9f22: c6 2f      mov.l	r12,@-r15
08df9f24: e6 2f      mov.l	r14,@-r15
08df9f26: 22 4f      sts.l	pr,@-r15
08df9f28: 09 c7      mova	0x8df9f50,r0
08df9f2a: 09 dc      mov.l	0x8df9f50,r12  ; =0x479214
08df9f2c: 0c 3c      add	r0,r12
08df9f2e: f3 6e      mov	r15,r14
08df9f30: 43 68      mov	r4,r8
08df9f32: 00 e5      mov	#0,r5
08df9f34: 00 e6      mov	#0,r6
08df9f36: 07 d1      mov.l	0x8df9f54,r1  ; =0x20
08df9f38: 03 01      bsrf	r1  => CALL 0x8df9f5c
08df9f3a: 00 e7      mov	#0,r7
08df9f3c: 06 d0      mov.l	0x8df9f58,r0  ; =0xbab0
08df9f3e: ce 01      mov.l	@(r0,r12),r1
=== Cds_8e28648 ===
08e28648: c6 2f      mov.l	r12,@-r15
08e2864a: e6 2f      mov.l	r14,@-r15
08e2864c: 22 4f      sts.l	pr,@-r15
08e2864e: 0f c7      mova	0x8e2868c,r0
08e28650: 0e dc      mov.l	0x8e2868c,r12	! 44aad8  ; =0x44aad8
08e28652: 0c 3c      add	r0,r12
08e28654: 0e d1      mov.l	0x8e28690,r1	! ffaeec4a  ; =0xffaeec4a
08e28656: 03 01      bsrf	r1  => CALL 0x89172a4
08e28658: f3 6e      mov	r15,r14
08e2865a: 14 95      mov.w	0x8e28686,r5	! 4e66  ; =20070 (0x4e66)
08e2865c: 0d d1      mov.l	0x8e28694,r1	! ffaf72e6  ; =0xffaf72e6
08e2865e: 03 01      bsrf	r1  => CALL 0x891f948
08e28660: 03 64      mov	r0,r4
08e28662: 08 20      tst	r0,r0
08e28664: 09 8b      bf	0x8e2867a
08e28666: 0c d1      mov.l	0x8e28698,r1	! ffaeec38  ; =0xffaeec38
08e28668: 03 01      bsrf	r1  => CALL 0x89172a4
08e2866a: 09 00      nop
08e2866c: 0c 95      mov.w	0x8e28688,r5	! 4e67  ; =20071 (0x4e67)
08e2866e: 0b d1      mov.l	0x8e2869c,r1	! ffaf72d4  ; =0xffaf72d4
08e28670: 03 01      bsrf	r1  => CALL 0x891f948
08e28672: 03 64      mov	r0,r4
08e28674: 08 20      tst	r0,r0
08e28676: 01 8d      bt.s	0x8e2867c
08e28678: 01 e0      mov	#1,r0
08e2867a: 00 e0      mov	#0,r0
08e2867c: e3 6f      mov	r14,r15
08e2867e: 26 4f      lds.l	@r15+,pr
08e28680: f6 6e      mov.l	@r15+,r14
08e28682: 0b 00      rts
08e28684: f6 6c      mov.l	@r15+,r12
08e28686: 66 4e      lds.l	@r14+,fpscr
08e28688: 67 4e      .word 0x4e67
08e2868a: 09 00      nop
08e2868c: d8 aa      bra	0x8e27c40
08e2868e: 44 00      mov.b	r4,@(r0,r0)
08e28690: 4a ec      mov	#74,r12
08e28692: ae ff      fmac	fr0,fr10,fr15
08e28694: e6 72      add	#-26,r2
08e28696: af ff      .word 0xffaf
08e28698: 38 ec      mov	#56,r12
08e2869a: ae ff      fmac	fr0,fr10,fr15
08e2869c: d4 72      add	#-44,r2
08e2869e: af ff      .word 0xffaf
08e286a0: 86 2f      mov.l	r8,@-r15
08e286a2: 96 2f      mov.l	r9,@-r15
08e286a4: c6 2f      mov.l	r12,@-r15
08e286a6: e6 2f      mov.l	r14,@-r15
08e286a8: 22 4f      sts.l	pr,@-r15
08e286aa: 19 c7      mova	0x8e28710,r0
08e286ac: 18 dc      mov.l	0x8e28710,r12	! 44aa54  ; =0x44aa54
08e286ae: 0c 3c      add	r0,r12
08e286b0: f4 7f      add	#-12,r15
08e286b2: f3 6e      mov	r15,r14
08e286b4: 43 69      mov	r4,r9
08e286b6: 17 d1      mov.l	0x8e28714,r1	! ff3d33bc  ; =0xff3d33bc
08e286b8: 03 01      bsrf	r1  => CALL 0x81fba78
08e286ba: e3 64      mov	r14,r4
08e286bc: 16 d1      mov.l	0x8e28718,r1	! fffe0e66  ; =0xfffe0e66
08e286be: 03 01      bsrf	r1  => CALL 0x8e09528
08e286c0: 93 64      mov	r9,r4
08e286c2: 03 64      mov	r0,r4
08e286c4: e3 65      mov	r14,r5
08e286c6: 15 d1      mov.l	0x8e2871c,r1	! ffeabdc0  ; =0xffeabdc0
08e286c8: 03 01      bsrf	r1  => CALL 0x8cd448c
08e286ca: 08 75      add	#8,r5
08e286cc: e3 68      mov	r14,r8
08e286ce: 04 78      add	#4,r8
08e286d0: 13 d1      mov.l	0x8e28720,r1	! ffee66fc  ; =0xffee66fc
08e286d2: c3 64      mov	r12,r4
08e286d4: 1c 34      add	r1,r4
08e286d6: 13 d1      mov.l	0x8e28724,r1	! fff4dd98  ; =0xfff4dd98
08e286d8: 03 01      bsrf	r1  => CALL 0x8d76474
08e286da: 83 62      mov	r8,r2
08e286dc: 12 d1      mov.l	0x8e28728,r1	! ff3d795a  ; =0xff3d795a
08e286de: 03 01      bsrf	r1  => CALL 0x820003c
08e286e0: 83 64      mov	r8,r4
08e286e2: e3 64      mov	r14,r4
08e286e4: 03 65      mov	r0,r5
08e286e6: 11 d1      mov.l	0x8e2872c,r1	! ff467ea0  ; =0xff467ea0
08e286e8: 03 01      bsrf	r1  => CALL 0x829058c
08e286ea: e2 56      mov.l	@(8,r14),r6
08e286ec: 10 d1      mov.l	0x8e28730,r1	! ff3d2ebe  ; =0xff3d2ebe
08e286ee: 03 01      bsrf	r1  => CALL 0x81fb5b0
08e286f0: 83 64      mov	r8,r4
08e286f2: 93 64      mov	r9,r4
08e286f4: 0f d1      mov.l	0x8e28734,r1	! fffc1576  ; =0xfffc1576
08e286f6: 03 01      bsrf	r1  => CALL 0x8de9c70
08e286f8: e3 65      mov	r14,r5
08e286fa: 0f d1      mov.l	0x8e28738,r1	! ff3d2eb0  ; =0xff3d2eb0
08e286fc: 03 01      bsrf	r1  => CALL 0x81fb5b0
08e286fe: e3 64      mov	r14,r4
08e28700: 0c 7e      add	#12,r14
08e28702: e3 6f      mov	r14,r15
08e28704: 26 4f      lds.l	@r15+,pr
08e28706: f6 6e      mov.l	@r15+,r14
08e28708: f6 6c      mov.l	@r15+,r12
08e2870a: f6 69      mov.l	@r15+,r9
08e2870c: 0b 00      rts
08e2870e: f6 68      mov.l	@r15+,r8
08e28710: 54 aa      bra	0x8e27bbc
08e28712: 44 00      mov.b	r4,@(r0,r0)
08e28714: bc 33      add	r11,r3
08e28716: 3d ff      ftrc	fr15,fpul
08e28718: 66 0e      mov.l	r6,@(r0,r14)
08e2871a: fe ff      fmac	fr0,fr15,fr15
08e2871c: c0 bd      bsr	0x8e282a0
08e2871e: ea ff      fmov	fr14,@r15
08e28720: fc 66      extu.b	r15,r6
08e28722: ee ff      fmac	fr0,fr14,fr15
08e28724: 98 dd      mov.l	0x8e28988,r13  ; =0x64a30103
08e28726: f4 ff      fcmp/eq	fr15,fr15
08e28728: 5a 79      add	#90,r9
08e2872a: 3d ff      ftrc	fr15,fpul
08e2872c: a0 7e      add	#-96,r14
08e2872e: 46 ff      fmov	@(r0,r4),fr15
08e28730: be 2e      mulu.w	r11,r14
08e28732: 3d ff      ftrc	fr15,fpul
08e28734: 76 15      mov.l	r7,@(24,r5)
08e28736: fc ff      fmov	fr15,fr15
08e28738: b0 2e      mov.b	r11,@r14
08e2873a: 3d ff      ftrc	fr15,fpul
08e2873c: 86 2f      mov.l	r8,@-r15
08e2873e: 96 2f      mov.l	r9,@-r15

=== CCdsProperty unique ZTV classes (537 total syms) ===
  0x9247194 _ZTV15CCdsPropertyVIN
  0x9247664 _ZTV16CCdsPropertyGear
  0x92474d8 _ZTV16CCdsPropertyRain
  0x9246b64 _ZTV16CCdsPropertyTime
  0x92478a0 _ZTV17CCdsPropertyDoors
  0x9247218 _ZTV17CCdsPropertyTrunk
  0x9247008 _ZTV18CCdsPropertyACMode
  0x9246a30 _ZTV18CCdsPropertyEcoTip
  0x924797c _ZTV19CCdsPropertyCountry
  0x92472f4 _ZTV19CCdsPropertySunroof
  0x9247a58 _ZTV20CCdsPropertyCarSpeed
  0x92478cc _ZTV20CCdsPropertyDoors_L3
  0x9246d48 _ZTV20CCdsPropertyGPSUnits
  0x92475b4 _ZTV20CCdsPropertyOdometer
  0x92474ac _ZTV20CCdsPropertySeatbelt
  0x9246980 _ZTV20CCdsPropertySpeedAvg
  0x9247244 _ZTV20CCdsPropertyTrunk_L3
  0x92477f0 _ZTV21CCdsPropertyDSCStatus
  0x924760c _ZTV21CCdsPropertyKeyNumber
  0x9247530 _ZTV21CCdsPropertyPDCStatus
  0x9246b38 _ZTV21CCdsPropertyUnitSpeed
  0x9247034 _ZTV22CCdsPropertyACHeatFlux
  0x92477c4 _ZTV22CCdsPropertyEngineInfo
  0x9246b90 _ZTV22CCdsPropertyFuelStatus
  0x9247638 _ZTV22CCdsPropertyHeadlights
  0x9248084 _ZTV22CCdsPropertyMultimedia
  0x92472c8 _ZTV22CCdsPropertySystemTime
  0x92471ec _ZTV22CCdsPropertyTurnSignal
  0x9247a84 _ZTV23CCdsPropertyCarSpeed_L3
  0x9247a2c _ZTV23CCdsPropertyClampStatus
  0x9247a00 _ZTV23CCdsPropertyClutchPedal
  0x92479d4 _ZTV23CCdsPropertyColorSwitch
  0x9247950 _ZTV23CCdsPropertyCrashStatus
  0x9246f2c _ZTV23CCdsPropertyDefrostRear
  0x9247848 _ZTV23CCdsPropertyDrivingMode
  0x9246c14 _ZTV23CCdsPropertyGPSPosition
  0x92475e0 _ZTV23CCdsPropertyLightStatus
  0x92471c0 _ZTV23CCdsPropertyVehicleType
  0x924708c _ZTV24CCdsPropertyACCompressor
  0x9247b60 _ZTV24CCdsPropertyAcceleration
  0x9247adc _ZTV24CCdsPropertyBrakeContact
  0x9246bbc _ZTV24CCdsPropertyCallInfoLast
  0x924781c _ZTV24CCdsPropertyDSCStatus_L3
  0x9246f58 _ZTV24CCdsPropertyDefrostFront
  0x9247714 _ZTV24CCdsPropertyEngineStatus
  0x92476bc _ZTV24CCdsPropertyEngineTorque
  0x92469d8 _ZTV24CCdsPropertyPDCRangeRear
  0x924755c _ZTV24CCdsPropertyParkingBrake
  0x9246ab4 _ZTV24CCdsPropertyRadioStation
  0x9246f00 _ZTV24CCdsPropertyResidualHeat
  0x9246e50 _ZTV24CCdsPropertyTempExtKombi
  0x9247270 _ZTV24CCdsPropertyTirePressure
  0x9246b0c _ZTV24CCdsPropertyUnitSpeed_BC
  0x9246a88 _ZTV24CCdsPropertyVehicleUnits
  0x9247ab0 _ZTV25CCdsPropertyBrakePressure
  0x9247924 _ZTV25CCdsPropertyCruiseControl
  0x9246a04 _ZTV25CCdsPropertyPDCRangeFront
  0x92473d0 _ZTV25CCdsPropertyStartStopLEDs
  0x92469ac _ZTV26CCdsPropertyConsumptionAvg
  0x92479a8 _ZTV26CCdsPropertyConvertibleTop
  0x92478f8 _ZTV26CCdsPropertyDisplayedSpeed
  0x9247874 _ZTV26CCdsPropertyDrivingMode_L3
  0x9247740 _ZTV26CCdsPropertyEngineRPMSpeed
  0x9246ae0 _ZTV26CCdsPropertyRadioFrequency
  0x9246ed4 _ZTV26CCdsPropertySeatHeatDriver
  0x9247428 _ZTV26CCdsPropertyShiftIndicator
  0x92480d0 _ZTV27CCdsPropertyCallInfoCurrent
  0x9247798 _ZTV27CCdsPropertyEngineMaxTorque
  0x9247690 _ZTV27CCdsPropertyFuelConsumption
  0x9246cf0 _ZTV27CCdsPropertyGPSExtendedInfo
  0x9246da0 _ZTV27CCdsPropertyGPSNextDestInfo
  0x9247454 _ZTV27CCdsPropertyOccupyingSeatPS
  0x9247588 _ZTV27CCdsPropertyParkingBrake_L3
  0x9247378 _ZTV27CCdsPropertyStartStopStatus
  0x924729c _ZTV27CCdsPropertyTirePressure_L3
  0x9246a5c _ZTV27CCdsPropertyVehicleLanguage
  0x92470b8 _ZTV27CCdsPropertyWindshieldWiper
  0x9247b34 _ZTV28CCdsPropertyAcceleratorPedal
  0x924776c _ZTV28CCdsPropertyEnginePowerclass
  0x9246dcc _ZTV28CCdsPropertyGPSFinalDestInfo
  0x92473fc _ZTV28CCdsPropertyStartStopLEDs_L3
  0x924713c _ZTV28CCdsPropertyWindowDriverRear
  0x92476e8 _ZTV29CCdsPropertyEngineTemperature
  0x9246d1c _ZTV29CCdsPropertyGPSGuidanceStatus
  0x9246ea8 _ZTV29CCdsPropertySeatHeatPassenger
  0x9247168 _ZTV29CCdsPropertyWindowDriverFront
  0x9246c6c _ZTV30CCdsPropertyGPSNextDestination
  0x9247504 _ZTV30CCdsPropertyPDCStatus_Function
  0x92473a4 _ZTV30CCdsPropertyStartStopStatus_L3
  0x9247320 _ZTV30CCdsPropertySteeringWheelAngle
  0x9247060 _ZTV31CCdsPropertyACCompressor_ACFond
  0x9247b08 _ZTV31CCdsPropertyBatteryChargeStatus
  0x9246954 _ZTV31CCdsPropertyGPSFinalDestination
  0x9246d74 _ZTV31CCdsPropertyGPSRouteElapsedInfo
  0x9246e7c _ZTV31CCdsPropertyTemperatureExterior
  0x9246e24 _ZTV31CCdsPropertyTemperatureInterior
  0x92470e4 _ZTV31CCdsPropertyWindowPassengerRear
  0x9246fdc _ZTV32CCdsPropertyACSystemTemperatures
  0x9247110 _ZTV32CCdsPropertyWindowPassengerFront
  0x9246fb0 _ZTV33CCdsPropertyClimateDriverSettings
  0x9247480 _ZTV33CCdsPropertySeatOccupiedPassenger
  0x924734c _ZTV33CCdsPropertySteeringWheelAngle_L3
  0x9246cc4 _ZTV35CCdsPropertyGPSNextDestDetailedInfo
  0x9246c40 _ZTV35CCdsPropertyGPSNextDestination_ASIA
  0x9246be8 _ZTV35CCdsPropertyGPSPositionDetailedInfo
  0x9246f84 _ZTV36CCdsPropertyClimatePassengerSettings
  0x9246df8 _ZTV36CCdsPropertyGPSFinalDestDetailedInfo
  0x92435d8 _ZTV3TPCILi10E25CCdsPropertyCruiseControlE
  0x92435bc _ZTV3TPCILi11E26CCdsPropertyConvertibleTopE
  0x92435a0 _ZTV3TPCILi12E26CCdsPropertySeatHeatDriverE
  0x9243584 _ZTV3TPCILi13E29CCdsPropertySeatHeatPassengerE
  0x9243568 _ZTV3TPCILi14E23CCdsPropertyCrashStatusE
  0x924354c _ZTV3TPCILi15E20CCdsPropertyOdometerE
  0x9243530 _ZTV3TPCILi16E16CCdsPropertyTimeE
  0x9243514 _ZTV3TPCILi17E23CCdsPropertyVehicleTypeE
  0x92434f8 _ZTV3TPCILi18E27CCdsPropertyWindshieldWiperE
  0x92434dc _ZTV3TPCILi19E21CCdsPropertyPDCStatusE
  0x9242a40 _ZTV3TPCILi19E30CCdsPropertyPDCStatus_FunctionE
  0x9242a94 _ZTV3TPCILi1E20CCdsPropertyCarSpeedE
  0x92436d4 _ZTV3TPCILi1E23CCdsPropertyCarSpeed_L3E
  0x92434c0 _ZTV3TPCILi20E33CCdsPropertyClimateDriverSettingsE
  0x92434a4 _ZTV3TPCILi21E36CCdsPropertyClimatePassengerSettingsE
  0x9243488 _ZTV3TPCILi22E24CCdsPropertyACCompressorE
  0x9242848 _ZTV3TPCILi22E31CCdsPropertyACCompressor_ACFondE
  0x924346c _ZTV3TPCILi23E18CCdsPropertyACModeE
  0x92429b4 _ZTV3TPCILi24E24CCdsPropertyTirePressureE
  0x9243450 _ZTV3TPCILi24E27CCdsPropertyTirePressure_L3E
  0x9243434 _ZTV3TPCILi25E24CCdsPropertyVehicleUnitsE
  0x9243418 _ZTV3TPCILi26E23CCdsPropertyLightStatusE
  0x92433fc _ZTV3TPCILi27E26CCdsPropertyShiftIndicatorE
  0x92433e0 _ZTV3TPCILi28E28CCdsPropertyAcceleratorPedalE
  0x92433c4 _ZTV3TPCILi29E25CCdsPropertyBrakePressureE
  0x92436b8 _ZTV3TPCILi2E23CCdsPropertyClampStatusE
  0x92433a8 _ZTV3TPCILi30E26CCdsPropertyEngineRPMSpeedE
  0x9242998 _ZTV3TPCILi31E21CCdsPropertyDSCStatusE
  0x924338c _ZTV3TPCILi31E24CCdsPropertyDSCStatus_L3E
  0x9243370 _ZTV3TPCILi32E27CCdsPropertyFuelConsumptionE
  0x9243354 _ZTV3TPCILi33E23CCdsPropertyClutchPedalE
  0x9243338 _ZTV3TPCILi34E26CCdsPropertyDisplayedSpeedE
  0x924297c _ZTV3TPCILi35E24CCdsPropertyParkingBrakeE
  0x924331c _ZTV3TPCILi35E27CCdsPropertyParkingBrake_L3E
  0x9242960 _ZTV3TPCILi36E23CCdsPropertyDrivingModeE
  0x9243300 _ZTV3TPCILi36E26CCdsPropertyDrivingMode_L3E
  0x92432e4 _ZTV3TPCILi37E23CCdsPropertyGPSPositionE
  0x92432c8 _ZTV3TPCILi38E22CCdsPropertyEngineInfoE
  0x92432ac _ZTV3TPCILi39E24CCdsPropertyEngineTorqueE
  0x924369c _ZTV3TPCILi3E24CCdsPropertyAccelerationE
  0x9243290 _ZTV3TPCILi40E27CCdsPropertyEngineMaxTorqueE
  0x9243274 _ZTV3TPCILi41E28CCdsPropertyEnginePowerclassE
  0x9243258 _ZTV3TPCILi42E27CCdsPropertyGPSExtendedInfoE
  0x924323c _ZTV3TPCILi43E19CCdsPropertyCountryE
  0x9243220 _ZTV3TPCILi44E21CCdsPropertyUnitSpeedE
  0x9242944 _ZTV3TPCILi44E24CCdsPropertyUnitSpeed_BCE
  0x9243204 _ZTV3TPCILi45E22CCdsPropertySystemTimeE
  0x92431e8 _ZTV3TPCILi46E32CCdsPropertyACSystemTemperaturesE
  0x92431cc _ZTV3TPCILi47E20CCdsPropertySeatbeltE
  0x9242bc8 _ZTV3TPCILi48E24CCdsPropertyTempExtKombiE
  0x92431b0 _ZTV3TPCILi48E31CCdsPropertyTemperatureExteriorE
  0x9243194 _ZTV3TPCILi49E31CCdsPropertyTemperatureInteriorE
  0x9242a78 _ZTV3TPCILi4E30CCdsPropertySteeringWheelAngleE
  0x9243680 _ZTV3TPCILi4E33CCdsPropertySteeringWheelAngle_L3E
  0x9243178 _ZTV3TPCILi50E16CCdsPropertyRainE
  0x924315c _ZTV3TPCILi51E17CCdsPropertyDoorsE
  0x9242b90 _ZTV3TPCILi51E20CCdsPropertyDoors_L3E
  0x92428f0 _ZTV3TPCILi52E17CCdsPropertyTrunkE
  0x9243140 _ZTV3TPCILi52E20CCdsPropertyTrunk_L3E
  0x9243124 _ZTV3TPCILi53E31CCdsPropertyBatteryChargeStatusE
  0x92428d4 _ZTV3TPCILi54E27CCdsPropertyStartStopStatusE
  0x9243108 _ZTV3TPCILi54E30CCdsPropertyStartStopStatus_L3E
  0x92428b8 _ZTV3TPCILi55E25CCdsPropertyStartStopLEDsE
  0x92430ec _ZTV3TPCILi55E28CCdsPropertyStartStopLEDs_L3E
  0x92430d0 _ZTV3TPCILi56E29CCdsPropertyWindowDriverFrontE
  0x92430b4 _ZTV3TPCILi57E32CCdsPropertyWindowPassengerFrontE
  0x9243098 _ZTV3TPCILi58E28CCdsPropertyWindowDriverRearE
  0x924307c _ZTV3TPCILi59E31CCdsPropertyWindowPassengerRearE
  0x9243664 _ZTV3TPCILi5E16CCdsPropertyGearE
  0x9243060 _ZTV3TPCILi60E19CCdsPropertySunroofE
  0x9243044 _ZTV3TPCILi61E22CCdsPropertyTurnSignalE
  0x9243028 _ZTV3TPCILi62E23CCdsPropertyDefrostRearE
  0x924300c _ZTV3TPCILi63E24CCdsPropertyDefrostFrontE
  0x9242ff0 _ZTV3TPCILi64E24CCdsPropertyResidualHeatE
  0x9242fd4 _ZTV3TPCILi65E21CCdsPropertyKeyNumberE
  0x9242f9c _ZTV3TPCILi67E24CCdsPropertyBrakeContactE
  0x9242f80 _ZTV3TPCILi68E22CCdsPropertyHeadlightsE
  0x9242ae8 _ZTV3TPCILi69E27CCdsPropertyOccupyingSeatPSE
  0x9242f64 _ZTV3TPCILi69E33CCdsPropertySeatOccupiedPassengerE
  0x9243648 _ZTV3TPCILi6E24CCdsPropertyEngineStatusE
  0x9242f2c _ZTV3TPCILi71E22CCdsPropertyMultimediaE
  0x9242f10 _ZTV3TPCILi72E24CCdsPropertyRadioStationE
  0x9242ef4 _ZTV3TPCILi73E26CCdsPropertyRadioFrequencyE
  0x9242ed8 _ZTV3TPCILi74E27CCdsPropertyCallInfoCurrentE
  0x9242ebc _ZTV3TPCILi75E24CCdsPropertyCallInfoLastE
  0x9242ea0 _ZTV3TPCILi76E35CCdsPropertyGPSNextDestDetailedInfoE
  0x9242acc _ZTV3TPCILi76E40CCdsPropertyGPSNextDestDetailedInfo_ASIAE
  0x9242e84 _ZTV3TPCILi77E35CCdsPropertyGPSPositionDetailedInfoE
  0x9242e68 _ZTV3TPCILi78E36CCdsPropertyGPSFinalDestDetailedInfoE
  0x9242e4c _ZTV3TPCILi79E30CCdsPropertyGPSNextDestinationE
  0x9242ab0 _ZTV3TPCILi79E35CCdsPropertyGPSNextDestination_ASIAE
  0x924362c _ZTV3TPCILi7E29CCdsPropertyEngineTemperatureE
  0x9242e30 _ZTV3TPCILi80E31CCdsPropertyGPSFinalDestinationE
  0x9242e14 _ZTV3TPCILi81E29CCdsPropertyGPSGuidanceStatusE
  0x9242df8 _ZTV3TPCILi82E20CCdsPropertyGPSUnitsE
  0x9242ddc _ZTV3TPCILi83E31CCdsPropertyGPSRouteElapsedInfoE
  0x9242dc0 _ZTV3TPCILi84E27CCdsPropertyGPSNextDestInfoE
  0x9242da4 _ZTV3TPCILi85E28CCdsPropertyGPSFinalDestInfoE
  0x9242d88 _ZTV3TPCILi86E23CCdsPropertyColorSwitchE
  0x9242d34 _ZTV3TPCILi89E27CCdsPropertyVehicleLanguageE
  0x9243610 _ZTV3TPCILi8E22CCdsPropertyFuelStatusE
  0x9242d18 _ZTV3TPCILi90E18CCdsPropertyEcoTipE
  0x9242cfc _ZTV3TPCILi91E25CCdsPropertyPDCRangeFrontE
  0x9242ce0 _ZTV3TPCILi92E24CCdsPropertyPDCRangeRearE
  0x9242cc4 _ZTV3TPCILi93E26CCdsPropertyConsumptionAvgE
  0x9242ca8 _ZTV3TPCILi94E20CCdsPropertySpeedAvgE
  0x92435f4 _ZTV3TPCILi9E15CCdsPropertyVINE
  0x9242bac _ZTV3TPCILin99E16CCdsPropertyRainE
  0x92429d0 _ZTV3TPCILin99E18CCdsPropertyACModeE
  0x9242b58 _ZTV3TPCILin99E19CCdsPropertySunroofE
  0x9242be4 _ZTV3TPCILin99E20CCdsPropertySeatbeltE
  0x9242fb8 _ZTV3TPCILin99E22CCdsPropertyACHeatFluxE
  0x9242c54 _ZTV3TPCILin99E22CCdsPropertyEngineInfoE
  0x9242b3c _ZTV3TPCILin99E22CCdsPropertyTurnSignalE
  0x9242c70 _ZTV3TPCILin99E23CCdsPropertyClutchPedalE
  0x9242864 _ZTV3TPCILin99E23CCdsPropertyColorSwitchE
  0x924289c _ZTV3TPCILin99E23CCdsPropertyDefrostRearE
  0x9242b04 _ZTV3TPCILin99E24CCdsPropertyBrakeContactE
  0x9242b20 _ZTV3TPCILin99E24CCdsPropertyDefrostFrontE
  0x9242c38 _ZTV3TPCILin99E24CCdsPropertyEngineTorqueE
  0x9242880 _ZTV3TPCILin99E24CCdsPropertyResidualHeatE
  0x9242c8c _ZTV3TPCILin99E25CCdsPropertyBrakePressureE
  0x9242a5c _ZTV3TPCILin99E25CCdsPropertyCruiseControlE
  0x92427bc _ZTV3TPCILin99E26CCdsPropertyDisplayedSpeedE
  0x92427f4 _ZTV3TPCILin99E26CCdsPropertyEngineRPMSpeedE
  0x924282c _ZTV3TPCILin99E26CCdsPropertyShiftIndicatorE
  0x9242c1c _ZTV3TPCILin99E27CCdsPropertyEngineMaxTorqueE
  0x92427d8 _ZTV3TPCILin99E27CCdsPropertyFuelConsumptionE
  0x9242810 _ZTV3TPCILin99E28CCdsPropertyAcceleratorPedalE
  0x9242c00 _ZTV3TPCILin99E28CCdsPropertyEnginePowerclassE
  0x9242768 _ZTV3TPCILin99E28CCdsPropertyWindowDriverRearE
  0x9242730 _ZTV3TPCILin99E29CCdsPropertyEngineTemperatureE
  0x92427a0 _ZTV3TPCILin99E29CCdsPropertyWindowDriverFrontE
  0x92429ec _ZTV3TPCILin99E31CCdsPropertyACCompressor_ACFondE
  0x9242b74 _ZTV3TPCILin99E31CCdsPropertyBatteryChargeStatusE
  0x924290c _ZTV3TPCILin99E31CCdsPropertyTemperatureInteriorE
  0x924274c _ZTV3TPCILin99E31CCdsPropertyWindowPassengerRearE
  0x9242928 _ZTV3TPCILin99E32CCdsPropertyACSystemTemperaturesE
  0x9242784 _ZTV3TPCILin99E32CCdsPropertyWindowPassengerFrontE
  0x9242a24 _ZTV3TPCILin99E33CCdsPropertyClimateDriverSettingsE
  0x9242a08 _ZTV3TPCILin99E36CCdsPropertyClimatePassengerSettingsE
  0x9246c98 _ZTV40CCdsPropertyGPSNextDestDetailedInfo_ASIA

=== CVehicleDynamic / A4A_CDS (18) ===
  0x8e0ef2a _ZN16_TSimplePropertyIN11CPxyVehicle15CVehicleDynamicEE7onEventEP17CSvcFunctionProxy
  0x9244e58 _ZTV16_TSimplePropertyIN11CPxyVehicle15CVehicleDynamicEE
  0x9237a38 _ZTVN11CPxyVehicle15CVehicleDynamicE
  0x92379f4 _ZTVN11CPxyVehicle21CVehicleDynamicConfigE
  0x92378e4 _ZTVN11CPxyVehicle21CVehicleDynamicEngineE
  0x923796c _ZTVN11CPxyVehicle24CVehicleDynamicConfigExtE
  0x9237928 _ZTVN11CPxyVehicle28CVehicleDynamicEngineScalingE
  0x9225130 _ZTVN18CPxyKombiInterface27CVehicleDynamicHistoryTableE
  0x92250ec _ZTVN18CPxyKombiInterface33CVehicleDynamicHistoryTableConfigE
  0x923aff0 _ZTVN20CPxyCANDevicesHybrid22CVehicleDynamicHistoryE
  0x923b034 _ZTVN20CPxyCANDevicesHybrid28CVehicleDynamicHistoryConfigE
  0x9302e9c __OTFA4A_CDSProperty_Communication_currentCall_errorAck
  0x9302e54 __OTFA4A_CDSProperty_Communication_currentCall_onStatus
  0x9302e84 __OTFA4A_CDSProperty_Communication_currentCall_resultAck
  0x9302e6c __OTFA4A_CDSProperty_Communication_currentCall_updateResult
  0x9302e30 __OTFA4A_CDSProperty_Entertainment_multimedia_get
  0x9302e18 __OTFA4A_CDSProperty_Entertainment_multimedia_onStatus
  0x9302238 __OTFA4A_CDS_Property

=== driving./engine./vehicle. strings ===
  driving.DSCActive
  driving.acceleration
  driving.acceleratorPedal
  driving.averageConsumption
  driving.averageSpeed
  driving.brakeContact
  driving.brakePressure
  driving.clutchPedal
  driving.ecoTip
  driving.gear
  driving.keyNumber
  driving.keyPosition
  driving.mode
  driving.odometer
  driving.parkingBrake
  driving.shiftIndicator
  driving.speedActual
  driving.speedDisplayed
  driving.steeringWheel
  engine.RPMSpeed
  engine.consumption
  engine.info
  engine.maxTorque
  engine.powerclass
  engine.status
  engine.temperature
  engine.torque
  vehicle.VIN
  vehicle.acceleration
  vehicle.country
  vehicle.language
  vehicle.location
  vehicle.main_1
  vehicle.main_10
  vehicle.main_2
  vehicle.main_3
  vehicle.main_4
  vehicle.main_5
  vehicle.main_6
  vehicle.main_7
  vehicle.main_8
  vehicle.main_9
  vehicle.mileage_in_km
  vehicle.parkingbrake
  vehicle.speed
  vehicle.speedlock
  vehicle.systemTime
  vehicle.tankrange
  vehicle.time
  vehicle.type
  vehicle.unitSpeed
  vehicle.units
  vehicle.vin
