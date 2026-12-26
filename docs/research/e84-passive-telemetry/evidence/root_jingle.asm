081eb060: 8d 51      mov.l	@(52,r8),r1
081eb062: 18 21      tst	r1,r1
081eb064: 46 89      bt	0x81eb0f4
081eb066: b3 69      mov	r11,r9
081eb068: 40 dc      mov.l	0x81eb16c,r12	! 825a898  ; =0x825a898
081eb06a: 69 9b      mov.w	0x81eb140,r11	! fff  ; =4095 (0xfff)
081eb06c: fc 7f      add	#-4,r15
081eb06e: 7c 79      add	#124,r9
081eb070: 67 95      mov.w	0x81eb142,r5	! 232  ; =562 (0x232)
081eb072: 9f 54      mov.l	@(60,r9),r4
081eb074: b3 66      mov	r11,r6
081eb076: b2 2f      mov.l	r11,@r15
081eb078: 0b 4c      jsr	@r12  => CALL 0x825a898
081eb07a: b3 67      mov	r11,r7
081eb07c: 08 20      tst	r0,r0
081eb07e: 06 8f      bf.s	0x81eb08e
081eb080: 04 7f      add	#4,r15
081eb082: 3b d1      mov.l	0x81eb170,r1	! 80727d0  ; =0x80727d0
081eb084: 5e 94      mov.w	0x81eb144,r4	! 138  ; =312 (0x138)
081eb086: 3b d5      mov.l	0x81eb174,r5	! 842bab8  ; 'CPJingleDevCtrl.cpp'
081eb088: 3b d6      mov.l	0x81eb178,r6	! 842bacc  ; "Can't set group notification on FBlock Vehicle property PDCAcousticMessage"
081eb08a: 0b 41      jsr	@r1  => CALL 0x80727d0
081eb08c: 09 00      nop
081eb08e: 8e 51      mov.l	@(56,r8),r1
081eb090: 18 21      tst	r1,r1
081eb092: 2f 89      bt	0x81eb0f4
081eb094: fc 7f      add	#-4,r15
081eb096: 53 96      mov.w	0x81eb140,r6	! fff  ; =4095 (0xfff)
081eb098: 9f 54      mov.l	@(60,r9),r4
081eb09a: 54 95      mov.w	0x81eb146,r5	! 22b  ; =555 (0x22b)
081eb09c: 63 67      mov	r6,r7
081eb09e: 0b 4c      jsr	@r12  => CALL 0x825a898
081eb0a0: b2 2f      mov.l	r11,@r15
081eb0a2: 08 20      tst	r0,r0
081eb0a4: 06 8f      bf.s	0x81eb0b4
081eb0a6: 04 7f      add	#4,r15
081eb0a8: 31 d1      mov.l	0x81eb170,r1	! 80727d0  ; =0x80727d0
081eb0aa: 4d 94      mov.w	0x81eb148,r4	! 13d  ; =317 (0x13d)
081eb0ac: 31 d5      mov.l	0x81eb174,r5	! 842bab8  ; 'CPJingleDevCtrl.cpp'
081eb0ae: 33 d6      mov.l	0x81eb17c,r6	! 842bb18  ; "Can't set group notification on FBlock Vehicle property EngineStatus"
081eb0b0: 0b 41      jsr	@r1  => CALL 0x80727d0
081eb0b2: 09 00      nop
081eb0b4: 44 96      mov.w	0x81eb140,r6	! fff  ; =4095 (0xfff)
081eb0b6: fc 7f      add	#-4,r15
081eb0b8: 9f 54      mov.l	@(60,r9),r4
081eb0ba: 46 95      mov.w	0x81eb14a,r5	! 228  ; =552 (0x228)
081eb0bc: 63 67      mov	r6,r7
081eb0be: 0b 4c      jsr	@r12  => CALL 0x825a898
081eb0c0: b2 2f      mov.l	r11,@r15
081eb0c2: 08 20      tst	r0,r0
081eb0c4: 06 8f      bf.s	0x81eb0d4
081eb0c6: 04 7f      add	#4,r15
081eb0c8: 29 d1      mov.l	0x81eb170,r1	! 80727d0  ; =0x80727d0
081eb0ca: 3f 94      mov.w	0x81eb14c,r4	! 140  ; =320 (0x140)
081eb0cc: 29 d5      mov.l	0x81eb174,r5	! 842bab8  ; 'CPJingleDevCtrl.cpp'
081eb0ce: 2c d6      mov.l	0x81eb180,r6	! 842bb60  ; "Can't set group notification on FBlock Vehicle property GearBox"
081eb0d0: 0b 41      jsr	@r1  => CALL 0x80727d0
081eb0d2: 09 00      nop
081eb0d4: 34 96      mov.w	0x81eb140,r6	! fff  ; =4095 (0xfff)
081eb0d6: fc 7f      add	#-4,r15
081eb0d8: 9f 54      mov.l	@(60,r9),r4
081eb0da: 38 95      mov.w	0x81eb14e,r5	! 22c  ; =556 (0x22c)
081eb0dc: 63 67      mov	r6,r7
081eb0de: 0b 4c      jsr	@r12  => CALL 0x825a898
081eb0e0: b2 2f      mov.l	r11,@r15
081eb0e2: 08 20      tst	r0,r0
081eb0e4: 06 8f      bf.s	0x81eb0f4
081eb0e6: 04 7f      add	#4,r15
081eb0e8: 21 d1      mov.l	0x81eb170,r1	! 80727d0  ; =0x80727d0
081eb0ea: 31 94      mov.w	0x81eb150,r4	! 143  ; =323 (0x143)
081eb0ec: 21 d5      mov.l	0x81eb174,r5	! 842bab8  ; 'CPJingleDevCtrl.cpp'
081eb0ee: 25 d6      mov.l	0x81eb184,r6	! 842bba0  ; "Can't set group notification on FBlock Vehicle property ReverseGear"
081eb0f0: 0b 41      jsr	@r1  => CALL 0x80727d0
081eb0f2: 09 00      nop
081eb0f4: 4f a2      bra	0x81eb596
081eb0f6: 09 00      nop
081eb0f8: 1a d1      mov.l	0x81eb164,r1	! 806e238  ; =0x806e238
081eb0fa: 23 d5      mov.l	0x81eb188,r5	! 842bbe4  ; 'Jingle: Vehicle REASON_DISCONNECTED'
081eb0fc: 23 d8      mov.l	0x81eb18c,r8	! 8088fb8  ; =0x8088fb8
081eb0fe: 0b 41      jsr	@r1  => CALL 0x806e238
081eb100: e3 64      mov	r14,r4
081eb102: 26 91      mov.w	0x81eb152,r1	! 9c4  ; =2500 (0x9c4)
081eb104: b3 64      mov	r11,r4
081eb106: 0b 48      jsr	@r8  => CALL 0x8088fb8
081eb108: 1c 34      add	r1,r4
081eb10a: 23 91      mov.w	0x81eb154,r1	! 9b4  ; =2484 (0x9b4)
081eb10c: b3 64      mov	r11,r4
081eb10e: 0b 48      jsr	@r8  => CALL 0x8088fb8
081eb110: 1c 34      add	r1,r4
081eb112: 20 90      mov.w	0x81eb156,r0	! a04  ; =2564 (0xa04)
081eb114: b3 64      mov	r11,r4
081eb116: 1f 91      mov.w	0x81eb158,r1	! a08  ; =2568 (0xa08)
081eb118: a6 0b      mov.l	r10,@(r0,r11)
081eb11a: 0b 48      jsr	@r8  => CALL 0x8088fb8
081eb11c: 1c 34      add	r1,r4
081eb11e: 3a a2      bra	0x81eb596
081eb120: 09 00      nop
081eb122: 1a 71      add	#26,r1
081eb124: 11 61      mov.w	@r1,r1
081eb126: 1d 65      extu.w	r1,r5
081eb128: 0f 91      mov.w	0x81eb14a,r1	! 228  ; =552 (0x228)
081eb12a: 18 35      sub	r1,r5
081eb12c: 0a e1      mov	#10,r1
081eb12e: 16 35      cmp/hi	r1,r5
081eb130: f5 8d      bt.s	0x81eb11e
081eb132: 53 61      mov	r5,r1
081eb134: 16 c7      mova	0x81eb190,r0
081eb136: 1c 31      add	r1,r1
081eb138: 1d 01      mov.w	@(r0,r1),r1
081eb13a: 23 01      braf	r1
081eb13c: 09 00      nop
081eb13e: bc 09      mov.b	@(r0,r11),r9
081eb140: ff 0f      mac.l	@r15+,@r15+
081eb142: 32 02      stc	ssr,r2
081eb144: 38 01      .word 0x0138
081eb146: 2b 02      .word 0x022b
081eb148: 3d 01      mov.w	@(r0,r3),r1
081eb14a: 28 02      .word 0x0228
081eb14c: 40 01      .word 0x0140
081eb14e: 2c 02      mov.b	@(r0,r2),r2
081eb150: 43 01      .word 0x0143
081eb152: c4 09      mov.b	r12,@(r0,r9)
081eb154: b4 09      mov.b	r11,@(r0,r9)
081eb156: 04 0a      mov.b	r0,@(r0,r10)
081eb158: 08 0a      .word 0x0a08
081eb15a: 09 00      nop
081eb15c: 48 dc      mov.l	0x81eb280,r12	! 341c400b  ; =0x341c400b
081eb15e: 06 08      mov.l	r0,@(r0,r8)
081eb160: 48 8c      .word 0x8c48
081eb162: 4a 08      .word 0x084a
081eb164: 38 e2      mov	#56,r2
081eb166: 06 08      mov.l	r0,@(r0,r8)
081eb168: 94 ba      bsr	0x81ea694
081eb16a: 42 08      stc	spc,r8
081eb16c: 98 a8      bra	0x81ea2a0
081eb16e: 25 08      mov.w	r2,@(r0,r8)
081eb170: d0 27      mov.b	r13,@r7
081eb172: 07 08      mul.l	r0,r8
081eb174: b8 ba      bsr	0x81ea6e8
081eb176: 42 08      stc	spc,r8
081eb178: cc ba      bsr	0x81ea714
081eb17a: 42 08      stc	spc,r8
081eb17c: 18 bb      bsr	0x81ea7b0
081eb17e: 42 08      stc	spc,r8
081eb180: 60 bb      bsr	0x81ea844
081eb182: 42 08      stc	spc,r8
081eb184: a0 bb      bsr	0x81ea8c8
081eb186: 42 08      stc	spc,r8
081eb188: e4 bb      bsr	0x81ea954
081eb18a: 42 08      stc	spc,r8
081eb18c: b8 8f      bf.s	0x81eb100
081eb18e: 08 08      .word 0x0808
081eb190: 60 01      .word 0x0160
081eb192: 58 04      .word 0x0458
081eb194: 58 04      .word 0x0458
081eb196: f4 00      mov.b	r15,@(r0,r0)
081eb198: 36 02      mov.l	r3,@(r0,r2)
081eb19a: 58 04      .word 0x0458
081eb19c: 58 04      .word 0x0458
081eb19e: 58 04      .word 0x0458
081eb1a0: 58 04      .word 0x0458
081eb1a2: 58 04      .word 0x0458
081eb1a4: 68 00      .word 0x0068
081eb1a6: 60 d9      mov.l	0x81eb328,r9	! 81880d8  ; =0x81880d8
081eb1a8: b3 68      mov	r11,r8
081eb1aa: 7c 78      add	#124,r8
081eb1ac: 5f da      mov.l	0x81eb32c,r10	! 808fb0c  ; =0x808fb0c
081eb1ae: 0b 49      jsr	@r9  => CALL 0x81880d8
081eb1b0: 8f 54      mov.l	@(60,r8),r4
081eb1b2: ae 91      mov.w	0x81eb312,r1	! 1d4  ; =468 (0x1d4)
081eb1b4: 03 64      mov	r0,r4
081eb1b6: 0b 4a      jsr	@r10  => CALL 0x808fb0c
081eb1b8: 1c 34      add	r1,r4
081eb1ba: 0c 60      extu.b	r0,r0
081eb1bc: 09 1e      mov.l	r0,@(36,r14)
081eb1be: 0b 49      jsr	@r9  => CALL 0x81880d8
081eb1c0: 8f 54      mov.l	@(60,r8),r4
081eb1c2: a7 91      mov.w	0x81eb314,r1	! 1ec  ; =492 (0x1ec)
081eb1c4: 03 64      mov	r0,r4
081eb1c6: 0b 4a      jsr	@r10  => CALL 0x808fb0c
081eb1c8: 1c 34      add	r1,r4
081eb1ca: 8f 54      mov.l	@(60,r8),r4
081eb1cc: 0b 49      jsr	@r9  => CALL 0x81880d8
081eb1ce: 0c 6d      extu.b	r0,r13
081eb1d0: a1 91      mov.w	0x81eb316,r1	! 1a4  ; =420 (0x1a4)
081eb1d2: 03 64      mov	r0,r4
081eb1d4: 0b 4a      jsr	@r10  => CALL 0x808fb0c
081eb1d6: 1c 34      add	r1,r4
081eb1d8: 8f 54      mov.l	@(60,r8),r4
081eb1da: 0b 49      jsr	@r9  => CALL 0x81880d8
081eb1dc: 0c 6c      extu.b	r0,r12
081eb1de: 9b 91      mov.w	0x81eb318,r1	! 1bc  ; =444 (0x1bc)
081eb1e0: 03 64      mov	r0,r4
081eb1e2: 0b 4a      jsr	@r10  => CALL 0x808fb0c
081eb1e4: 1c 34      add	r1,r4
081eb1e6: fc 7f      add	#-4,r15
081eb1e8: e9 55      mov.l	@(36,r14),r5
081eb1ea: 0c 60      extu.b	r0,r0
081eb1ec: f3 61      mov	r15,r1
081eb1ee: 02 2f      mov.l	r0,@r15
081eb1f0: b3 64      mov	r11,r4
081eb1f2: 4f d0      mov.l	0x81eb330,r0	! 81eaea4  ; =0x81eaea4
081eb1f4: d3 66      mov	r13,r6
081eb1f6: 0b 40      jsr	@r0  => CALL 0x81eaea4
081eb1f8: c3 67      mov	r12,r7
081eb1fa: 8e 91      mov.w	0x81eb31a,r1	! 978  ; =2424 (0x978)
081eb1fc: b3 64      mov	r11,r4
081eb1fe: 04 7f      add	#4,r15
081eb200: 08 1e      mov.l	r0,@(32,r14)
081eb202: 1c 34      add	r1,r4
081eb204: 4b d1      mov.l	0x81eb334,r1	! 81ed6f0  ; =0x81ed6f0
081eb206: e3 65      mov	r14,r5
081eb208: 0b 41      jsr	@r1  => CALL 0x81ed6f0
081eb20a: 20 75      add	#32,r5
081eb20c: e8 51      mov.l	@(32,r14),r1
081eb20e: 18 21      tst	r1,r1
081eb210: 08 8d      bt.s	0x81eb224
081eb212: b3 64      mov	r11,r4
081eb214: 82 91      mov.w	0x81eb31c,r1	! 9c4  ; =2500 (0x9c4)
081eb216: 82 95      mov.w	0x81eb31e,r5	! fa0  ; =4000 (0xfa0)
081eb218: 1c 34      add	r1,r4
081eb21a: 47 d1      mov.l	0x81eb338,r1	! 8089068  ; =0x8089068
081eb21c: 0b 41      jsr	@r1  => CALL 0x8089068
081eb21e: 01 e6      mov	#1,r6
081eb220: b9 a1      bra	0x81eb596
081eb222: 09 00      nop
081eb224: 7a 91      mov.w	0x81eb31c,r1	! 9c4  ; =2500 (0x9c4)
081eb226: 1c 34      add	r1,r4
081eb228: 44 d1      mov.l	0x81eb33c,r1	! 8088fb8  ; =0x8088fb8
081eb22a: 0b 41      jsr	@r1  => CALL 0x8088fb8
081eb22c: 09 00      nop
081eb22e: b2 a1      bra	0x81eb596
081eb230: 09 00      nop
081eb232: 75 91      mov.w	0x81eb320,r1	! 9bc  ; =2492 (0x9bc)
081eb234: bc 31      add	r11,r1
081eb236: 1d 50      mov.l	@(52,r1),r0
081eb238: 01 88      cmp/eq	#1,r0
081eb23a: 19 8b      bf	0x81eb270
081eb23c: 1e 50      mov.l	@(56,r1),r0
081eb23e: 01 88      cmp/eq	#1,r0
081eb240: 16 8f      bf.s	0x81eb270
081eb242: b3 61      mov	r11,r1
081eb244: 3e d0      mov.l	0x81eb340,r0	! 8187fa0  ; =0x8187fa0
081eb246: 7c 71      add	#124,r1
081eb248: 0b 40      jsr	@r0  => CALL 0x8187fa0
081eb24a: 1f 54      mov.l	@(60,r1),r4
081eb24c: 03 64      mov	r0,r4
081eb24e: 37 d0      mov.l	0x81eb32c,r0	! 808fb0c  ; =0x808fb0c
081eb250: 67 91      mov.w	0x81eb322,r1	! 18c  ; =396 (0x18c)
081eb252: 0b 40      jsr	@r0  => CALL 0x808fb0c
081eb254: 1c 34      add	r1,r4
081eb256: 02 88      cmp/eq	#2,r0
081eb258: 3a d6      mov.l	0x81eb344,r6	! 842bc08  ; 'On'
081eb25a: 00 89      bt	0x81eb25e
081eb25c: 3a d6      mov.l	0x81eb348,r6	! 842bc0c  ; 'Off'
081eb25e: 3b d1      mov.l	0x81eb34c,r1	! 806e238  ; =0x806e238
081eb260: 3b d5      mov.l	0x81eb350,r5	! 842bc10  ; 'CHBLogDevVehicle::EngineStatus(%s)'
081eb262: 0b 41      jsr	@r1  => CALL 0x806e238
081eb264: e3 64      mov	r14,r4
081eb266: 3b d1      mov.l	0x81eb354,r1	! 81eaee0  ; =0x81eaee0
081eb268: 0b 41      jsr	@r1  => CALL 0x81eaee0
081eb26a: b3 64      mov	r11,r4
081eb26c: 93 a1      bra	0x81eb596
081eb26e: 09 00      nop
081eb270: 33 d0      mov.l	0x81eb340,r0	! 8187fa0  ; =0x8187fa0
081eb272: b3 61      mov	r11,r1
081eb274: 7c 71      add	#124,r1
081eb276: 0b 40      jsr	@r0  => CALL 0x8187fa0
081eb278: 1f 54      mov.l	@(60,r1),r4
081eb27a: 03 64      mov	r0,r4
081eb27c: 2b d0      mov.l	0x81eb32c,r0	! 808fb0c  ; =0x808fb0c
081eb27e: 50 91      mov.w	0x81eb322,r1	! 18c  ; =396 (0x18c)
081eb280: 0b 40      jsr	@r0  => CALL 0x808fb0c
081eb282: 1c 34      add	r1,r4
081eb284: 4c 91      mov.w	0x81eb320,r1	! 9bc  ; =2492 (0x9bc)
081eb286: fc 7f      add	#-4,r15
081eb288: e3 64      mov	r14,r4
081eb28a: 33 d5      mov.l	0x81eb358,r5	! 842bc34  ; 'Jingle: EngineStatus (%d) not handled --> no Japan variant -- Japan=%d, Rueko=%d'
081eb28c: bc 31      add	r11,r1
081eb28e: 1d 57      mov.l	@(52,r1),r7
081eb290: 1e 51      mov.l	@(56,r1),r1
081eb292: 12 2f      mov.l	r1,@r15
081eb294: 31 d1      mov.l	0x81eb35c,r1	! 806e174  ; =0x806e174
081eb296: 0b 41      jsr	@r1  => CALL 0x806e174
081eb298: 0c 66      extu.b	r0,r6
081eb29a: 7c a1      bra	0x81eb596
081eb29c: 04 7f      add	#4,r15
081eb29e: 3f 91      mov.w	0x81eb320,r1	! 9bc  ; =2492 (0x9bc)
081eb2a0: bc 31      add	r11,r1
081eb2a2: 1d 50      mov.l	@(52,r1),r0
081eb2a4: 01 88      cmp/eq	#1,r0
081eb2a6: 1d 8b      bf	0x81eb2e4
081eb2a8: 1e 50      mov.l	@(56,r1),r0
081eb2aa: 01 88      cmp/eq	#1,r0
081eb2ac: 1a 8f      bf.s	0x81eb2e4
081eb2ae: b3 61      mov	r11,r1
081eb2b0: 2b d0      mov.l	0x81eb360,r0	! 8187ed0  ; =0x8187ed0
081eb2b2: 7c 71      add	#124,r1
081eb2b4: 36 98      mov.w	0x81eb324,r8	! 9fc  ; =2556 (0x9fc)
081eb2b6: 0b 40      jsr	@r0  => CALL 0x8187ed0
081eb2b8: 1f 54      mov.l	@(60,r1),r4
081eb2ba: 03 64      mov	r0,r4
081eb2bc: 1b d0      mov.l	0x81eb32c,r0	! 808fb0c  ; =0x808fb0c
081eb2be: 30 91      mov.w	0x81eb322,r1	! 18c  ; =396 (0x18c)
081eb2c0: bc 38      add	r11,r8
081eb2c2: 0b 40      jsr	@r0  => CALL 0x808fb0c
081eb2c4: 1c 34      add	r1,r4
081eb2c6: 02 88      cmp/eq	#2,r0
081eb2c8: 26 d6      mov.l	0x81eb364,r6	! 842bc88  ; 'RGear active'
081eb2ca: 29 01      movt	r1
081eb2cc: 01 8d      bt.s	0x81eb2d2
081eb2ce: 10 18      mov.l	r1,@(0,r8)
081eb2d0: 25 d6      mov.l	0x81eb368,r6	! 842bc98  ; 'RGear inactive'
081eb2d2: 1e d1      mov.l	0x81eb34c,r1	! 806e238  ; =0x806e238
081eb2d4: 25 d5      mov.l	0x81eb36c,r5	! 842bca8  ; 'Jingle: GearBox automatic (%s)'
081eb2d6: 0b 41      jsr	@r1  => CALL 0x806e238
081eb2d8: e3 64      mov	r14,r4
081eb2da: 1e d1      mov.l	0x81eb354,r1	! 81eaee0  ; =0x81eaee0
081eb2dc: 0b 41      jsr	@r1  => CALL 0x81eaee0
081eb2de: b3 64      mov	r11,r4
081eb2e0: 59 a1      bra	0x81eb596
081eb2e2: 09 00      nop
081eb2e4: 1e d0      mov.l	0x81eb360,r0	! 8187ed0  ; =0x8187ed0
081eb2e6: b3 61      mov	r11,r1
081eb2e8: 7c 71      add	#124,r1
081eb2ea: 0b 40      jsr	@r0  => CALL 0x8187ed0
081eb2ec: 1f 54      mov.l	@(60,r1),r4
081eb2ee: 03 64      mov	r0,r4
081eb2f0: 0e d0      mov.l	0x81eb32c,r0	! 808fb0c  ; =0x808fb0c
081eb2f2: 16 91      mov.w	0x81eb322,r1	! 18c  ; =396 (0x18c)
081eb2f4: 0b 40      jsr	@r0  => CALL 0x808fb0c
081eb2f6: 1c 34      add	r1,r4
081eb2f8: 12 91      mov.w	0x81eb320,r1	! 9bc  ; =2492 (0x9bc)
081eb2fa: fc 7f      add	#-4,r15
081eb2fc: e3 64      mov	r14,r4
081eb2fe: 1c d5      mov.l	0x81eb370,r5	! 842bcc8  ; 'Jingle: GearBox (%d) not handled --> no Japan variant -- Japan=%d, Rueko=%d'
081eb300: bc 31      add	r11,r1
081eb302: 1d 57      mov.l	@(52,r1),r7
081eb304: 1e 51      mov.l	@(56,r1),r1
081eb306: 12 2f      mov.l	r1,@r15
081eb308: 14 d1      mov.l	0x81eb35c,r1	! 806e174  ; =0x806e174
081eb30a: 0b 41      jsr	@r1  => CALL 0x806e174
081eb30c: 0c 66      extu.b	r0,r6
081eb30e: 42 a1      bra	0x81eb596
081eb310: 04 7f      add	#4,r15
081eb312: d4 01      mov.b	r13,@(r0,r1)
081eb314: ec 01      mov.b	@(r0,r14),r1
081eb316: a4 01      mov.b	r10,@(r0,r1)
081eb318: bc 01      mov.b	@(r0,r11),r1
081eb31a: 78 09      .word 0x0978
081eb31c: c4 09      mov.b	r12,@(r0,r9)
081eb31e: a0 0f      .word 0x0fa0
081eb320: bc 09      mov.b	@(r0,r11),r9
081eb322: 8c 01      mov.b	@(r0,r8),r1
081eb324: fc 09      mov.b	@(r0,r15),r9
081eb326: 09 00      nop
081eb328: d8 80      mov.b	r0,@(8,r13)
081eb32a: 18 08      .word 0x0818
081eb32c: 0c fb      fmov	fr0,fr11
081eb32e: 08 08      .word 0x0808
081eb330: a4 ae      bra	0x81eb07c
081eb332: 1e 08      mov.l	@(r0,r1),r8
081eb334: f0 d6      mov.l	0x81eb6f8,r6  ; 'Jingle: No PDC request received since the last playable PDC request 4s ago'
081eb336: 1e 08      mov.l	@(r0,r1),r8
081eb338: 68 90      mov.w	0x81eb40c,r0	! 6893  ; =26771 (0x6893)
081eb33a: 08 08      .word 0x0808
081eb33c: b8 8f      bf.s	0x81eb2b0
081eb33e: 08 08      .word 0x0808
081eb340: a0 7f      add	#-96,r15
081eb342: 18 08      .word 0x0818
081eb344: 08 bc      bsr	0x81eab58
081eb346: 42 08      stc	spc,r8
081eb348: 0c bc      bsr	0x81eab64
081eb34a: 42 08      stc	spc,r8
081eb34c: 38 e2      mov	#56,r2
081eb34e: 06 08      mov.l	r0,@(r0,r8)
081eb350: 10 bc      bsr	0x81eab74
081eb352: 42 08      stc	spc,r8
081eb354: e0 ae      bra	0x81eb118
081eb356: 1e 08      mov.l	@(r0,r1),r8
081eb358: 34 bc      bsr	0x81eabc4
081eb35a: 42 08      stc	spc,r8
081eb35c: 74 e1      mov	#116,r1
081eb35e: 06 08      mov.l	r0,@(r0,r8)
081eb360: d0 7e      add	#-48,r14
081eb362: 18 08      .word 0x0818
081eb364: 88 bc      bsr	0x81eac78
081eb366: 42 08      stc	spc,r8
081eb368: 98 bc      bsr	0x81eac9c
081eb36a: 42 08      stc	spc,r8
081eb36c: a8 bc      bsr	0x81eacc0
081eb36e: 42 08      stc	spc,r8
081eb370: c8 bc      bsr	0x81ead04
081eb372: 42 08      stc	spc,r8
081eb374: b9 91      mov.w	0x81eb4ea,r1  ; =2492 (0x9bc)
081eb376: bc 31      add	r11,r1
081eb378: 1d 50      mov.l	@(52,r1),r0
081eb37a: 01 88      cmp/eq	#1,r0
081eb37c: 1d 8b      bf	0x81eb3ba
081eb37e: 1e 50      mov.l	@(56,r1),r0
081eb380: 01 88      cmp/eq	#1,r0
081eb382: 1a 8f      bf.s	0x81eb3ba
081eb384: b3 61      mov	r11,r1
081eb386: 5d d0      mov.l	0x81eb4fc,r0  ; =0x8188008
081eb388: 7c 71      add	#124,r1
081eb38a: af 98      mov.w	0x81eb4ec,r8  ; =2556 (0x9fc)
081eb38c: 0b 40      jsr	@r0  => CALL 0x8188008
081eb38e: 1f 54      mov.l	@(60,r1),r4
081eb390: 03 64      mov	r0,r4
081eb392: 5b d0      mov.l	0x81eb500,r0  ; =0x808fb0c
081eb394: ab 91      mov.w	0x81eb4ee,r1  ; =396 (0x18c)
081eb396: bc 38      add	r11,r8
081eb398: 0b 40      jsr	@r0  => CALL 0x808fb0c
081eb39a: 1c 34      add	r1,r4
081eb39c: 02 88      cmp/eq	#2,r0
081eb39e: 59 d6      mov.l	0x81eb504,r6  ; 'RGear active'
081eb3a0: 29 00      movt	r0
081eb3a2: 01 8d      bt.s	0x81eb3a8
081eb3a4: 01 18      mov.l	r0,@(4,r8)
081eb3a6: 58 d6      mov.l	0x81eb508,r6  ; 'RGear inactive'
081eb3a8: 58 d1      mov.l	0x81eb50c,r1  ; =0x806e238
081eb3aa: 59 d5      mov.l	0x81eb510,r5  ; 'Jingle: ReverseGear manual (%s)'
081eb3ac: 0b 41      jsr	@r1  => CALL 0x806e238
081eb3ae: e3 64      mov	r14,r4
081eb3b0: 58 d1      mov.l	0x81eb514,r1  ; =0x81eaee0
081eb3b2: 0b 41      jsr	@r1  => CALL 0x81eaee0
081eb3b4: b3 64      mov	r11,r4
081eb3b6: ee a0      bra	0x81eb596
081eb3b8: 09 00      nop
081eb3ba: 50 d0      mov.l	0x81eb4fc,r0  ; =0x8188008
081eb3bc: b3 61      mov	r11,r1
081eb3be: 7c 71      add	#124,r1
081eb3c0: 0b 40      jsr	@r0  => CALL 0x8188008
081eb3c2: 1f 54      mov.l	@(60,r1),r4
081eb3c4: 03 64      mov	r0,r4
081eb3c6: 4e d0      mov.l	0x81eb500,r0  ; =0x808fb0c
081eb3c8: 91 91      mov.w	0x81eb4ee,r1  ; =396 (0x18c)
081eb3ca: 0b 40      jsr	@r0  => CALL 0x808fb0c
081eb3cc: 1c 34      add	r1,r4
081eb3ce: 8c 91      mov.w	0x81eb4ea,r1  ; =2492 (0x9bc)
081eb3d0: fc 7f      add	#-4,r15
081eb3d2: e3 64      mov	r14,r4
081eb3d4: 50 d5      mov.l	0x81eb518,r5  ; 'Jingle: ReverseGear (%d) not handled --> no Japan variant -- Japan=%d, Rueko=%d'
081eb3d6: bc 31      add	r11,r1
081eb3d8: 1d 57      mov.l	@(52,r1),r7
081eb3da: 1e 51      mov.l	@(56,r1),r1
081eb3dc: 12 2f      mov.l	r1,@r15
081eb3de: 4f d1      mov.l	0x81eb51c,r1  ; =0x806e174
081eb3e0: 0b 41      jsr	@r1  => CALL 0x806e174
081eb3e2: 0c 66      extu.b	r0,r6
081eb3e4: d7 a0      bra	0x81eb596
081eb3e6: 04 7f      add	#4,r15
081eb3e8: 4d d8      mov.l	0x81eb520,r8  ; =0x8088fb8
081eb3ea: b3 64      mov	r11,r4
081eb3ec: 80 91      mov.w	0x81eb4f0,r1  ; =2500 (0x9c4)
081eb3ee: 4b dc      mov.l	0x81eb51c,r12  ; =0x806e174
081eb3f0: 0b 48      jsr	@r8  => CALL 0x8088fb8
081eb3f2: 1c 34      add	r1,r4
081eb3f4: 7d 91      mov.w	0x81eb4f2,r1  ; =2484 (0x9b4)
081eb3f6: b3 64      mov	r11,r4
081eb3f8: 0b 48      jsr	@r8  => CALL 0x8088fb8
081eb3fa: 1c 34      add	r1,r4
081eb3fc: 7a 90      mov.w	0x81eb4f4,r0  ; =2564 (0xa04)
081eb3fe: 00 e1      mov	#0,r1
081eb400: b3 64      mov	r11,r4
081eb402: 16 0b      mov.l	r1,@(r0,r11)
081eb404: 77 91      mov.w	0x81eb4f6,r1  ; =2568 (0xa08)
081eb406: 0b 48      jsr	@r8  => CALL 0x8088fb8
081eb408: 1c 34      add	r1,r4
081eb40a: 93 61      mov	r9,r1
081eb40c: 93 68      mov	r9,r8
081eb40e: 18 71      add	#24,r1
081eb410: 95 56      mov.l	@(20,r9),r6
081eb412: 1a 78      add	#26,r8
081eb414: 11 67      mov.w	@r1,r7
081eb416: 81 61      mov.w	@r8,r1
081eb418: fc 7f      add	#-4,r15
081eb41a: 42 d5      mov.l	0x81eb524,r5  ; 'Jingle: Vehicle unhandled MOST event REASON: 0x%X, FBlockKey: 0x%X, Function: 0x%X in processEvent for Vehicle'
081eb41c: e3 64      mov	r14,r4
081eb41e: 1d 61      extu.w	r1,r1
081eb420: 12 2f      mov.l	r1,@r15
081eb422: 0b 4c      jsr	@r12  => CALL 0x806e174
081eb424: 7d 67      extu.w	r7,r7
081eb426: 81 61      mov.w	@r8,r1
081eb428: 1d 65      extu.w	r1,r5
081eb42a: 65 91      mov.w	0x81eb4f8,r1  ; =555 (0x22b)
081eb42c: 10 35      cmp/eq	r1,r5
081eb42e: 34 8d      bt.s	0x81eb49a
081eb430: 04 7f      add	#4,r15
081eb432: 17 35      cmp/gt	r1,r5
081eb434: 06 8d      bt.s	0x81eb444
081eb436: fd 71      add	#-3,r1
081eb438: 10 35      cmp/eq	r1,r5
081eb43a: 01 8b      bf	0x81eb440
081eb43c: 86 a0      bra	0x81eb54c
081eb43e: b3 69      mov	r11,r9
081eb440: a9 a0      bra	0x81eb596
081eb442: 09 00      nop
081eb444: 59 91      mov.w	0x81eb4fa,r1  ; =562 (0x232)
081eb446: 10 35      cmp/eq	r1,r5
081eb448: fa 8b      bf	0x81eb440
081eb44a: b3 69      mov	r11,r9
081eb44c: 36 da      mov.l	0x81eb528,r10  ; =0x81880d8
081eb44e: 7c 79      add	#124,r9
081eb450: e3 68      mov	r14,r8
081eb452: 9f 54      mov.l	@(60,r9),r4
081eb454: 0b 4a      jsr	@r10  => CALL 0x81880d8
081eb456: 04 78      add	#4,r8
081eb458: 03 64      mov	r0,r4
081eb45a: 34 d0      mov.l	0x81eb52c,r0  ; =0x80bcb0c
081eb45c: 0b 40      jsr	@r0  => CALL 0x80bcb0c
081eb45e: 09 00      nop
