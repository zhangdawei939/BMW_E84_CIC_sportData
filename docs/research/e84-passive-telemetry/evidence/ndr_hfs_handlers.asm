=== hfs_01_gyro (0x80628ec) ===
080628ec: 86 2f      mov.l	r8,@-r15
080628ee: 73 60      mov	r7,r0
080628f0: 96 2f      mov.l	r9,@-r15
080628f2: 06 88      cmp/eq	#6,r0
080628f4: a6 2f      mov.l	r10,@-r15
080628f6: 43 69      mov	r4,r9
080628f8: 22 4f      sts.l	pr,@-r15
080628fa: fc 7f      add	#-4,r15
080628fc: 00 ea      mov	#0,r10
080628fe: 02 8d      bt.s	0x8062906
08062900: a1 2f      mov.w	r10,@r15
08062902: ad a0      bra	0x8062a60
08062904: 73 65      mov	r7,r5
08062906: 60 d0      mov.l	0x8062a88,r0  ; =memcpy
08062908: f3 64      mov	r15,r4
0806290a: 63 65      mov	r6,r5
0806290c: 63 68      mov	r6,r8
0806290e: 06 75      add	#6,r5
08062910: 0b 40      jsr	@r0  => CALL memcpy
08062912: 02 e6      mov	#2,r6
08062914: af 90      mov.w	0x8062a76,r0  ; =232 (0xe8)
08062916: 00 e3      mov	#0,r3
08062918: ae 94      mov.w	0x8062a78,r4  ; =261 (0x105)
0806291a: 93 62      mov	r9,r2
0806291c: 9e 06      mov.l	@(r0,r9),r6
0806291e: 18 70      add	#24,r0
08062920: 4c 32      add	r4,r2
08062922: aa 95      mov.w	0x8062a7a,r5  ; =260 (0x104)
08062924: 66 09      mov.l	r6,@(r0,r9)
08062926: 30 22      mov.b	r3,@r2
08062928: 93 63      mov	r9,r3
0806292a: 7c 73      add	#124,r3
0806292c: 38 50      mov.l	@(32,r3),r0
0806292e: 9c 35      add	r9,r5
08062930: a0 25      mov.b	r10,@r5
08062932: 08 20      tst	r0,r0
08062934: 5f 8d      bt.s	0x80629f6
08062936: 00 ea      mov	#0,r10
08062938: 83 64      mov	r8,r4
0806293a: 04 74      add	#4,r4
0806293c: 41 61      mov.w	@r4,r1
0806293e: 3b 57      mov.l	@(44,r3),r7
08062940: 1d 62      extu.w	r1,r2
08062942: 76 32      cmp/hi	r7,r2
08062944: 23 63      mov	r2,r3
08062946: 02 8d      bt.s	0x806294e
08062948: 78 33      sub	r7,r3
0806294a: 50 d5      mov.l	0x8062a8c,r5  ; =0x10000
0806294c: 5c 33      add	r5,r3
0806294e: 38 23      tst	r3,r3
08062950: 1c 89      bt	0x806298c
08062952: 93 66      mov	r9,r6
08062954: 7c 76      add	#124,r6
08062956: 69 57      mov.l	@(36,r6),r7
08062958: 33 65      mov	r3,r5
0806295a: 82 61      mov.l	@r8,r1
0806295c: 6a 5a      mov.l	@(40,r6),r10
0806295e: 4c d2      mov.l	0x8062a90,r2  ; =__udivsi3_i4
08062960: 78 31      sub	r7,r1
08062962: 13 67      mov	r1,r7
08062964: ac 37      add	r10,r7
08062966: 0b 42      jsr	@r2  => CALL __udivsi3_i4
08062968: 73 64      mov	r7,r4
0806296a: 87 90      mov.w	0x8062a7c,r0  ; =236 (0xec)
0806296c: 9c 00      mov.b	@(r0,r9),r0
0806296e: 01 c9      and	#1,r0
08062970: 08 20      tst	r0,r0
08062972: 03 8f      bf.s	0x806297c
08062974: 5a 0a      sts	fpul,r10
08062976: 82 94      mov.w	0x8062a7e,r4  ; =1024 (0x400)
08062978: a8 34      sub	r10,r4
0806297a: 43 6a      mov	r4,r10
0806297c: 73 64      mov	r7,r4
0806297e: 0b 42      jsr	@r2  => CALL __udivsi3_i4
08062980: 33 65      mov	r3,r5
08062982: 5a 05      sts	fpul,r5
08062984: 37 05      mul.l	r3,r5
08062986: 1a 02      sts	macl,r2
08062988: 28 37      sub	r2,r7
0806298a: 7a 16      mov.l	r7,@(40,r6)
0806298c: 78 90      mov.w	0x8062a80,r0  ; =264 (0x108)
0806298e: 83 66      mov	r8,r6
=== hfs_02_wheel (0x8061ea8) ===
08061ea8: 86 2f      mov.l	r8,@-r15
08061eaa: 18 e0      mov	#24,r0
08061eac: 96 2f      mov.l	r9,@-r15
08061eae: 43 68      mov	r4,r8
08061eb0: a6 2f      mov.l	r10,@-r15
08061eb2: 01 e4      mov	#1,r4
08061eb4: b6 2f      mov.l	r11,@-r15
08061eb6: 63 65      mov	r6,r5
08061eb8: 22 4f      sts.l	pr,@-r15
08061eba: fc 7f      add	#-4,r15
08061ebc: 07 e2      mov	#7,r2
08061ebe: fc 09      mov.b	@(r0,r15),r9
08061ec0: 00 eb      mov	#0,r11
08061ec2: 9c 63      extu.b	r9,r3
08061ec4: 33 60      mov	r3,r0
08061ec6: 01 40      shlr	r0
08061ec8: 01 c9      and	#1,r0
08061eca: 39 24      and	r3,r4
08061ecc: 0c 34      add	r0,r4
08061ece: 33 60      mov	r3,r0
08061ed0: 09 40      shlr2	r0
08061ed2: 43 66      mov	r4,r6
08061ed4: 01 c9      and	#1,r0
08061ed6: 0c 36      add	r0,r6
08061ed8: 33 60      mov	r3,r0
08061eda: 09 40      shlr2	r0
08061edc: 63 69      mov	r6,r9
08061ede: 01 40      shlr	r0
08061ee0: 01 c9      and	#1,r0
08061ee2: 0c 39      add	r0,r9
08061ee4: 73 60      mov	r7,r0
08061ee6: ff 70      add	#-1,r0
08061ee8: 0d 61      extu.w	r0,r1
08061eea: 26 31      cmp/hi	r2,r1
08061eec: 02 8f      bf.s	0x8061ef4
08061eee: b1 2f      mov.w	r11,@r15
08061ef0: 51 a1      bra	0x8062196
08061ef2: 73 65      mov	r7,r5
08061ef4: 6e d0      mov.l	0x80620b0,r0  ; =memcpy
08061ef6: 53 6a      mov	r5,r10
08061ef8: f3 64      mov	r15,r4
08061efa: 08 75      add	#8,r5
08061efc: 0b 40      jsr	@r0  => CALL memcpy
08061efe: 02 e6      mov	#2,r6
08061f00: ce 90      mov.w	0x80620a0,r0  ; =232 (0xe8)
08061f02: 98 29      tst	r9,r9
08061f04: 8e 05      mov.l	@(r0,r8),r5
08061f06: cc 90      mov.w	0x80620a2,r0  ; =400 (0x190)
08061f08: 56 08      mov.l	r5,@(r0,r8)
08061f0a: 09 70      add	#9,r0
08061f0c: 02 8d      bt.s	0x8061f14
08061f0e: b4 08      mov.b	r11,@(r0,r8)
08061f10: de a0      bra	0x80620d0
08061f12: 83 62      mov	r8,r2
08061f14: c6 90      mov.w	0x80620a4,r0  ; =408 (0x198)
08061f16: 03 e3      mov	#3,r3
08061f18: c5 96      mov.w	0x80620a6,r6  ; =380 (0x17c)
08061f1a: 83 6b      mov	r8,r11
08061f1c: 34 08      mov.b	r3,@(r0,r8)
08061f1e: 02 70      add	#2,r0
08061f20: 6c 3b      add	r6,r11
08061f22: 95 08      mov.w	r9,@(r0,r8)
08061f24: b5 51      mov.l	@(20,r11),r1
08061f26: 01 e4      mov	#1,r4
08061f28: be 90      mov.w	0x80620a8,r0  ; =376 (0x178)
08061f2a: 46 39      cmp/hi	r4,r9
08061f2c: 16 08      mov.l	r1,@(r0,r8)
08061f2e: 20 70      add	#32,r0
08061f30: 8c 02      mov.b	@(r0,r8),r2
08061f32: 01 70      add	#1,r0
08061f34: 8c 05      mov.b	@(r0,r8),r5
08061f36: e4 70      add	#-28,r0
08061f38: 20 2b      mov.b	r2,@r11
08061f3a: 00 e2      mov	#0,r2
08061f3c: 54 08      mov.b	r5,@(r0,r8)
08061f3e: 1d 70      add	#29,r0
08061f40: 8d 07      mov.w	@(r0,r8),r7
08061f42: e4 70      add	#-28,r0
08061f44: 75 08      mov.w	r7,@(r0,r8)
08061f46: 17 70      add	#23,r0
08061f48: 02 8d      bt.s	0x8061f50
08061f4a: 24 08      mov.b	r2,@(r0,r8)
08061f4c: e0 a0      bra	0x8062110
08061f4e: 09 00      nop
08061f50: ff 70      add	#-1,r0
08061f52: a3 64      mov	r10,r4
08061f54: 24 08      mov.b	r2,@(r0,r8)
08061f56: 02 74      add	#2,r4
08061f58: 41 63      mov.w	@r4,r3
08061f5a: 02 70      add	#2,r0
08061f5c: 02 eb      mov	#2,r11
08061f5e: b6 39      cmp/hi	r11,r9
08061f60: 35 08      mov.w	r3,@(r0,r8)
08061f62: 9e 90      mov.w	0x80620a2,r0  ; =400 (0x190)
08061f64: 8e 03      mov.l	@(r0,r8),r3
08061f66: e0 70      add	#-32,r0
08061f68: 36 08      mov.l	r3,@(r0,r8)
08061f6a: 24 70      add	#36,r0
08061f6c: 8c 06      mov.b	@(r0,r8),r6
08061f6e: e0 70      add	#-32,r0
08061f70: 64 08      mov.b	r6,@(r0,r8)
08061f72: 21 70      add	#33,r0
08061f74: 8c 01      mov.b	@(r0,r8),r1
08061f76: e0 70      add	#-32,r0
08061f78: 14 08      mov.b	r1,@(r0,r8)
08061f7a: 21 70      add	#33,r0
08061f7c: 8d 02      mov.w	@(r0,r8),r2
08061f7e: e0 70      add	#-32,r0
08061f80: 25 08      mov.w	r2,@(r0,r8)
08061f82: 2b 70      add	#43,r0
08061f84: 00 e2      mov	#0,r2
08061f86: 02 8d      bt.s	0x8061f8e
08061f88: 24 08      mov.b	r2,@(r0,r8)
08061f8a: df a0      bra	0x806214c
08061f8c: 09 00      nop
08061f8e: ff 70      add	#-1,r0
=== hfs_03_rev (0x8061dac) ===
08061dac: 86 2f      mov.l	r8,@-r15
08061dae: 18 e0      mov	#24,r0
08061db0: 96 2f      mov.l	r9,@-r15
08061db2: 43 68      mov	r4,r8
08061db4: a6 2f      mov.l	r10,@-r15
08061db6: 63 6a      mov	r6,r10
08061db8: b6 2f      mov.l	r11,@-r15
08061dba: 01 e4      mov	#1,r4
08061dbc: 22 4f      sts.l	pr,@-r15
08061dbe: fc 7f      add	#-4,r15
08061dc0: 03 e2      mov	#3,r2
08061dc2: fc 06      mov.b	@(r0,r15),r6
08061dc4: 00 eb      mov	#0,r11
08061dc6: 6c 63      extu.b	r6,r3
08061dc8: 33 60      mov	r3,r0
08061dca: 01 40      shlr	r0
08061dcc: 01 c9      and	#1,r0
08061dce: 39 24      and	r3,r4
08061dd0: 0c 34      add	r0,r4
08061dd2: 33 60      mov	r3,r0
08061dd4: 09 40      shlr2	r0
08061dd6: 43 65      mov	r4,r5
08061dd8: 01 c9      and	#1,r0
08061dda: 0c 35      add	r0,r5
08061ddc: 33 60      mov	r3,r0
08061dde: 09 40      shlr2	r0
08061de0: 53 66      mov	r5,r6
08061de2: 01 40      shlr	r0
08061de4: 01 c9      and	#1,r0
08061de6: 0c 36      add	r0,r6
08061de8: 73 60      mov	r7,r0
08061dea: ff 70      add	#-1,r0
08061dec: 0d 61      extu.w	r0,r1
08061dee: 26 31      cmp/hi	r2,r1
08061df0: 3d 8d      bt.s	0x8061e6e
08061df2: b1 2f      mov.w	r11,@r15
08061df4: 26 d9      mov.l	0x8061e90,r9  ; =memcpy
08061df6: 63 65      mov	r6,r5
08061df8: f3 64      mov	r15,r4
08061dfa: ac 35      add	r10,r5
08061dfc: 0b 49      jsr	@r9  => CALL memcpy
08061dfe: 02 e6      mov	#2,r6
08061e00: 42 95      mov.w	0x8061e88,r5  ; =188 (0xbc)
08061e02: 83 69      mov	r8,r9
08061e04: 41 90      mov.w	0x8061e8a,r0  ; =420 (0x1a4)
08061e06: 83 63      mov	r8,r3
08061e08: 5c 39      add	r5,r9
08061e0a: 00 e2      mov	#0,r2
08061e0c: 9b 51      mov.l	@(44,r9),r1
08061e0e: 16 08      mov.l	r1,@(r0,r8)
08061e10: 05 70      add	#5,r0
08061e12: b4 08      mov.b	r11,@(r0,r8)
08061e14: ff 70      add	#-1,r0
08061e16: 39 9b      mov.w	0x8061e8c,r11  ; =426 (0x1aa)
08061e18: 24 08      mov.b	r2,@(r0,r8)
08061e1a: bc 33      add	r11,r3
08061e1c: 20 23      mov.b	r2,@r3
08061e1e: a0 60      mov.b	@r10,r0
08061e20: 02 88      cmp/eq	#2,r0
08061e22: 21 89      bt	0x8061e68
08061e24: 1b d0      mov.l	0x8061e94,r0  ; =0x806954c
08061e26: 1c db      mov.l	0x8061e98,r11  ; =0x806a424
08061e28: 0b 40      jsr	@r0  => CALL 0x806954c
08061e2a: f8 7f      add	#-8,r15
08061e2c: 2d 91      mov.w	0x8061e8a,r1  ; =420 (0x1a4)
08061e2e: 08 e2      mov	#8,r2
08061e30: 9b 57      mov.l	@(44,r9),r7
08061e32: 03 e5      mov	#3,r5
08061e34: 8c 31      add	r8,r1
08061e36: 21 1f      mov.l	r2,@(4,r15)
08061e38: 12 2f      mov.l	r1,@r15
08061e3a: 03 64      mov	r0,r4
08061e3c: 0b 4b      jsr	@r11  => CALL 0x806a424
08061e3e: 05 e6      mov	#5,r6
=== hfs_0f_temp (0x8061b38) ===
08061b38: 86 2f      mov.l	r8,@-r15
08061b3a: 20 e2      mov	#32,r2
08061b3c: 96 2f      mov.l	r9,@-r15
08061b3e: 73 60      mov	r7,r0
08061b40: a6 2f      mov.l	r10,@-r15
08061b42: 10 88      cmp/eq	#16,r0
08061b44: b6 2f      mov.l	r11,@-r15
08061b46: 43 68      mov	r4,r8
08061b48: c6 2f      mov.l	r12,@-r15
08061b4a: 00 ec      mov	#0,r12
08061b4c: d6 2f      mov.l	r13,@-r15
08061b4e: 63 6d      mov	r6,r13
08061b50: 22 4f      sts.l	pr,@-r15
08061b52: fc 7f      add	#-4,r15
08061b54: fc 32      add	r15,r2
08061b56: 20 61      mov.b	@r2,r1
08061b58: c1 2f      mov.w	r12,@r15
08061b5a: 52 8f      bf.s	0x8061c02
08061b5c: 1c 6b      extu.b	r1,r11
08061b5e: 3d da      mov.l	0x8061c54,r10  ; =memcpy
08061b60: 63 65      mov	r6,r5
08061b62: f3 64      mov	r15,r4
08061b64: 10 75      add	#16,r5
08061b66: 0b 4a      jsr	@r10  => CALL memcpy
08061b68: 02 e6      mov	#2,r6
08061b6a: 6e 90      mov.w	0x8061c4a,r0  ; =232 (0xe8)
08061b6c: b3 67      mov	r11,r7
08061b6e: 01 47      shlr	r7
08061b70: 01 e2      mov	#1,r2
08061b72: 8e 01      mov.l	@(r0,r8),r1
08061b74: 79 22      and	r7,r2
08061b76: 69 90      mov.w	0x8061c4c,r0  ; =428 (0x1ac)
08061b78: 28 22      tst	r2,r2
08061b7a: 16 08      mov.l	r1,@(r0,r8)
08061b7c: 05 70      add	#5,r0
08061b7e: 2c 8f      bf.s	0x8061bda
08061b80: c4 08      mov.b	r12,@(r0,r8)
08061b82: 64 90      mov.w	0x8061c4e,r0  ; =432 (0x1b0)
08061b84: 03 eb      mov	#3,r11
08061b86: b4 08      mov.b	r11,@(r0,r8)
08061b88: 02 70      add	#2,r0
08061b8a: 24 08      mov.b	r2,@(r0,r8)
08061b8c: 32 d9      mov.l	0x8061c58,r9  ; =0x806954c
08061b8e: 33 dd      mov.l	0x8061c5c,r13  ; =0x806a424
08061b90: 0b 49      jsr	@r9  => CALL 0x806954c
08061b92: f8 7f      add	#-8,r15
08061b94: 59 95      mov.w	0x8061c4a,r5  ; =232 (0xe8)
08061b96: 03 62      mov	r0,r2
08061b98: 58 94      mov.w	0x8061c4c,r4  ; =428 (0x1ac)
08061b9a: 08 e3      mov	#8,r3
08061b9c: 83 60      mov	r8,r0
08061b9e: 0a e6      mov	#10,r6
08061ba0: 8c 34      add	r8,r4
08061ba2: 5e 07      mov.l	@(r0,r5),r7
08061ba4: 31 1f      mov.l	r3,@(4,r15)
08061ba6: 03 e5      mov	#3,r5
08061ba8: 42 2f      mov.l	r4,@r15
08061baa: 0b 4d      jsr	@r13  => CALL 0x806a424
08061bac: 23 64      mov	r2,r4
08061bae: 82 6c      mov.l	@r8,r12
08061bb0: 08 7f      add	#8,r15
08061bb2: 40 7c      add	#64,r12
08061bb4: c6 5a      mov.l	@(24,r12),r10
08061bb6: 0b 4a      jsr	@r10  => CALL memcpy
08061bb8: 83 64      mov	r8,r4
08061bba: 82 61      mov.l	@r8,r1
08061bbc: 83 64      mov	r8,r4
08061bbe: 28 d6      mov.l	0x8061c60,r6  ; =0x21008
08061bc0: 1d 57      mov.l	@(52,r1),r7
08061bc2: 0b 47      jsr	@r7
08061bc4: 83 65      mov	r8,r5
08061bc6: 00 e0      mov	#0,r0
08061bc8: 04 7f      add	#4,r15
08061bca: 26 4f      lds.l	@r15+,pr
08061bcc: f6 6d      mov.l	@r15+,r13
08061bce: f6 6c      mov.l	@r15+,r12
08061bd0: f6 6b      mov.l	@r15+,r11
08061bd2: f6 6a      mov.l	@r15+,r10
08061bd4: f6 69      mov.l	@r15+,r9
08061bd6: 0b 00      rts
08061bd8: f6 68      mov.l	@r15+,r8
08061bda: 38 99      mov.w	0x8061c4e,r9  ; =432 (0x1b0)
08061bdc: 83 65      mov	r8,r5
08061bde: d3 64      mov	r13,r4
08061be0: 00 e6      mov	#0,r6
08061be2: 9c 35      add	r9,r5
08061be4: 1f d3      mov.l	0x8061c64,r3  ; =0x66666667
08061be6: 60 25      mov.b	r6,@r5
08061be8: 02 74      add	#2,r4
08061bea: 41 6d      mov.w	@r4,r13
08061bec: 30 90      mov.w	0x8061c50,r0  ; =434 (0x1b2)
08061bee: 05 7d      add	#5,r13
08061bf0: 3d 3d      dmuls.l	r3,r13
08061bf2: 0a 0c      sts	mach,r12
08061bf4: 21 4c      shar	r12
08061bf6: 21 4c      shar	r12
08061bf8: 00 4d      shll	r13
08061bfa: da 3d      subc	r13,r13
08061bfc: d8 3c      sub	r13,r12
08061bfe: c5 af      bra	0x8061b8c
08061c00: c4 08      mov.b	r12,@(r0,r8)
08061c02: 19 d9      mov.l	0x8061c68,r9  ; =0x80bc030
08061c04: 0a e4      mov	#10,r4
08061c06: 17 d8      mov.l	0x8061c64,r8  ; =0x66666667
08061c08: 92 6b      mov.l	@r9,r11
08061c0a: b3 67      mov	r11,r7
08061c0c: 01 77      add	#1,r7
08061c0e: 8d 37      dmuls.l	r8,r7
08061c10: 73 66      mov	r7,r6
08061c12: 0a 05      sts	mach,r5
08061c14: 21 45      shar	r5
08061c16: 21 45      shar	r5
08061c18: 00 46      shll	r6
08061c1a: 6a 36      subc	r6,r6
08061c1c: 68 35      sub	r6,r5
08061c1e: 47 05      mul.l	r4,r5
=== hfs_10_3dacc (0x80621c8) ===
080621c8: 86 2f      mov.l	r8,@-r15
080621ca: 73 60      mov	r7,r0
080621cc: 96 2f      mov.l	r9,@-r15
080621ce: 0e 88      cmp/eq	#14,r0
080621d0: a6 2f      mov.l	r10,@-r15
080621d2: 43 69      mov	r4,r9
080621d4: b6 2f      mov.l	r11,@-r15
080621d6: 63 6b      mov	r6,r11
080621d8: 22 4f      sts.l	pr,@-r15
080621da: 02 8d      bt.s	0x80621e2
080621dc: fc 7f      add	#-4,r15
080621de: 7c a2      bra	0x80626da
080621e0: 73 65      mov	r7,r5
080621e2: ec 92      mov.w	0x80623be,r2  ; =188 (0xbc)
080621e4: 43 68      mov	r4,r8
080621e6: 2c 38      add	r2,r8
080621e8: 81 50      mov.l	@(4,r8),r0
080621ea: 08 20      tst	r0,r0
080621ec: 02 8f      bf.s	0x80621f4
080621ee: 63 65      mov	r6,r5
080621f0: 1f a1      bra	0x8062432
080621f2: 09 00      nop
080621f4: 78 d0      mov.l	0x80623d8,r0  ; =memcpy
080621f6: e3 91      mov.w	0x80623c0,r1  ; =288 (0x120)
080621f8: 0e e6      mov	#14,r6
080621fa: 0b 40      jsr	@r0  => CALL memcpy
080621fc: 1c 34      add	r1,r4
080621fe: e0 90      mov.w	0x80623c2,r0  ; =324 (0x144)
08062200: 00 e7      mov	#0,r7
08062202: 8b 5a      mov.l	@(44,r8),r10
08062204: a6 09      mov.l	r10,@(r0,r9)
08062206: 04 70      add	#4,r0
08062208: 74 09      mov.b	r7,@(r0,r9)
0806220a: 01 70      add	#1,r0
0806220c: 74 09      mov.b	r7,@(r0,r9)
0806220e: e3 70      add	#-29,r0
08062210: 9d 06      mov.w	@(r0,r9),r6
08062212: 1e 70      add	#30,r0
08062214: 65 09      mov.w	r6,@(r0,r9)
08062216: f6 70      add	#-10,r0
08062218: 9d 03      mov.w	@(r0,r9),r3
0806221a: 6d 65      extu.w	r6,r5
0806221c: 3d 64      extu.w	r3,r4
0806221e: 53 63      mov	r5,r3
08062220: 46 35      cmp/hi	r4,r5
08062222: 02 8d      bt.s	0x806222a
08062224: 48 33      sub	r4,r3
08062226: 6d d8      mov.l	0x80623dc,r8  ; =0x10000
08062228: 8c 33      add	r8,r3
0806222a: 6d d4      mov.l	0x80623e0,r4  ; =__fpscr_values
0806222c: ca 90      mov.w	0x80623c4,r0  ; =196 (0xc4)
0806222e: ca 96      mov.w	0x80623c6,r6  ; =252 (0xfc)
08062230: 66 44      lds.l	@r4+,fpscr
08062232: 9c 36      add	r9,r6
08062234: 9e 07      mov.l	@(r0,r9),r7
08062236: 69 52      mov.l	@(36,r6),r2
08062238: 6e 55      mov.l	@(56,r6),r5
0806223a: 01 47      shlr	r7
0806223c: 5a 47      lds	r7,fpul
0806223e: fc 74      add	#-4,r4
08062240: 58 32      sub	r5,r2
08062242: 0d f0      fsts	fpul,fr0
08062244: 04 74      add	#4,r4
08062246: 5a 42      lds	r2,fpul
08062248: 2d f4      float	fpul,fr4
0806224a: 5a 43      lds	r3,fpul
0806224c: 66 44      lds.l	@r4+,fpscr
0806224e: 11 43      cmp/pz	r3
08062250: 02 8d      bt.s	0x8062258
08062252: 2d f6      float	fpul,fr6
08062254: 3c a2      bra	0x80626d0
08062256: 09 00      nop
08062258: bd f6      fcnvds	dr6,fpul
0806225a: 61 da      mov.l	0x80623e0,r10  ; =__fpscr_values
0806225c: 60 d1      mov.l	0x80623e0,r1  ; =__fpscr_values
0806225e: b3 90      mov.w	0x80623c8,r0  ; =200 (0xc8)
08062260: 0d f7      fsts	fpul,fr7
08062262: 66 4a      lds.l	@r10+,fpscr
08062264: 1d f0      flds	fr0,fpul
08062266: fc 7a      add	#-4,r10
08062268: 73 f4      fdiv	fr7,fr4
0806226a: 04 7a      add	#4,r10
0806226c: 66 4a      lds.l	@r10+,fpscr
0806226e: 2d f6      float	fpul,fr6
08062270: bd f6      fcnvds	dr6,fpul
08062272: 0d f5      fsts	fpul,fr5
08062274: 66 41      lds.l	@r1+,fpscr
08062276: 51 f4      fsub	fr5,fr4
08062278: 96 f3      fmov	@(r0,r9),fr3
0806227a: 5a c7      mova	0x80623e4,r0
0806227c: 09 f1      fmov	@r0+,fr1
0806227e: 4c f2      fmov	fr4,fr2
08062280: 32 f2      fmul	fr3,fr2
08062282: 25 f1      fcmp/gt	fr2,fr1
08062284: 02 8f      bf.s	0x806228c
08062286: fc 71      add	#-4,r1
08062288: b8 a1      bra	0x80625fc
0806228a: 11 43      cmp/pz	r3
0806228c: 04 71      add	#4,r1
0806228e: 54 d5      mov.l	0x80623e0,r5  ; =__fpscr_values
08062290: 66 41      lds.l	@r1+,fpscr
08062292: 98 9a      mov.w	0x80623c6,r10  ; =252 (0xfc)
08062294: 11 43      cmp/pz	r3
08062296: 9c 3a      add	r9,r10
08062298: 09 f5      fmov	@r0+,fr5
0806229a: 09 f4      fmov	@r0+,fr4
0806229c: 1d f2      flds	fr2,fpul
0806229e: ad f8      fcnvsd	fpul,dr8
080622a0: 93 90      mov.w	0x80623ca,r0  ; =332 (0x14c)
080622a2: 40 f8      fadd	fr4,fr8
080622a4: 3d f8      ftrc	fr8,fpul
080622a6: 5a 01      sts	fpul,r1
080622a8: 16 09      mov.l	r1,@(r0,r9)
080622aa: 66 45      lds.l	@r5+,fpscr
080622ac: aa 56      mov.l	@(40,r10),r6
080622ae: af 57      mov.l	@(60,r10),r7
080622b0: fc 75      add	#-4,r5
080622b2: 78 36      sub	r7,r6
080622b4: 5a 46      lds	r6,fpul
080622b6: 04 75      add	#4,r5
080622b8: 2d f4      float	fpul,fr4
080622ba: 5a 43      lds	r3,fpul
080622bc: 66 45      lds.l	@r5+,fpscr
080622be: 02 8d      bt.s	0x80622c6
080622c0: 2d f6      float	fpul,fr6
080622c2: ba a1      bra	0x806263a
080622c4: 09 00      nop
080622c6: bd f6      fcnvds	dr6,fpul
080622c8: 45 d1      mov.l	0x80623e0,r1  ; =__fpscr_values
080622ca: 7d 90      mov.w	0x80623c8,r0  ; =200 (0xc8)
080622cc: 0d f5      fsts	fpul,fr5
080622ce: 66 41      lds.l	@r1+,fpscr
