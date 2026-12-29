08062a98: 24 a4      bra	0x80632e4
08062a9a: 06 08      mov.l	r0,@(r0,r8)
08062a9c: 00 10      mov.l	r0,@(0,r0)
08062a9e: 02 00      stc	sr,r0
08062aa0: 24 7d      add	#36,r13
08062aa2: 04 08      mov.b	r0,@(r0,r8)
08062aa4: 1c 9a      mov.w	0x8062ae0,r10	! 430b  ; =17163 (0x430b)
08062aa6: 0a 08      sts	mach,r8
08062aa8: 22 4f      sts.l	pr,@-r15
08062aaa: 04 e0      mov	#4,r0
08062aac: fc 01      mov.b	@(r0,r15),r1
08062aae: 63 63      mov	r6,r3
08062ab0: 38 23      tst	r3,r3
08062ab2: 5b 8d      bt.s	0x8062b6c
08062ab4: 1c 66      extu.b	r1,r6
08062ab6: 53 62      mov	r5,r2
08062ab8: ff 72      add	#-1,r2
08062aba: 0f e1      mov	#15,r1
08062abc: 16 32      cmp/hi	r1,r2
08062abe: 0d 89      bt	0x8062adc
08062ac0: 02 c7      mova	0x8062acc,r0
08062ac2: 2c 01      mov.b	@(r0,r2),r1
08062ac4: 1c 61      extu.b	r1,r1
08062ac6: 23 01      braf	r1
08062ac8: 09 00      nop
08062aca: 09 00      nop
08062acc: 32 42      stc.l	sgr,@-r2
08062ace: 52 12      mov.l	r5,@(8,r2)
08062ad0: 62 12      mov.l	r6,@(8,r2)
08062ad2: 12 12      mov.l	r1,@(8,r2)
08062ad4: 12 12      mov.l	r1,@(8,r2)
08062ad6: 12 72      add	#18,r2
08062ad8: 12 82      .word 0x8212
08062ada: 92 22      mov.l	r9,@r2
08062adc: 27 d3      mov.l	0x8062b7c,r3  ; =0x8047dfc
08062ade: 28 d4      mov.l	0x8062b80,r4  ; 'no valid ID for ch5_hfs! %i\n'
08062ae0: 0b 43      jsr	@r3  => CALL 0x8047dfc
08062ae2: 09 00      nop
08062ae4: 00 e0      mov	#0,r0
08062ae6: 26 4f      lds.l	@r15+,pr
08062ae8: 0b 00      rts
08062aea: 09 00      nop
08062aec: 25 d0      mov.l	0x8062b84,r0  ; =0x80621c8
08062aee: fc 7f      add	#-4,r15
08062af0: 62 2f      mov.l	r6,@r15
08062af2: 0b 40      jsr	@r0  => CALL 0x80621c8
08062af4: 33 66      mov	r3,r6
08062af6: 04 7f      add	#4,r15
08062af8: f5 af      bra	0x8062ae6
08062afa: 00 e0      mov	#0,r0
08062afc: 22 d0      mov.l	0x8062b88,r0  ; =0x80628ec
08062afe: fc 7f      add	#-4,r15
08062b00: 62 2f      mov.l	r6,@r15
08062b02: 0b 40      jsr	@r0  => CALL 0x80628ec
08062b04: 33 66      mov	r3,r6
08062b06: 04 7f      add	#4,r15
08062b08: ed af      bra	0x8062ae6
08062b0a: 00 e0      mov	#0,r0
08062b0c: 1f d0      mov.l	0x8062b8c,r0  ; =0x8061ea8
08062b0e: fc 7f      add	#-4,r15
08062b10: 62 2f      mov.l	r6,@r15
08062b12: 0b 40      jsr	@r0  => CALL 0x8061ea8
08062b14: 33 66      mov	r3,r6
08062b16: 04 7f      add	#4,r15
08062b18: e5 af      bra	0x8062ae6
08062b1a: 00 e0      mov	#0,r0
08062b1c: 1c d0      mov.l	0x8062b90,r0  ; =0x8061dac
08062b1e: fc 7f      add	#-4,r15
08062b20: 62 2f      mov.l	r6,@r15
08062b22: 0b 40      jsr	@r0  => CALL 0x8061dac
08062b24: 33 66      mov	r3,r6
08062b26: 04 7f      add	#4,r15
08062b28: dd af      bra	0x8062ae6
08062b2a: 00 e0      mov	#0,r0
08062b2c: 19 d0      mov.l	0x8062b94,r0  ; =0x8062750
08062b2e: fc 7f      add	#-4,r15
08062b30: 62 2f      mov.l	r6,@r15
08062b32: 0b 40      jsr	@r0  => CALL 0x8062750
08062b34: 33 66      mov	r3,r6
08062b36: 04 7f      add	#4,r15
08062b38: d5 af      bra	0x8062ae6
08062b3a: 00 e0      mov	#0,r0
08062b3c: 16 d0      mov.l	0x8062b98,r0  ; =0x8061d10
08062b3e: fc 7f      add	#-4,r15
08062b40: 62 2f      mov.l	r6,@r15
08062b42: 0b 40      jsr	@r0  => CALL 0x8061d10
08062b44: 33 66      mov	r3,r6
08062b46: 04 7f      add	#4,r15
08062b48: cd af      bra	0x8062ae6
08062b4a: 00 e0      mov	#0,r0
08062b4c: 13 d0      mov.l	0x8062b9c,r0  ; =0x8061c74
08062b4e: fc 7f      add	#-4,r15
08062b50: 62 2f      mov.l	r6,@r15
08062b52: 0b 40      jsr	@r0  => CALL 0x8061c74
08062b54: 33 66      mov	r3,r6
08062b56: 04 7f      add	#4,r15
08062b58: c5 af      bra	0x8062ae6
08062b5a: 00 e0      mov	#0,r0
08062b5c: 10 d0      mov.l	0x8062ba0,r0  ; =0x8061b38
08062b5e: fc 7f      add	#-4,r15
08062b60: 62 2f      mov.l	r6,@r15
08062b62: 0b 40      jsr	@r0  => CALL 0x8061b38
08062b64: 33 66      mov	r3,r6
08062b66: 04 7f      add	#4,r15
08062b68: bd af      bra	0x8062ae6
08062b6a: 00 e0      mov	#0,r0
08062b6c: 0d d2      mov.l	0x8062ba4,r2  ; =0x8047d24
08062b6e: 0e d4      mov.l	0x8062ba8,r4  ; 'CProcessCh5_hfs::interpretBuffer null pointer tag/subtag/length %u/%u/%u \n'
08062b70: 0b 42      jsr	@r2  => CALL 0x8047d24
08062b72: 09 00      nop
08062b74: 26 4f      lds.l	@r15+,pr
08062b76: 0b 00      rts
08062b78: 00 e0      mov	#0,r0
08062b7a: 09 00      nop
