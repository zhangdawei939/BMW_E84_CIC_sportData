08062400: 93 64      mov	r9,r4
08062402: 40 71      add	#64,r1
08062404: 16 5a      mov.l	@(24,r1),r10
08062406: 0b 4a      jsr	@r10
08062408: 08 7f      add	#8,r15
0806240a: 92 67      mov.l	@r9,r7
0806240c: 93 64      mov	r9,r4
0806240e: 6f d6      mov.l	0x80625cc,r6	! 21009  ; =0x21009
08062410: 7d 5b      mov.l	@(52,r7),r11
08062412: 0b 4b      jsr	@r11
08062414: 93 65      mov	r9,r5
08062416: d0 9a      mov.w	0x80625ba,r10	! bc  ; =188 (0xbc)
08062418: 93 60      mov	r9,r0
0806241a: ac 30      add	r10,r0
0806241c: 09 59      mov.l	@(36,r0),r9
0806241e: 01 79      add	#1,r9
08062420: 99 10      mov.l	r9,@(36,r0)
08062422: 00 e0      mov	#0,r0
08062424: 04 7f      add	#4,r15
08062426: 26 4f      lds.l	@r15+,pr
08062428: f6 6b      mov.l	@r15+,r11
0806242a: f6 6a      mov.l	@r15+,r10
0806242c: f6 69      mov.l	@r15+,r9
0806242e: 0b 00      rts
08062430: f6 68      mov.l	@r15+,r8
08062432: 67 d8      mov.l	0x80625d0,r8	! 8048288  ; =0x8048288
08062434: 67 da      mov.l	0x80625d4,r10	! 2064a  ; =0x2064a
08062436: 0b 48      jsr	@r8  => CALL 0x8048288
08062438: 09 00      nop
0806243a: 02 64      mov.l	@r0,r4
0806243c: 03 62      mov	r0,r2
0806243e: a3 65      mov	r10,r5
08062440: 7c 74      add	#124,r4
08062442: 41 50      mov.l	@(4,r4),r0
08062444: 0b 40      jsr	@r0
08062446: 23 64      mov	r2,r4
08062448: 02 61      mov.l	@r0,r1
0806244a: 03 63      mov	r0,r3
0806244c: ff e5      mov	#-1,r5
0806244e: 18 50      mov.l	@(32,r1),r0
08062450: 0b 40      jsr	@r0
08062452: 33 64      mov	r3,r4
08062454: 02 67      mov.l	@r0,r7
08062456: 03 65      mov	r0,r5
08062458: 76 50      mov.l	@(24,r7),r0
0806245a: 0b 40      jsr	@r0
0806245c: 53 64      mov	r5,r4
0806245e: 18 88      cmp/eq	#24,r0
08062460: 01 8b      bf	0x8062466
08062462: 19 a1      bra	0x8062698
08062464: 09 00      nop
08062466: 5c da      mov.l	0x80625d8,r10	! 8047d24  ; =0x8047d24
08062468: 18 e5      mov	#24,r5
0806246a: 5c d4      mov.l	0x80625dc,r4	! 80a983c  ; 'CProcessCh5::process3DAcceleration config length error config/idconfig %i/%i\n'
0806246c: 0b 4a      jsr	@r10  => CALL 0x8047d24
0806246e: 03 66      mov	r0,r6
08062470: a4 90      mov.w	0x80625bc,r0	! 168  ; =360 (0x168)
08062472: 08 e4      mov	#8,r4
08062474: 9e 05      mov.l	@(r0,r9),r5
08062476: 53 66      mov	r5,r6
08062478: f8 76      add	#-8,r6
0806247a: 46 36      cmp/hi	r4,r6
0806247c: 02 8f      bf.s	0x8062484
0806247e: 01 ea      mov	#1,r10
08062480: 03 a1      bra	0x806268a
08062482: 00 ea      mov	#0,r10
08062484: 99 97      mov.w	0x80625ba,r7	! bc  ; =188 (0xbc)
08062486: 93 62      mov	r9,r2
08062488: 7c 32      add	r7,r2
0806248a: 22 58      mov.l	@(8,r2),r8
0806248c: 88 28      tst	r8,r8
0806248e: 01 8b      bf	0x8062494
08062490: d9 a0      bra	0x8062646
08062492: a3 63      mov	r10,r3
08062494: 93 95      mov.w	0x80625be,r5	! 13c  ; =316 (0x13c)
08062496: 93 68      mov	r9,r8
08062498: 92 96      mov.w	0x80625c0,r6	! ff38  ; =-200 (0xff38)
0806249a: 5c 38      add	r5,r8
0806249c: 91 91      mov.w	0x80625c2,r1	! c1c  ; =3100 (0xc1c)
0806249e: 8a 55      mov.l	@(40,r8),r5
080624a0: 53 64      mov	r5,r4
080624a2: 6c 34      add	r6,r4
080624a4: 16 34      cmp/hi	r1,r4
080624a6: 01 8b      bf	0x80624ac
080624a8: db a0      bra	0x8062662
080624aa: 09 00      nop
080624ac: 8c 55      mov.l	@(48,r8),r5
080624ae: 89 97      mov.w	0x80625c4,r7	! 384  ; =900 (0x384)
080624b0: 53 63      mov	r5,r3
080624b2: 9c 73      add	#-100,r3
080624b4: 76 33      cmp/hi	r7,r3
080624b6: 01 8b      bf	0x80624bc
080624b8: df a0      bra	0x806267a
080624ba: 09 00      nop
080624bc: a3 60      mov	r10,r0
080624be: 01 88      cmp/eq	#1,r0
080624c0: a9 8b      bf	0x8062416
080624c2: 93 62      mov	r9,r2
080624c4: 79 91      mov.w	0x80625ba,r1	! bc  ; =188 (0xbc)
080624c6: 93 63      mov	r9,r3
080624c8: 1c 32      add	r1,r2
080624ca: a1 12      mov.l	r10,@(4,r2)
080624cc: 0c 71      add	#12,r1
080624ce: 8a 5a      mov.l	@(40,r8),r10
080624d0: 1c 33      add	r1,r3
080624d2: 5a 4a      lds	r10,fpul
080624d4: 11 4a      cmp/pz	r10
080624d6: 02 8d      bt.s	0x80624de
080624d8: 2d f4      float	fpul,fr4
080624da: 14 a1      bra	0x8062706
080624dc: 09 00      nop
080624de: 40 d6      mov.l	0x80625e0,r6	! 80bb620  ; =__fpscr_values
080624e0: bd f4      fcnvds	dr4,fpul
080624e2: 40 c7      mova	0x80625e4,r0
080624e4: 09 f5      fmov	@r0+,fr5
080624e6: 66 46      lds.l	@r6+,fpscr
080624e8: 22 54      mov.l	@(8,r2),r4
080624ea: 11 44      cmp/pz	r4
080624ec: fc 76      add	#-4,r6
080624ee: 0d f6      fsts	fpul,fr6
080624f0: 04 76      add	#4,r6
080624f2: 52 f6      fmul	fr5,fr6
080624f4: 66 46      lds.l	@r6+,fpscr
080624f6: 5a 44      lds	r4,fpul
080624f8: 02 8d      bt.s	0x8062500
080624fa: 2d f4      float	fpul,fr4
080624fc: fe a0      bra	0x80626fc
080624fe: 09 00      nop
08062500: bd f4      fcnvds	dr4,fpul
08062502: 37 d7      mov.l	0x80625e0,r7	! 80bb620  ; =__fpscr_values
08062504: 8c 55      mov.l	@(48,r8),r5
08062506: 0d f9      fsts	fpul,fr9
08062508: 11 45      cmp/pz	r5
0806250a: 66 47      lds.l	@r7+,fpscr
0806250c: 5a 45      lds	r5,fpul
0806250e: fc 77      add	#-4,r7
08062510: 93 f6      fdiv	fr9,fr6
08062512: 04 77      add	#4,r7
08062514: 66 47      lds.l	@r7+,fpscr
08062516: 02 8d      bt.s	0x806251e
08062518: 2d f4      float	fpul,fr4
0806251a: ea a0      bra	0x80626f2
0806251c: 09 00      nop
0806251e: bd f4      fcnvds	dr4,fpul
08062520: 2f d2      mov.l	0x80625e0,r2	! 80bb620  ; =__fpscr_values
08062522: b3 65      mov	r11,r5
08062524: 2e d8      mov.l	0x80625e0,r8	! 80bb620  ; =__fpscr_values
08062526: 30 db      mov.l	0x80625e8,r11	! 804478c  ; =memcpy
08062528: 93 64      mov	r9,r4
0806252a: 0d f1      fsts	fpul,fr1
0806252c: 04 78      add	#4,r8
0806252e: 66 42      lds.l	@r2+,fpscr
08062530: 0e e6      mov	#14,r6
08062532: 42 9a      mov.w	0x80625ba,r10	! bc  ; =188 (0xbc)
08062534: 13 f6      fdiv	fr1,fr6
08062536: 6a f3      fmov	fr6,@r3
08062538: 45 93      mov.w	0x80625c6,r3	! 134  ; =308 (0x134)
0806253a: 66 48      lds.l	@r8+,fpscr
0806253c: 0b 4b      jsr	@r11  => CALL memcpy
0806253e: 3c 34      add	r3,r4
08062540: 93 60      mov	r9,r0
08062542: ac 30      add	r10,r0
08062544: 09 59      mov.l	@(36,r0),r9
08062546: 01 79      add	#1,r9
08062548: 99 10      mov.l	r9,@(36,r0)
0806254a: 6b af      bra	0x8062424
0806254c: 00 e0      mov	#0,r0
0806254e: 24 d6      mov.l	0x80625e0,r6	! 80bb620  ; =__fpscr_values
08062550: 04 76      add	#4,r6
08062552: 4d f3      fneg	fr3
08062554: 66 46      lds.l	@r6+,fpscr
08062556: 1d f3      flds	fr3,fpul
08062558: ad f8      fcnvsd	fpul,dr8
0806255a: 24 c7      mova	0x80625ec,r0
0806255c: 09 fb      fmov	@r0+,fr11
0806255e: 09 fa      fmov	@r0+,fr10
08062560: a0 f8      fadd	fr10,fr8
08062562: 3d f8      ftrc	fr8,fpul
08062564: 5a 05      sts	fpul,r5
08062566: 5b 62      neg	r5,r2
08062568: 0a af      bra	0x8062380
0806256a: 26 17      mov.l	r2,@(24,r7)
0806256c: 1c d5      mov.l	0x80625e0,r5	! 80bb620  ; =__fpscr_values
0806256e: 2c f7      fmov	fr2,fr7
08062570: 11 43      cmp/pz	r3
08062572: 04 75      add	#4,r5
08062574: 4d f7      fneg	fr7
08062576: 66 45      lds.l	@r5+,fpscr
08062578: 19 d6      mov.l	0x80625e0,r6	! 80bb620  ; =__fpscr_values
0806257a: 20 98      mov.w	0x80625be,r8	! 13c  ; =316 (0x13c)
0806257c: 1d f7      flds	fr7,fpul
0806257e: ad f2      fcnvsd	fpul,dr2
08062580: 1a c7      mova	0x80625ec,r0
08062582: 09 f9      fmov	@r0+,fr9
08062584: 09 f8      fmov	@r0+,fr8
08062586: 8c 37      add	r8,r7
08062588: 1e 90      mov.w	0x80625c8,r0	! 150  ; =336 (0x150)
0806258a: 80 f2      fadd	fr8,fr2
0806258c: 3d f2      ftrc	fr2,fpul
0806258e: 5a 02      sts	fpul,r2
08062590: 2b 64      neg	r2,r4
08062592: 46 09      mov.l	r4,@(r0,r9)
08062594: 66 46      lds.l	@r6+,fpscr
08062596: 18 90      mov.w	0x80625ca,r0	! 128  ; =296 (0x128)
08062598: 70 51      mov.l	@(0,r7),r1
0806259a: 9e 0a      mov.l	@(r0,r9),r10
0806259c: fc 76      add	#-4,r6
0806259e: 18 3a      sub	r1,r10
080625a0: 5a 4a      lds	r10,fpul
080625a2: 04 76      add	#4,r6
080625a4: 2d f4      float	fpul,fr4
080625a6: 5a 43      lds	r3,fpul
080625a8: 66 46      lds.l	@r6+,fpscr
080625aa: 04 8d      bt.s	0x80625b6
080625ac: 2d f6      float	fpul,fr6
080625ae: 11 c7      mova	0x80625f4,r0
080625b0: 09 fb      fmov	@r0+,fr11
080625b2: 09 fa      fmov	@r0+,fr10
080625b4: a0 f6      fadd	fr10,fr6
080625b6: c0 ae      bra	0x806233a
080625b8: bd f6      fcnvds	dr6,fpul
080625ba: bc 00      mov.b	@(r0,r11),r0
080625bc: 68 01      .word 0x0168
080625be: 3c 01      mov.b	@(r0,r3),r1
080625c0: 38 ff      fmov	@r3,fr15
080625c2: 1c 0c      mov.b	@(r0,r1),r12
080625c4: 84 03      mov.b	r8,@(r0,r3)
080625c6: 34 01      mov.b	r3,@(r0,r1)
080625c8: 50 01      .word 0x0150
080625ca: 28 01      .word 0x0128
080625cc: 09 10      mov.l	r0,@(36,r0)
080625ce: 02 00      stc	sr,r0
080625d0: 88 82      .word 0x8288
080625d2: 04 08      mov.b	r0,@(r0,r8)
080625d4: 4a 06      .word 0x064a
080625d6: 02 00      stc	sr,r0
080625d8: 24 7d      add	#36,r13
080625da: 04 08      mov.b	r0,@(r0,r8)
080625dc: 3c 98      mov.w	0x8062658,r8	! 3416  ; =13334 (0x3416)
080625de: 0a 08      sts	mach,r8
080625e0: 20 b6      bsr	0x8063224
080625e2: 0b 08      .word 0x080b
080625e4: 00 00      .word 0x0000
080625e6: 7a 44      .word 0x447a
080625e8: 8c 47      shad	r8,r7
080625ea: 04 08      mov.b	r0,@(r0,r8)
080625ec: 00 00      .word 0x0000
080625ee: 00 00      .word 0x0000
080625f0: 00 00      .word 0x0000
080625f2: e0 3f      cmp/eq	r14,r15
080625f4: 00 00      .word 0x0000
080625f6: 00 00      .word 0x0000
080625f8: 00 00      .word 0x0000
080625fa: f0 41      .word 0x41f0
080625fc: 49 d2      mov.l	0x8062724,r2	! 80bb620  ; =__fpscr_values
080625fe: 2c f9      fmov	fr2,fr9
08062600: 04 72      add	#4,r2
08062602: 4d f9      fneg	fr9
08062604: 66 42      lds.l	@r2+,fpscr
08062606: 47 d5      mov.l	0x8062724,r5	! 80bb620  ; =__fpscr_values
08062608: 82 9a      mov.w	0x8062710,r10	! fc  ; =252 (0xfc)
0806260a: 1d f9      flds	fr9,fpul
0806260c: ad fa      fcnvsd	fpul,dr10
0806260e: 46 c7      mova	0x8062728,r0
08062610: 09 f3      fmov	@r0+,fr3
08062612: 09 f2      fmov	@r0+,fr2
08062614: 9c 3a      add	r9,r10
08062616: 7c 90      mov.w	0x8062712,r0	! 14c  ; =332 (0x14c)
08062618: 20 fa      fadd	fr2,fr10
0806261a: 3d fa      ftrc	fr10,fpul
0806261c: 5a 04      sts	fpul,r4
0806261e: 4b 68      neg	r4,r8
08062620: 86 09      mov.l	r8,@(r0,r9)
08062622: 66 45      lds.l	@r5+,fpscr
08062624: aa 56      mov.l	@(40,r10),r6
08062626: af 57      mov.l	@(60,r10),r7
08062628: fc 75      add	#-4,r5
0806262a: 78 36      sub	r7,r6
0806262c: 5a 46      lds	r6,fpul
0806262e: 04 75      add	#4,r5
08062630: 2d f4      float	fpul,fr4
08062632: 5a 43      lds	r3,fpul
08062634: 66 45      lds.l	@r5+,fpscr
08062636: 04 8d      bt.s	0x8062642
08062638: 2d f6      float	fpul,fr6
0806263a: 3d c7      mova	0x8062730,r0
0806263c: 09 f9      fmov	@r0+,fr9
0806263e: 09 f8      fmov	@r0+,fr8
08062640: 80 f6      fadd	fr8,fr6
08062642: 41 ae      bra	0x80622c8
08062644: bd f6      fcnvds	dr6,fpul
08062646: 5d 43      shld	r5,r3
08062648: 64 95      mov.w	0x8062714,r5	! 13c  ; =316 (0x13c)
0806264a: 93 68      mov	r9,r8
0806264c: 63 96      mov.w	0x8062716,r6	! ff38  ; =-200 (0xff38)
0806264e: 5c 38      add	r5,r8
08062650: 62 91      mov.w	0x8062718,r1	! c1c  ; =3100 (0xc1c)
08062652: 8a 55      mov.l	@(40,r8),r5
08062654: 53 64      mov	r5,r4
08062656: 6c 34      add	r6,r4
08062658: 16 34      cmp/hi	r1,r4
0806265a: 02 8d      bt.s	0x8062662
0806265c: 32 12      mov.l	r3,@(8,r2)
0806265e: 26 af      bra	0x80624ae
08062660: 8c 55      mov.l	@(48,r8),r5
08062662: 35 d0      mov.l	0x8062738,r0	! 8047d24  ; =0x8047d24
08062664: 59 97      mov.w	0x806271a,r7	! ce4  ; =3300 (0xce4)
08062666: 35 d4      mov.l	0x806273c,r4	! 80a988c  ; 'CProcessCh5::process3DAcceleration adc URef error: %i, possible range(%i-%i)\n'
08062668: 58 96      mov.w	0x806271c,r6	! c8  ; =200 (0xc8)
0806266a: 0b 40      jsr	@r0  => CALL 0x8047d24
0806266c: 00 ea      mov	#0,r10
0806266e: 8c 55      mov.l	@(48,r8),r5
08062670: 55 97      mov.w	0x806271e,r7	! 384  ; =900 (0x384)
08062672: 53 63      mov	r5,r3
08062674: 9c 73      add	#-100,r3
08062676: 76 33      cmp/hi	r7,r3
08062678: 05 8b      bf	0x8062686
0806267a: 2f d2      mov.l	0x8062738,r2	! 8047d24  ; =0x8047d24
0806267c: 00 ea      mov	#0,r10
0806267e: 30 d4      mov.l	0x8062740,r4	! 80a98dc  ; 'CProcessCh5::process3DAcceleration adc sensitivity error: %i, possible range(%i-%i)\n'
08062680: 4e 97      mov.w	0x8062720,r7	! 3e8  ; =1000 (0x3e8)
08062682: 0b 42      jsr	@r2  => CALL 0x8047d24
08062684: 64 e6      mov	#100,r6
08062686: 1a af      bra	0x80624be
08062688: a3 60      mov	r10,r0
0806268a: 2b d2      mov.l	0x8062738,r2	! 8047d24  ; =0x8047d24
0806268c: 2d d4      mov.l	0x8062744,r4	! 80a9934  ; 'CProcessCh5::process3DAcceleration adc resolution error: %i, possible range(%i-%i)\n'
0806268e: 08 e6      mov	#8,r6
08062690: 0b 42      jsr	@r2  => CALL 0x8047d24
08062692: 10 e7      mov	#16,r7
08062694: fe ae      bra	0x8062494
08062696: 09 00      nop
08062698: 0b 48      jsr	@r8  => CALL __fpscr_values
0806269a: 09 00      nop
0806269c: 02 61      mov.l	@r0,r1
0806269e: 03 62      mov	r0,r2
080626a0: a3 65      mov	r10,r5
080626a2: 7c 71      add	#124,r1
080626a4: 3d 9a      mov.w	0x8062722,r10	! 158  ; =344 (0x158)
080626a6: 11 50      mov.l	@(4,r1),r0
080626a8: 0b 40      jsr	@r0  => CALL 0x8047d24
080626aa: 23 64      mov	r2,r4
080626ac: 02 63      mov.l	@r0,r3
080626ae: 03 64      mov	r0,r4
080626b0: 38 58      mov.l	@(32,r3),r8
080626b2: 0b 48      jsr	@r8  => CALL __fpscr_values
080626b4: ff e5      mov	#-1,r5
080626b6: 02 65      mov.l	@r0,r5
080626b8: 03 66      mov	r0,r6
080626ba: 23 d8      mov.l	0x8062748,r8	! 804478c  ; =memcpy
080626bc: 55 50      mov.l	@(20,r5),r0
080626be: 0b 40      jsr	@r0  => CALL 0x8047d24
080626c0: 63 64      mov	r6,r4
080626c2: 93 64      mov	r9,r4
080626c4: 03 65      mov	r0,r5
080626c6: ac 34      add	r10,r4
080626c8: 0b 48      jsr	@r8  => CALL memcpy
080626ca: 18 e6      mov	#24,r6
080626cc: d0 ae      bra	0x8062470
080626ce: 09 00      nop
080626d0: 17 c7      mova	0x8062730,r0
080626d2: 09 f3      fmov	@r0+,fr3
080626d4: 09 f2      fmov	@r0+,fr2
080626d6: bf ad      bra	0x8062258
080626d8: 20 f6      fadd	fr2,fr6
080626da: 17 d1      mov.l	0x8062738,r1	! 8047d24  ; =0x8047d24
080626dc: 1b d4      mov.l	0x806274c,r4	! 80a9988  ; 'CProcessCh5_hfs::process3DAcceleration length error %i (setpoint: %i)\n'
080626de: 0b 41      jsr	@r1  => CALL 0x8047d24
080626e0: 0e e6      mov	#14,r6
080626e2: ff e0      mov	#-1,r0
080626e4: 04 7f      add	#4,r15
080626e6: 26 4f      lds.l	@r15+,pr
080626e8: f6 6b      mov.l	@r15+,r11
080626ea: f6 6a      mov.l	@r15+,r10
080626ec: f6 69      mov.l	@r15+,r9
080626ee: 0b 00      rts
080626f0: f6 68      mov.l	@r15+,r8
080626f2: 0f c7      mova	0x8062730,r0
080626f4: 09 f9      fmov	@r0+,fr9
080626f6: 09 f8      fmov	@r0+,fr8
080626f8: 11 af      bra	0x806251e
080626fa: 80 f4      fadd	fr8,fr4
080626fc: 0c c7      mova	0x8062730,r0
080626fe: 09 f3      fmov	@r0+,fr3
08062700: 09 f2      fmov	@r0+,fr2
08062702: fd ae      bra	0x8062500
08062704: 20 f4      fadd	fr2,fr4
08062706: 0a c7      mova	0x8062730,r0
08062708: 09 f1      fmov	@r0+,fr1
0806270a: 09 f0      fmov	@r0+,fr0
0806270c: e7 ae      bra	0x80624de
0806270e: 00 f4      fadd	fr0,fr4
08062710: fc 00      mov.b	@(r0,r15),r0
08062712: 4c 01      mov.b	@(r0,r4),r1
08062714: 3c 01      mov.b	@(r0,r3),r1
08062716: 38 ff      fmov	@r3,fr15
08062718: 1c 0c      mov.b	@(r0,r1),r12
0806271a: e4 0c      mov.b	r14,@(r0,r12)
0806271c: c8 00      .word 0x00c8
0806271e: 84 03      mov.b	r8,@(r0,r3)
08062720: e8 03      .word 0x03e8
08062722: 58 01      .word 0x0158
08062724: 20 b6      bsr	0x8063368
08062726: 0b 08      .word 0x080b
08062728: 00 00      .word 0x0000
0806272a: 00 00      .word 0x0000
0806272c: 00 00      .word 0x0000
0806272e: e0 3f      cmp/eq	r14,r15
08062730: 00 00      .word 0x0000
08062732: 00 00      .word 0x0000
08062734: 00 00      .word 0x0000
08062736: f0 41      .word 0x41f0
08062738: 24 7d      add	#36,r13
0806273a: 04 08      mov.b	r0,@(r0,r8)
0806273c: 8c 98      mov.w	0x8062858,r8	! 1436  ; =5174 (0x1436)
0806273e: 0a 08      sts	mach,r8
08062740: dc 98      mov.w	0x80628fc,r8	! ea00  ; =-5632 (0xea00)
08062742: 0a 08      sts	mach,r8
08062744: 34 99      mov.w	0x80627b0,r9	! 348c  ; =13452 (0x348c)
08062746: 0a 08      sts	mach,r8
08062748: 8c 47      shad	r8,r7
0806274a: 04 08      mov.b	r0,@(r0,r8)
0806274c: 88 99      mov.w	0x8062860,r9	! 1476  ; =5238 (0x1476)
0806274e: 0a 08      sts	mach,r8
08062750: 86 2f      mov.l	r8,@-r15
08062752: 73 60      mov	r7,r0
08062754: 96 2f      mov.l	r9,@-r15
08062756: 08 88      cmp/eq	#8,r0
08062758: 22 4f      sts.l	pr,@-r15
0806275a: 43 69      mov	r4,r9
0806275c: 02 8d      bt.s	0x8062764
0806275e: fc 7f      add	#-4,r15
08062760: aa a0      bra	0x80628b8
08062762: 73 65      mov	r7,r5
08062764: 43 67      mov	r4,r7
08062766: 7c 77      add	#124,r7
08062768: 7c 50      mov.l	@(48,r7),r0
0806276a: 08 20      tst	r0,r0
0806276c: 5e 8d      bt.s	0x806282c
0806276e: 63 65      mov	r6,r5
08062770: 63 60      mov	r6,r0
08062772: 06 70      add	#6,r0
08062774: 01 68      mov.w	@r0,r8
08062776: 00 e1      mov	#0,r1
08062778: a8 90      mov.w	0x80628cc,r0	! b0  ; =176 (0xb0)
0806277a: 7e 52      mov.l	@(56,r7),r2
0806277c: 4d 03      mov.w	@(r0,r4),r3
0806277e: 60 70      add	#96,r0
08062780: 14 04      mov.b	r1,@(r0,r4)
08062782: 01 70      add	#1,r0
08062784: 14 04      mov.b	r1,@(r0,r4)
08062786: 38 38      sub	r3,r8
08062788: ab 70      add	#-85,r0
0806278a: 62 64      mov.l	@r6,r4
0806278c: 8d 63      extu.w	r8,r3
0806278e: 9c 00      mov.b	@(r0,r9),r0
08062790: 28 43      shll16	r3
08062792: 01 43      shlr	r3
08062794: 01 c9      and	#1,r0
08062796: 28 34      sub	r2,r4
08062798: 08 20      tst	r0,r0
0806279a: 43 62      mov	r4,r2
0806279c: 02 8f      bf.s	0x80627a4
0806279e: 38 32      sub	r3,r2
080627a0: 84 a0      bra	0x80628ac
080627a2: 0a e0      mov	#10,r0
080627a4: 0a e1      mov	#10,r1
080627a6: 7f 54      mov.l	@(60,r7),r4
080627a8: 17 02      mul.l	r1,r2
080627aa: 90 93      mov.w	0x80628ce,r3	! fc  ; =252 (0xfc)
080627ac: 90 90      mov.w	0x80628d0,r0	! 11a  ; =282 (0x11a)
080627ae: 1a 08      sts	macl,r8
080627b0: 8c 34      add	r8,r4
080627b2: 93 68      mov	r9,r8
080627b4: 4f 17      mov.l	r4,@(60,r7)
080627b6: 93 64      mov	r9,r4
080627b8: 3c 34      add	r3,r4
080627ba: 53 67      mov	r5,r7
080627bc: c0 73      add	#-64,r3
080627be: 3c 38      add	r3,r8
080627c0: 8b 51      mov.l	@(44,r8),r1
080627c2: 06 77      add	#6,r7
080627c4: 14 14      mov.l	r1,@(16,r4)
080627c6: 71 62      mov.w	@r7,r2
080627c8: 53 61      mov	r5,r1
080627ca: 04 71      add	#4,r1
080627cc: 25 09      mov.w	r2,@(r0,r9)
080627ce: 93 60      mov	r9,r0
080627d0: 7c 70      add	#124,r0
080627d2: 00 e2      mov	#0,r2
080627d4: 0f 53      mov.l	@(60,r0),r3
080627d6: 3f d0      mov.l	0x80628d4,r0	! 804478c  ; =memcpy
080627d8: 36 14      mov.l	r3,@(24,r4)
080627da: 11 65      mov.w	@r1,r5
080627dc: 5d 67      extu.w	r5,r7
080627de: 63 65      mov	r6,r5
080627e0: 76 14      mov.l	r7,@(24,r4)
080627e2: 08 75      add	#8,r5
080627e4: 21 2f      mov.w	r2,@r15
080627e6: f3 64      mov	r15,r4
080627e8: 0b 40      jsr	@r0  => CALL memcpy
080627ea: 02 e6      mov	#2,r6
080627ec: 3a d0      mov.l	0x80628d8,r0	! 806954c  ; =0x806954c
080627ee: 0b 40      jsr	@r0  => CALL 0x806954c
080627f0: f8 7f      add	#-8,r15
080627f2: 6e 93      mov.w	0x80628d2,r3	! 10c  ; =268 (0x10c)
080627f4: 03 64      mov	r0,r4
080627f6: 39 d0      mov.l	0x80628dc,r0	! 806a424  ; =0x806a424
080627f8: 10 e1      mov	#16,r1
080627fa: 9c 33      add	r9,r3
080627fc: 8b 57      mov.l	@(44,r8),r7
080627fe: 03 e5      mov	#3,r5
08062800: 32 2f      mov.l	r3,@r15
08062802: 11 1f      mov.l	r1,@(4,r15)
08062804: 0b 40      jsr	@r0  => CALL 0x806a424
08062806: 09 e6      mov	#9,r6
08062808: 92 68      mov.l	@r9,r8
0806280a: 08 7f      add	#8,r15
0806280c: 40 78      add	#64,r8
0806280e: 86 56      mov.l	@(24,r8),r6
08062810: 0b 46      jsr	@r6  => CALL __fpscr_values
08062812: 93 64      mov	r9,r4
08062814: 92 65      mov.l	@r9,r5
08062816: 93 64      mov	r9,r4
08062818: 31 d6      mov.l	0x80628e0,r6	! 21007  ; =0x21007
0806281a: 5d 57      mov.l	@(52,r5),r7
0806281c: 0b 47      jsr	@r7  => CALL __fpscr_values
0806281e: 93 65      mov	r9,r5
08062820: 00 e0      mov	#0,r0
08062822: 04 7f      add	#4,r15
08062824: 26 4f      lds.l	@r15+,pr
08062826: f6 69      mov.l	@r15+,r9
08062828: 0b 00      rts
0806282a: f6 68      mov.l	@r15+,r8
0806282c: 01 e4      mov	#1,r4
0806282e: 4c 17      mov.l	r4,@(48,r7)
08062830: 4d 93      mov.w	0x80628ce,r3	! fc  ; =252 (0xfc)
08062832: 93 64      mov	r9,r4
08062834: 93 68      mov	r9,r8
08062836: 53 67      mov	r5,r7
08062838: 3c 34      add	r3,r4
0806283a: 49 90      mov.w	0x80628d0,r0	! 11a  ; =282 (0x11a)
0806283c: c0 73      add	#-64,r3
0806283e: 3c 38      add	r3,r8
08062840: 8b 51      mov.l	@(44,r8),r1
08062842: 06 77      add	#6,r7
08062844: 14 14      mov.l	r1,@(16,r4)
08062846: 71 62      mov.w	@r7,r2
08062848: 53 61      mov	r5,r1
0806284a: 04 71      add	#4,r1
0806284c: 25 09      mov.w	r2,@(r0,r9)
0806284e: 93 60      mov	r9,r0
08062850: 7c 70      add	#124,r0
08062852: 00 e2      mov	#0,r2
08062854: 0f 53      mov.l	@(60,r0),r3
08062856: 1f d0      mov.l	0x80628d4,r0	! 804478c  ; =memcpy
08062858: 36 14      mov.l	r3,@(24,r4)
0806285a: 11 65      mov.w	@r1,r5
0806285c: 5d 67      extu.w	r5,r7
0806285e: 63 65      mov	r6,r5
08062860: 76 14      mov.l	r7,@(24,r4)
08062862: 08 75      add	#8,r5
08062864: 21 2f      mov.w	r2,@r15
08062866: f3 64      mov	r15,r4
08062868: 0b 40      jsr	@r0  => CALL memcpy
0806286a: 02 e6      mov	#2,r6
0806286c: 1a d0      mov.l	0x80628d8,r0	! 806954c  ; =0x806954c
0806286e: 0b 40      jsr	@r0  => CALL 0x806954c
08062870: f8 7f      add	#-8,r15
08062872: 2e 93      mov.w	0x80628d2,r3	! 10c  ; =268 (0x10c)
08062874: 03 64      mov	r0,r4
08062876: 19 d0      mov.l	0x80628dc,r0	! 806a424  ; =0x806a424
08062878: 10 e1      mov	#16,r1
0806287a: 9c 33      add	r9,r3
0806287c: 8b 57      mov.l	@(44,r8),r7
0806287e: 03 e5      mov	#3,r5
08062880: 32 2f      mov.l	r3,@r15
08062882: 11 1f      mov.l	r1,@(4,r15)
08062884: 0b 40      jsr	@r0  => CALL 0x806a424
08062886: 09 e6      mov	#9,r6
08062888: 92 68      mov.l	@r9,r8
0806288a: 08 7f      add	#8,r15
0806288c: 40 78      add	#64,r8
0806288e: 86 56      mov.l	@(24,r8),r6
08062890: 0b 46      jsr	@r6  => CALL 0x21007
08062892: 93 64      mov	r9,r4
08062894: 92 65      mov.l	@r9,r5
08062896: 93 64      mov	r9,r4
08062898: 11 d6      mov.l	0x80628e0,r6	! 21007  ; =0x21007
0806289a: 5d 57      mov.l	@(52,r5),r7
0806289c: 0b 47      jsr	@r7  => CALL __fpscr_values
0806289e: 93 65      mov	r9,r5
080628a0: 00 e0      mov	#0,r0
080628a2: 04 7f      add	#4,r15
080628a4: 26 4f      lds.l	@r15+,pr
080628a6: f6 69      mov.l	@r15+,r9
080628a8: 0b 00      rts
080628aa: f6 68      mov.l	@r15+,r8
080628ac: 7f 53      mov.l	@(60,r7),r3
080628ae: 07 02      mul.l	r0,r2
080628b0: 1a 02      sts	macl,r2
080628b2: 28 33      sub	r2,r3
080628b4: bc af      bra	0x8062830
080628b6: 3f 17      mov.l	r3,@(60,r7)
080628b8: 0a d1      mov.l	0x80628e4,r1	! 8047d24  ; =0x8047d24
080628ba: 0b d4      mov.l	0x80628e8,r4	! 80a99d0  ; 'CProcessCh5::processExternalGYRO length error data/length received %i/%i\n'
080628bc: 0b 41      jsr	@r1  => CALL 0x8047d24
080628be: 08 e6      mov	#8,r6
080628c0: ff e0      mov	#-1,r0
080628c2: 04 7f      add	#4,r15
080628c4: 26 4f      lds.l	@r15+,pr
080628c6: f6 69      mov.l	@r15+,r9
080628c8: 0b 00      rts
080628ca: f6 68      mov.l	@r15+,r8
080628cc: b0 00      .word 0x00b0
080628ce: fc 00      mov.b	@(r0,r15),r0
080628d0: 1a 01      sts	macl,r1
080628d2: 0c 01      mov.b	@(r0,r0),r1
080628d4: 8c 47      shad	r8,r7
080628d6: 04 08      mov.b	r0,@(r0,r8)
080628d8: 4c 95      mov.w	0x8062974,r5	! a5a  ; =2650 (0xa5a)
080628da: 06 08      mov.l	r0,@(r0,r8)
080628dc: 24 a4      bra	0x8063128
080628de: 06 08      mov.l	r0,@(r0,r8)
080628e0: 07 10      mov.l	r0,@(28,r0)
080628e2: 02 00      stc	sr,r0
080628e4: 24 7d      add	#36,r13
080628e6: 04 08      mov.b	r0,@(r0,r8)
080628e8: d0 99      mov.w	0x8062a8c,r9	! 0  ; =0 (0x0)
080628ea: 0a 08      sts	mach,r8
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
08062906: 60 d0      mov.l	0x8062a88,r0	! 804478c  ; =memcpy
08062908: f3 64      mov	r15,r4
0806290a: 63 65      mov	r6,r5
0806290c: 63 68      mov	r6,r8
0806290e: 06 75      add	#6,r5
08062910: 0b 40      jsr	@r0  => CALL memcpy
08062912: 02 e6      mov	#2,r6
08062914: af 90      mov.w	0x8062a76,r0	! e8  ; =232 (0xe8)
08062916: 00 e3      mov	#0,r3
08062918: ae 94      mov.w	0x8062a78,r4	! 105  ; =261 (0x105)
0806291a: 93 62      mov	r9,r2
0806291c: 9e 06      mov.l	@(r0,r9),r6
0806291e: 18 70      add	#24,r0
08062920: 4c 32      add	r4,r2
08062922: aa 95      mov.w	0x8062a7a,r5	! 104  ; =260 (0x104)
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
0806294a: 50 d5      mov.l	0x8062a8c,r5	! 10000  ; =0x10000
0806294c: 5c 33      add	r5,r3
0806294e: 38 23      tst	r3,r3
08062950: 1c 89      bt	0x806298c
08062952: 93 66      mov	r9,r6
08062954: 7c 76      add	#124,r6
08062956: 69 57      mov.l	@(36,r6),r7
08062958: 33 65      mov	r3,r5
0806295a: 82 61      mov.l	@r8,r1
0806295c: 6a 5a      mov.l	@(40,r6),r10
0806295e: 4c d2      mov.l	0x8062a90,r2	! 8045068  ; =__udivsi3_i4
08062960: 78 31      sub	r7,r1
08062962: 13 67      mov	r1,r7
08062964: ac 37      add	r10,r7
08062966: 0b 42      jsr	@r2  => CALL __udivsi3_i4
08062968: 73 64      mov	r7,r4
0806296a: 87 90      mov.w	0x8062a7c,r0	! ec  ; =236 (0xec)
0806296c: 9c 00      mov.b	@(r0,r9),r0
0806296e: 01 c9      and	#1,r0
08062970: 08 20      tst	r0,r0
08062972: 03 8f      bf.s	0x806297c
08062974: 5a 0a      sts	fpul,r10
08062976: 82 94      mov.w	0x8062a7e,r4	! 400  ; =1024 (0x400)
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
0806298c: 78 90      mov.w	0x8062a80,r0	! 108  ; =264 (0x108)
0806298e: 83 66      mov	r8,r6
08062990: 04 76      add	#4,r6
08062992: 93 67      mov	r9,r7
08062994: a6 09      mov.l	r10,@(r0,r9)
08062996: 7c 77      add	#124,r7
08062998: 61 63      mov.w	@r6,r3
0806299a: f8 7f      add	#-8,r15
0806299c: 3d da      mov.l	0x8062a94,r10	! 806954c  ; =0x806954c
0806299e: 3d 64      extu.w	r3,r4
080629a0: 6f 90      mov.w	0x8062a82,r0	! 106  ; =262 (0x106)
080629a2: 4b 17      mov.l	r4,@(44,r7)
080629a4: 82 61      mov.l	@r8,r1
080629a6: 93 68      mov	r9,r8
080629a8: 19 17      mov.l	r1,@(36,r7)
080629aa: 61 65      mov.w	@r6,r5
080629ac: 0b 4a      jsr	@r10  => CALL 0x806954c
080629ae: 55 09      mov.w	r5,@(r0,r9)
080629b0: 68 92      mov.w	0x8062a84,r2	! bc  ; =188 (0xbc)
080629b2: 03 64      mov	r0,r4
080629b4: 38 d0      mov.l	0x8062a98,r0	! 806a424  ; =0x806a424
080629b6: 0c e3      mov	#12,r3
080629b8: 2c 38      add	r2,r8
080629ba: 03 e5      mov	#3,r5
080629bc: 44 72      add	#68,r2
080629be: 8b 57      mov.l	@(44,r8),r7
080629c0: 9c 32      add	r9,r2
080629c2: 31 1f      mov.l	r3,@(4,r15)
080629c4: 22 2f      mov.l	r2,@r15
080629c6: 0b 40      jsr	@r0  => CALL 0x806a424
080629c8: 08 e6      mov	#8,r6
080629ca: 87 54      mov.l	@(28,r8),r4
080629cc: 08 7f      add	#8,r15
080629ce: 01 74      add	#1,r4
080629d0: 47 18      mov.l	r4,@(28,r8)
080629d2: 92 67      mov.l	@r9,r7
080629d4: 40 77      add	#64,r7
080629d6: 76 51      mov.l	@(24,r7),r1
080629d8: 0b 41      jsr	@r1  => CALL 0x8047d24
080629da: 93 64      mov	r9,r4
080629dc: 92 6a      mov.l	@r9,r10
080629de: 93 64      mov	r9,r4
080629e0: 2e d6      mov.l	0x8062a9c,r6	! 21000  ; =0x21000
080629e2: ad 58      mov.l	@(52,r10),r8
080629e4: 0b 48      jsr	@r8  => CALL memcpy
080629e6: 93 65      mov	r9,r5
080629e8: 00 e0      mov	#0,r0
080629ea: 04 7f      add	#4,r15
080629ec: 26 4f      lds.l	@r15+,pr
080629ee: f6 6a      mov.l	@r15+,r10
080629f0: f6 69      mov.l	@r15+,r9
080629f2: 0b 00      rts
080629f4: f6 68      mov.l	@r15+,r8
080629f6: 01 e6      mov	#1,r6
080629f8: 68 13      mov.l	r6,@(32,r3)
080629fa: 83 66      mov	r8,r6
080629fc: 04 76      add	#4,r6
080629fe: 61 63      mov.w	@r6,r3
08062a00: 93 67      mov	r9,r7
08062a02: 7c 77      add	#124,r7
08062a04: 23 da      mov.l	0x8062a94,r10	! 806954c  ; =0x806954c
08062a06: 3d 64      extu.w	r3,r4
08062a08: 3b 90      mov.w	0x8062a82,r0	! 106  ; =262 (0x106)
08062a0a: 4b 17      mov.l	r4,@(44,r7)
08062a0c: f8 7f      add	#-8,r15
08062a0e: 82 61      mov.l	@r8,r1
08062a10: 93 68      mov	r9,r8
08062a12: 19 17      mov.l	r1,@(36,r7)
08062a14: 61 65      mov.w	@r6,r5
08062a16: 0b 4a      jsr	@r10  => CALL 0x806954c
08062a18: 55 09      mov.w	r5,@(r0,r9)
08062a1a: 33 92      mov.w	0x8062a84,r2	! bc  ; =188 (0xbc)
08062a1c: 03 64      mov	r0,r4
08062a1e: 1e d0      mov.l	0x8062a98,r0	! 806a424  ; =0x806a424
08062a20: 0c e3      mov	#12,r3
08062a22: 2c 38      add	r2,r8
08062a24: 03 e5      mov	#3,r5
08062a26: 44 72      add	#68,r2
08062a28: 8b 57      mov.l	@(44,r8),r7
08062a2a: 9c 32      add	r9,r2
08062a2c: 31 1f      mov.l	r3,@(4,r15)
08062a2e: 22 2f      mov.l	r2,@r15
08062a30: 0b 40      jsr	@r0  => CALL 0x806a424
08062a32: 08 e6      mov	#8,r6
08062a34: 87 54      mov.l	@(28,r8),r4
08062a36: 08 7f      add	#8,r15
08062a38: 01 74      add	#1,r4
08062a3a: 47 18      mov.l	r4,@(28,r8)
08062a3c: 92 67      mov.l	@r9,r7
08062a3e: 40 77      add	#64,r7
08062a40: 76 51      mov.l	@(24,r7),r1
08062a42: 0b 41      jsr	@r1  => CALL 0x8047d24
08062a44: 93 64      mov	r9,r4
08062a46: 92 6a      mov.l	@r9,r10
08062a48: 93 64      mov	r9,r4
08062a4a: 14 d6      mov.l	0x8062a9c,r6	! 21000  ; =0x21000
08062a4c: ad 58      mov.l	@(52,r10),r8
08062a4e: 0b 48      jsr	@r8  => CALL memcpy
08062a50: 93 65      mov	r9,r5
08062a52: 00 e0      mov	#0,r0
08062a54: 04 7f      add	#4,r15
08062a56: 26 4f      lds.l	@r15+,pr
08062a58: f6 6a      mov.l	@r15+,r10
08062a5a: f6 69      mov.l	@r15+,r9
08062a5c: 0b 00      rts
08062a5e: f6 68      mov.l	@r15+,r8
08062a60: 0f d1      mov.l	0x8062aa0,r1	! 8047d24  ; =0x8047d24
08062a62: 10 d4      mov.l	0x8062aa4,r4	! 80a9a1c  ; 'CProcessCh5_hfs::processGYRO length error data/length %i (setpoint: %i)\n'
08062a64: 0b 41      jsr	@r1  => CALL 0x8047d24
08062a66: 06 e6      mov	#6,r6
08062a68: ff e0      mov	#-1,r0
08062a6a: 04 7f      add	#4,r15
08062a6c: 26 4f      lds.l	@r15+,pr
08062a6e: f6 6a      mov.l	@r15+,r10
08062a70: f6 69      mov.l	@r15+,r9
08062a72: 0b 00      rts
08062a74: f6 68      mov.l	@r15+,r8
08062a76: e8 00      .word 0x00e8
08062a78: 05 01      mov.w	r0,@(r0,r1)
08062a7a: 04 01      mov.b	r0,@(r0,r1)
08062a7c: ec 00      mov.b	@(r0,r14),r0
08062a7e: 00 04      .word 0x0400
08062a80: 08 01      .word 0x0108
08062a82: 06 01      mov.l	r0,@(r0,r1)
08062a84: bc 00      mov.b	@(r0,r11),r0
08062a86: 09 00      nop
08062a88: 8c 47      shad	r8,r7
08062a8a: 04 08      mov.b	r0,@(r0,r8)
08062a8c: 00 00      .word 0x0000
08062a8e: 01 00      .word 0x0001
08062a90: 68 50      mov.l	@(32,r6),r0
08062a92: 04 08      mov.b	r0,@(r0,r8)
08062a94: 4c 95      mov.w	0x8062b30,r5	! 2f62  ; =12130 (0x2f62)
08062a96: 06 08      mov.l	r0,@(r0,r8)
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
08062adc: 27 d3      mov.l	0x8062b7c,r3	! 8047dfc  ; =0x8047dfc
08062ade: 28 d4      mov.l	0x8062b80,r4	! 80a9a68  ; 'no valid ID for ch5_hfs! %i\n'
08062ae0: 0b 43      jsr	@r3  => CALL 0x8047dfc
08062ae2: 09 00      nop
08062ae4: 00 e0      mov	#0,r0
08062ae6: 26 4f      lds.l	@r15+,pr
08062ae8: 0b 00      rts
08062aea: 09 00      nop
08062aec: 25 d0      mov.l	0x8062b84,r0	! 80621c8  ; =0x80621c8
08062aee: fc 7f      add	#-4,r15
08062af0: 62 2f      mov.l	r6,@r15
08062af2: 0b 40      jsr	@r0  => CALL 0x80621c8
08062af4: 33 66      mov	r3,r6
08062af6: 04 7f      add	#4,r15
08062af8: f5 af      bra	0x8062ae6
08062afa: 00 e0      mov	#0,r0
08062afc: 22 d0      mov.l	0x8062b88,r0	! 80628ec  ; =0x80628ec
08062afe: fc 7f      add	#-4,r15
08062b00: 62 2f      mov.l	r6,@r15
08062b02: 0b 40      jsr	@r0  => CALL 0x80628ec
08062b04: 33 66      mov	r3,r6
08062b06: 04 7f      add	#4,r15
08062b08: ed af      bra	0x8062ae6
08062b0a: 00 e0      mov	#0,r0
08062b0c: 1f d0      mov.l	0x8062b8c,r0	! 8061ea8  ; =0x8061ea8
08062b0e: fc 7f      add	#-4,r15
08062b10: 62 2f      mov.l	r6,@r15
08062b12: 0b 40      jsr	@r0  => CALL 0x8061ea8
08062b14: 33 66      mov	r3,r6
08062b16: 04 7f      add	#4,r15
08062b18: e5 af      bra	0x8062ae6
08062b1a: 00 e0      mov	#0,r0
08062b1c: 1c d0      mov.l	0x8062b90,r0	! 8061dac  ; =0x8061dac
08062b1e: fc 7f      add	#-4,r15
08062b20: 62 2f      mov.l	r6,@r15
08062b22: 0b 40      jsr	@r0  => CALL 0x8061dac
08062b24: 33 66      mov	r3,r6
08062b26: 04 7f      add	#4,r15
08062b28: dd af      bra	0x8062ae6
08062b2a: 00 e0      mov	#0,r0
08062b2c: 19 d0      mov.l	0x8062b94,r0	! 8062750  ; =0x8062750
08062b2e: fc 7f      add	#-4,r15
08062b30: 62 2f      mov.l	r6,@r15
08062b32: 0b 40      jsr	@r0  => CALL 0x8062750
08062b34: 33 66      mov	r3,r6
08062b36: 04 7f      add	#4,r15
08062b38: d5 af      bra	0x8062ae6
08062b3a: 00 e0      mov	#0,r0
08062b3c: 16 d0      mov.l	0x8062b98,r0	! 8061d10  ; =0x8061d10
08062b3e: fc 7f      add	#-4,r15
08062b40: 62 2f      mov.l	r6,@r15
08062b42: 0b 40      jsr	@r0  => CALL 0x8061d10
08062b44: 33 66      mov	r3,r6
08062b46: 04 7f      add	#4,r15
08062b48: cd af      bra	0x8062ae6
08062b4a: 00 e0      mov	#0,r0
08062b4c: 13 d0      mov.l	0x8062b9c,r0	! 8061c74  ; =0x8061c74
08062b4e: fc 7f      add	#-4,r15
08062b50: 62 2f      mov.l	r6,@r15
08062b52: 0b 40      jsr	@r0  => CALL 0x8061c74
08062b54: 33 66      mov	r3,r6
08062b56: 04 7f      add	#4,r15
08062b58: c5 af      bra	0x8062ae6
08062b5a: 00 e0      mov	#0,r0
08062b5c: 10 d0      mov.l	0x8062ba0,r0	! 8061b38  ; =0x8061b38
08062b5e: fc 7f      add	#-4,r15
08062b60: 62 2f      mov.l	r6,@r15
08062b62: 0b 40      jsr	@r0  => CALL 0x8061b38
08062b64: 33 66      mov	r3,r6
08062b66: 04 7f      add	#4,r15
08062b68: bd af      bra	0x8062ae6
08062b6a: 00 e0      mov	#0,r0
08062b6c: 0d d2      mov.l	0x8062ba4,r2	! 8047d24  ; =0x8047d24
08062b6e: 0e d4      mov.l	0x8062ba8,r4	! 80a9a88  ; 'CProcessCh5_hfs::interpretBuffer null pointer tag/subtag/length %u/%u/%u \n'
08062b70: 0b 42      jsr	@r2  => CALL 0x8047d24
08062b72: 09 00      nop
08062b74: 26 4f      lds.l	@r15+,pr
08062b76: 0b 00      rts
08062b78: 00 e0      mov	#0,r0
08062b7a: 09 00      nop
08062b7c: fc 7d      add	#-4,r13
08062b7e: 04 08      mov.b	r0,@(r0,r8)
08062b80: 68 9a      mov.w	0x8062c54,r10	! 68f6  ; =26870 (0x68f6)
08062b82: 0a 08      sts	mach,r8
08062b84: c8 21      tst	r12,r1
08062b86: 06 08      mov.l	r0,@(r0,r8)
08062b88: ec 28      cmp/str	r14,r8
08062b8a: 06 08      mov.l	r0,@(r0,r8)
08062b8c: a8 1e      mov.l	r10,@(32,r14)
08062b8e: 06 08      mov.l	r0,@(r0,r8)
08062b90: ac 1d      mov.l	r10,@(48,r13)
08062b92: 06 08      mov.l	r0,@(r0,r8)
08062b94: 50 27      mov.b	r5,@r7
08062b96: 06 08      mov.l	r0,@(r0,r8)
08062b98: 10 1d      mov.l	r1,@(0,r13)
08062b9a: 06 08      mov.l	r0,@(r0,r8)
08062b9c: 74 1c      mov.l	r7,@(16,r12)
08062b9e: 06 08      mov.l	r0,@(r0,r8)
08062ba0: 38 1b      mov.l	r3,@(32,r11)
08062ba2: 06 08      mov.l	r0,@(r0,r8)
08062ba4: 24 7d      add	#36,r13
08062ba6: 04 08      mov.b	r0,@(r0,r8)
08062ba8: 88 9a      mov.w	0x8062cbc,r10	! 180b  ; =6155 (0x180b)
08062baa: 0a 08      sts	mach,r8
08062bac: 86 2f      mov.l	r8,@-r15
08062bae: 96 2f      mov.l	r9,@-r15
08062bb0: a6 2f      mov.l	r10,@-r15
08062bb2: b6 2f      mov.l	r11,@-r15
08062bb4: 00 eb      mov	#0,r11
08062bb6: c6 2f      mov.l	r12,@-r15
08062bb8: d6 2f      mov.l	r13,@-r15
08062bba: e6 2f      mov.l	r14,@-r15
08062bbc: 43 6e      mov	r4,r14
08062bbe: 22 4f      sts.l	pr,@-r15
08062bc0: 52 68      mov.l	@r5,r8
08062bc2: 85 50      mov.l	@(20,r8),r0
08062bc4: 0b 40      jsr	@r0  => CALL 0x8061b38
08062bc6: 53 64      mov	r5,r4
08062bc8: 03 64      mov	r0,r4
08062bca: 03 74      add	#3,r4
08062bcc: 40 66      mov.b	@r4,r6
08062bce: ff 74      add	#-1,r4
08062bd0: 00 67      mov.b	@r0,r7
08062bd2: 40 63      mov.b	@r4,r3
08062bd4: 6c 62      extu.b	r6,r2
08062bd6: 7c 65      extu.b	r7,r5
08062bd8: 18 42      shll8	r2
08062bda: 58 25      tst	r5,r5
08062bdc: 3c 61      extu.b	r3,r1
08062bde: 1c 32      add	r1,r2
08062be0: 39 8f      bf.s	0x8062c56
08062be2: 2d 6d      extu.w	r2,r13
08062be4: 03 6a      mov	r0,r10
08062be6: 01 7a      add	#1,r10
08062be8: a0 69      mov.b	@r10,r9
08062bea: 53 6a      mov	r5,r10
08062bec: 9c 6c      extu.b	r9,r12
08062bee: 03 69      mov	r0,r9
08062bf0: c3 35      cmp/ge	r12,r5
08062bf2: 26 8d      bt.s	0x8062c42
08062bf4: 04 79      add	#4,r9
08062bf6: b7 3d      cmp/gt	r11,r13
08062bf8: 23 8b      bf	0x8062c42
08062bfa: 93 65      mov	r9,r5
08062bfc: 03 75      add	#3,r5
08062bfe: 50 68      mov.b	@r5,r8
08062c00: ff 75      add	#-1,r5
08062c02: 93 61      mov	r9,r1
08062c04: 50 60      mov.b	@r5,r0
08062c06: 14 63      mov.b	@r1+,r3
08062c08: 8c 66      extu.b	r8,r6
08062c0a: 0c 67      extu.b	r0,r7
08062c0c: 10 62      mov.b	@r1,r2
08062c0e: 18 46      shll8	r6
08062c10: 1c d1      mov.l	0x8062c84,r1	! 8062aa8  ; =0x8062aa8
08062c12: 7c 36      add	r7,r6
08062c14: 2c 64      extu.b	r2,r4
08062c16: 6d 68      extu.w	r6,r8
08062c18: 93 66      mov	r9,r6
08062c1a: fc 7f      add	#-4,r15
08062c1c: 83 67      mov	r8,r7
08062c1e: 42 2f      mov.l	r4,@r15
08062c20: 3c 65      extu.b	r3,r5
08062c22: e3 64      mov	r14,r4
08062c24: 0b 41      jsr	@r1  => CALL 0x8062aa8
08062c26: 04 76      add	#4,r6
08062c28: a3 65      mov	r10,r5
08062c2a: 01 75      add	#1,r5
08062c2c: 5f 6a      exts.w	r5,r10
08062c2e: 83 62      mov	r8,r2
08062c30: c3 3a      cmp/ge	r12,r10
08062c32: 9c 32      add	r9,r2
08062c34: bc 38      add	r11,r8
08062c36: 23 69      mov	r2,r9
08062c38: 83 6b      mov	r8,r11
08062c3a: 06 79      add	#6,r9
08062c3c: 06 7b      add	#6,r11
08062c3e: da 8f      bf.s	0x8062bf6
08062c40: 04 7f      add	#4,r15
08062c42: 26 4f      lds.l	@r15+,pr
08062c44: 01 e0      mov	#1,r0
08062c46: f6 6e      mov.l	@r15+,r14
08062c48: f6 6d      mov.l	@r15+,r13
08062c4a: f6 6c      mov.l	@r15+,r12
08062c4c: f6 6b      mov.l	@r15+,r11
08062c4e: f6 6a      mov.l	@r15+,r10
08062c50: f6 69      mov.l	@r15+,r9
08062c52: 0b 00      rts
08062c54: f6 68      mov.l	@r15+,r8
08062c56: 03 6a      mov	r0,r10
08062c58: 01 7a      add	#1,r10
08062c5a: a0 69      mov.b	@r10,r9
08062c5c: fc 7f      add	#-4,r15
08062c5e: 09 db      mov.l	0x8062c84,r11	! 8062aa8  ; =0x8062aa8
08062c60: e3 64      mov	r14,r4
08062c62: 9c 6c      extu.b	r9,r12
08062c64: d3 67      mov	r13,r7
08062c66: c2 2f      mov.l	r12,@r15
08062c68: 03 66      mov	r0,r6
08062c6a: 0b 4b      jsr	@r11  => CALL 0x8062aa8
08062c6c: 04 76      add	#4,r6
08062c6e: 04 7f      add	#4,r15
08062c70: 01 e0      mov	#1,r0
08062c72: 26 4f      lds.l	@r15+,pr
08062c74: f6 6e      mov.l	@r15+,r14
08062c76: f6 6d      mov.l	@r15+,r13
08062c78: f6 6c      mov.l	@r15+,r12
08062c7a: f6 6b      mov.l	@r15+,r11
08062c7c: f6 6a      mov.l	@r15+,r10
08062c7e: f6 69      mov.l	@r15+,r9
08062c80: 0b 00      rts
08062c82: f6 68      mov.l	@r15+,r8
08062c84: a8 2a      tst	r10,r10
08062c86: 06 08      mov.l	r0,@(r0,r8)
08062c88: 86 2f      mov.l	r8,@-r15
08062c8a: 63 60      mov	r6,r0
08062c8c: 96 2f      mov.l	r9,@-r15
08062c8e: ff 88      cmp/eq	#-1,r0
08062c90: a6 2f      mov.l	r10,@-r15
08062c92: 53 69      mov	r5,r9
08062c94: 22 4f      sts.l	pr,@-r15
08062c96: 34 8d      bt.s	0x8062d02
08062c98: 43 6a      mov	r4,r10
08062c9a: 1e d2      mov.l	0x8062d14,r2	! 2021b  ; =0x2021b
08062c9c: 20 30      cmp/eq	r2,r0
08062c9e: 20 8d      bt.s	0x8062ce2
08062ca0: a3 68      mov	r10,r8
08062ca2: 1d d3      mov.l	0x8062d18,r3	! 7c000002  ; =0x7c000002
08062ca4: 30 30      cmp/eq	r3,r0
08062ca6: 04 89      bt	0x8062cb2
08062ca8: 26 4f      lds.l	@r15+,pr
08062caa: f6 6a      mov.l	@r15+,r10
08062cac: f6 69      mov.l	@r15+,r9
08062cae: 0b 00      rts
08062cb0: f6 68      mov.l	@r15+,r8
08062cb2: 1a d0      mov.l	0x8062d1c,r0	! 8046130  ; =0x8046130
08062cb4: a3 68      mov	r10,r8
08062cb6: 2a 97      mov.w	0x8062d0e,r7	! bc  ; =188 (0xbc)
08062cb8: 0b 40      jsr	@r0  => CALL 0x8046130
08062cba: 7c 38      add	r7,r8
08062cbc: 0b 18      mov.l	r0,@(44,r8)
08062cbe: ff e5      mov	#-1,r5
08062cc0: 92 64      mov.l	@r9,r4
08062cc2: a2 68      mov.l	@r10,r8
08062cc4: 48 50      mov.l	@(32,r4),r0
08062cc6: 0b 40      jsr	@r0  => CALL 0x8046130
08062cc8: 93 64      mov	r9,r4
08062cca: 85 59      mov.l	@(20,r8),r9
08062ccc: a3 64      mov	r10,r4
08062cce: 03 65      mov	r0,r5
08062cd0: 0b 49      jsr	@r9
08062cd2: ff e6      mov	#-1,r6
08062cd4: 26 4f      lds.l	@r15+,pr
08062cd6: a3 64      mov	r10,r4
08062cd8: 11 d5      mov.l	0x8062d20,r5	! 804a01e  ; =0x804a01e
08062cda: f6 6a      mov.l	@r15+,r10
08062cdc: f6 69      mov.l	@r15+,r9
08062cde: 2b 45      jmp	@r5
08062ce0: f6 68      mov.l	@r15+,r8
08062ce2: 92 61      mov.l	@r9,r1
08062ce4: 93 64      mov	r9,r4
08062ce6: 13 92      mov.w	0x8062d10,r2	! ec  ; =236 (0xec)
08062ce8: ff e5      mov	#-1,r5
08062cea: 18 50      mov.l	@(32,r1),r0
08062cec: 0d da      mov.l	0x8062d24,r10	! 804aa5e  ; =0x804aa5e
08062cee: 0b 40      jsr	@r0  => CALL 0x8046130
08062cf0: 2c 38      add	r2,r8
08062cf2: 0b 4a      jsr	@r10  => CALL 0x804aa5e
08062cf4: 03 64      mov	r0,r4
08062cf6: 00 28      mov.b	r0,@r8
08062cf8: 26 4f      lds.l	@r15+,pr
08062cfa: f6 6a      mov.l	@r15+,r10
08062cfc: f6 69      mov.l	@r15+,r9
08062cfe: 0b 00      rts
08062d00: f6 68      mov.l	@r15+,r8
08062d02: 52 61      mov.l	@r5,r1
08062d04: 1b 50      mov.l	@(44,r1),r0
08062d06: 0b 40      jsr	@r0  => CALL 0x8046130
08062d08: 53 64      mov	r5,r4
08062d0a: c6 af      bra	0x8062c9a
08062d0c: 09 00      nop
08062d0e: bc 00      mov.b	@(r0,r11),r0
08062d10: ec 00      mov.b	@(r0,r14),r0
08062d12: 09 00      nop
08062d14: 1b 02      .word 0x021b
08062d16: 02 00      stc	sr,r0
08062d18: 02 00      stc	sr,r0
08062d1a: 00 7c      add	#0,r12
08062d1c: 30 61      mov.b	@r3,r1
08062d1e: 04 08      mov.b	r0,@(r0,r8)
08062d20: 1e a0      bra	0x8062d60
08062d22: 04 08      mov.b	r0,@(r0,r8)
08062d24: 5e aa      bra	0x80621e4
08062d26: 04 08      mov.b	r0,@(r0,r8)
08062d28: 22 4f      sts.l	pr,@-r15
08062d2a: 42 61      mov.l	@r4,r1
08062d2c: 18 50      mov.l	@(32,r1),r0
08062d2e: 0b 40      jsr	@r0  => CALL 0x8046130
08062d30: 09 00      nop
08062d32: 26 4f      lds.l	@r15+,pr
08062d34: 0b 00      rts
08062d36: 09 00      nop
08062d38: 86 2f      mov.l	r8,@-r15
08062d3a: 53 68      mov	r5,r8
08062d3c: 96 2f      mov.l	r9,@-r15
08062d3e: a6 2f      mov.l	r10,@-r15
08062d40: b6 2f      mov.l	r11,@-r15
08062d42: 22 4f      sts.l	pr,@-r15
08062d44: 42 61      mov.l	@r4,r1
08062d46: 1b 50      mov.l	@(44,r1),r0
08062d48: 0b 40      jsr	@r0  => CALL 0x8046130
08062d4a: 43 69      mov	r4,r9
08062d4c: 80 30      cmp/eq	r8,r0
08062d4e: 03 8d      bt.s	0x8062d58
08062d50: 83 60      mov	r8,r0
08062d52: ff 88      cmp/eq	#-1,r0
08062d54: 09 8f      bf.s	0x8062d6a
08062d56: 93 64      mov	r9,r4
08062d58: 26 4f      lds.l	@r15+,pr
08062d5a: 93 64      mov	r9,r4
08062d5c: 0c d2      mov.l	0x8062d90,r2	! 8049d5c  ; =0x8049d5c
08062d5e: f6 6b      mov.l	@r15+,r11
08062d60: 83 65      mov	r8,r5
08062d62: f6 6a      mov.l	@r15+,r10
08062d64: f6 69      mov.l	@r15+,r9
08062d66: 2b 42      jmp	@r2
08062d68: f6 68      mov.l	@r15+,r8
08062d6a: 09 da      mov.l	0x8062d90,r10	! 8049d5c  ; =0x8049d5c
08062d6c: 09 db      mov.l	0x8062d94,r11	! 8046130  ; =0x8046130
08062d6e: 0b 4a      jsr	@r10  => CALL 0x8049d5c
08062d70: ff e5      mov	#-1,r5
08062d72: 0b 4b      jsr	@r11  => CALL 0x8046130
08062d74: 03 6a      mov	r0,r10
08062d76: 08 d4      mov.l	0x8062d98,r4	! 21000  ; =0x21000
08062d78: 83 65      mov	r8,r5
08062d7a: 09 e3      mov	#9,r3
08062d7c: 48 35      sub	r4,r5
08062d7e: 36 35      cmp/hi	r3,r5
08062d80: 16 8d      bt.s	0x8062db0
08062d82: 03 6b      mov	r0,r11
08062d84: 05 c7      mova	0x8062d9c,r0
08062d86: 5c 35      add	r5,r5
08062d88: 5d 06      mov.w	@(r0,r5),r6
08062d8a: 23 06      braf	r6
08062d8c: 09 00      nop
08062d8e: 09 00      nop
08062d90: 5c 9d      mov.w	0x8062e4c,r13	! 400b  ; =16395 (0x400b)
08062d92: 04 08      mov.b	r0,@(r0,r8)
08062d94: 30 61      mov.b	@r3,r1
08062d96: 04 08      mov.b	r0,@(r0,r8)
08062d98: 00 10      mov.l	r0,@(0,r0)
08062d9a: 02 00      stc	sr,r0
08062d9c: 5a 02      sts	fpul,r2
08062d9e: 20 02      .word 0x0220
08062da0: e6 01      mov.l	r14,@(r0,r1)
08062da2: 96 01      mov.l	r9,@(r0,r1)
08062da4: 5c 01      mov.b	@(r0,r5),r1
08062da6: 22 01      stc	vbr,r1
08062da8: e8 00      .word 0x00e8
08062daa: ae 00      mov.l	@(r0,r10),r0
08062dac: 74 00      mov.b	r7,@(r0,r0)
08062dae: 3a 00      stc	sgr,r0
08062db0: a2 65      mov.l	@r10,r5
08062db2: a3 64      mov	r10,r4
08062db4: 5f 52      mov.l	@(60,r5),r2
08062db6: 0b 42      jsr	@r2  => CALL 0x8049d5c
08062db8: 00 e5      mov	#0,r5
08062dba: 26 4f      lds.l	@r15+,pr
08062dbc: a3 60      mov	r10,r0
08062dbe: f6 6b      mov.l	@r15+,r11
08062dc0: f6 6a      mov.l	@r15+,r10
08062dc2: f6 69      mov.l	@r15+,r9
08062dc4: 0b 00      rts
08062dc6: f6 68      mov.l	@r15+,r8
08062dc8: a2 65      mov.l	@r10,r5
08062dca: a3 64      mov	r10,r4
08062dcc: c7 97      mov.w	0x8062f5e,r7	! 144  ; =324 (0x144)
08062dce: 14 e6      mov	#20,r6
08062dd0: 40 75      add	#64,r5
08062dd2: 66 d8      mov.l	0x8062f6c,r8	! 806954c  ; =0x806954c
08062dd4: 5b 50      mov.l	@(44,r5),r0
08062dd6: 93 65      mov	r9,r5
08062dd8: 65 d9      mov.l	0x8062f70,r9	! 806a424  ; =0x806a424
08062dda: 0b 40      jsr	@r0  => CALL 0x8046130
08062ddc: 7c 35      add	r7,r5
08062dde: 0b 48      jsr	@r8  => CALL 0x806954c
08062de0: f8 7f      add	#-8,r15
08062de2: 00 e6      mov	#0,r6
08062de4: b3 67      mov	r11,r7
08062de6: 62 2f      mov.l	r6,@r15
08062de8: 03 64      mov	r0,r4
08062dea: 61 1f      mov.l	r6,@(4,r15)
08062dec: 07 e5      mov	#7,r5
08062dee: 0b 49      jsr	@r9  => CALL 0x806a424
08062df0: 0b e6      mov	#11,r6
08062df2: 08 7f      add	#8,r15
08062df4: a3 60      mov	r10,r0
08062df6: 26 4f      lds.l	@r15+,pr
08062df8: f6 6b      mov.l	@r15+,r11
08062dfa: f6 6a      mov.l	@r15+,r10
08062dfc: f6 69      mov.l	@r15+,r9
08062dfe: 0b 00      rts
08062e00: f6 68      mov.l	@r15+,r8
08062e02: a2 61      mov.l	@r10,r1
08062e04: a3 64      mov	r10,r4
08062e06: ab 97      mov.w	0x8062f60,r7	! 1ac  ; =428 (0x1ac)
08062e08: 07 e6      mov	#7,r6
08062e0a: 40 71      add	#64,r1
08062e0c: 93 65      mov	r9,r5
08062e0e: 1b 50      mov.l	@(44,r1),r0
08062e10: 56 d8      mov.l	0x8062f6c,r8	! 806954c  ; =0x806954c
08062e12: 0b 40      jsr	@r0  => CALL 0x8046130
08062e14: 7c 35      add	r7,r5
08062e16: 0b 48      jsr	@r8  => CALL 0x806954c
08062e18: f8 7f      add	#-8,r15
08062e1a: b3 67      mov	r11,r7
08062e1c: 54 db      mov.l	0x8062f70,r11	! 806a424  ; =0x806a424
08062e1e: 00 e4      mov	#0,r4
08062e20: 07 e5      mov	#7,r5
08062e22: 42 2f      mov.l	r4,@r15
08062e24: 0a e6      mov	#10,r6
08062e26: 41 1f      mov.l	r4,@(4,r15)
08062e28: 0b 4b      jsr	@r11  => CALL 0x806a424
08062e2a: 03 64      mov	r0,r4
08062e2c: 08 7f      add	#8,r15
08062e2e: a3 60      mov	r10,r0
08062e30: 26 4f      lds.l	@r15+,pr
08062e32: f6 6b      mov.l	@r15+,r11
08062e34: f6 6a      mov.l	@r15+,r10
08062e36: f6 69      mov.l	@r15+,r9
08062e38: 0b 00      rts
08062e3a: f6 68      mov.l	@r15+,r8
08062e3c: a2 64      mov.l	@r10,r4
08062e3e: 10 e6      mov	#16,r6
08062e40: 8f 93      mov.w	0x8062f62,r3	! 10c  ; =268 (0x10c)
08062e42: 93 65      mov	r9,r5
08062e44: 40 74      add	#64,r4
08062e46: 49 d8      mov.l	0x8062f6c,r8	! 806954c  ; =0x806954c
08062e48: 4b 50      mov.l	@(44,r4),r0
08062e4a: 3c 35      add	r3,r5
08062e4c: 0b 40      jsr	@r0  => CALL 0x8046130
08062e4e: a3 64      mov	r10,r4
08062e50: 0b 48      jsr	@r8  => CALL 0x806954c
08062e52: f8 7f      add	#-8,r15
08062e54: b3 67      mov	r11,r7
08062e56: 46 db      mov.l	0x8062f70,r11	! 806a424  ; =0x806a424
08062e58: 00 e2      mov	#0,r2
08062e5a: 03 64      mov	r0,r4
08062e5c: 22 2f      mov.l	r2,@r15
08062e5e: 07 e5      mov	#7,r5
08062e60: 21 1f      mov.l	r2,@(4,r15)
08062e62: 0b 4b      jsr	@r11  => CALL 0x806a424
08062e64: 09 e6      mov	#9,r6
08062e66: 08 7f      add	#8,r15
08062e68: a3 60      mov	r10,r0
08062e6a: 26 4f      lds.l	@r15+,pr
08062e6c: f6 6b      mov.l	@r15+,r11
08062e6e: f6 6a      mov.l	@r15+,r10
08062e70: f6 69      mov.l	@r15+,r9
08062e72: 0b 00      rts
08062e74: f6 68      mov.l	@r15+,r8
08062e76: a2 66      mov.l	@r10,r6
08062e78: a3 64      mov	r10,r4
08062e7a: 73 93      mov.w	0x8062f64,r3	! 1a4  ; =420 (0x1a4)
08062e7c: 93 65      mov	r9,r5
08062e7e: 40 76      add	#64,r6
08062e80: 3a d9      mov.l	0x8062f6c,r9	! 806954c  ; =0x806954c
08062e82: 6b 50      mov.l	@(44,r6),r0
08062e84: 3c 35      add	r3,r5
08062e86: 3a d8      mov.l	0x8062f70,r8	! 806a424  ; =0x806a424
08062e88: 0b 40      jsr	@r0  => CALL 0x8046130
08062e8a: 07 e6      mov	#7,r6
08062e8c: 0b 49      jsr	@r9  => CALL 0x806954c
08062e8e: f8 7f      add	#-8,r15
08062e90: 00 e2      mov	#0,r2
08062e92: b3 67      mov	r11,r7
08062e94: 22 2f      mov.l	r2,@r15
08062e96: 03 64      mov	r0,r4
08062e98: 21 1f      mov.l	r2,@(4,r15)
08062e9a: 07 e5      mov	#7,r5
08062e9c: 0b 48      jsr	@r8  => CALL 0x806a424
08062e9e: 06 e6      mov	#6,r6
08062ea0: 08 7f      add	#8,r15
08062ea2: a3 60      mov	r10,r0
08062ea4: 26 4f      lds.l	@r15+,pr
08062ea6: f6 6b      mov.l	@r15+,r11
08062ea8: f6 6a      mov.l	@r15+,r10
08062eaa: f6 69      mov.l	@r15+,r9
08062eac: 0b 00      rts
08062eae: f6 68      mov.l	@r15+,r8
08062eb0: a2 65      mov.l	@r10,r5
08062eb2: a3 64      mov	r10,r4
08062eb4: 57 91      mov.w	0x8062f66,r1	! 190  ; =400 (0x190)
08062eb6: 14 e6      mov	#20,r6
08062eb8: 40 75      add	#64,r5
08062eba: 5b 50      mov.l	@(44,r5),r0
08062ebc: 93 65      mov	r9,r5
08062ebe: 2b d9      mov.l	0x8062f6c,r9	! 806954c  ; =0x806954c
08062ec0: 0b 40      jsr	@r0  => CALL 0x8046130
08062ec2: 1c 35      add	r1,r5
08062ec4: 0b 49      jsr	@r9  => CALL 0x806954c
08062ec6: f8 7f      add	#-8,r15
08062ec8: 00 e7      mov	#0,r7
08062eca: 72 2f      mov.l	r7,@r15
08062ecc: 71 1f      mov.l	r7,@(4,r15)
08062ece: b3 67      mov	r11,r7
08062ed0: 27 db      mov.l	0x8062f70,r11	! 806a424  ; =0x806a424
08062ed2: 03 64      mov	r0,r4
08062ed4: 07 e5      mov	#7,r5
08062ed6: 0b 4b      jsr	@r11  => CALL 0x806a424
08062ed8: 04 e6      mov	#4,r6
08062eda: 08 7f      add	#8,r15
08062edc: a3 60      mov	r10,r0
08062ede: 26 4f      lds.l	@r15+,pr
08062ee0: f6 6b      mov.l	@r15+,r11
08062ee2: f6 6a      mov.l	@r15+,r10
08062ee4: f6 69      mov.l	@r15+,r9
08062ee6: 0b 00      rts
08062ee8: f6 68      mov.l	@r15+,r8
08062eea: a2 64      mov.l	@r10,r4
08062eec: 93 65      mov	r9,r5
08062eee: 3b 96      mov.w	0x8062f68,r6	! 188  ; =392 (0x188)
08062ef0: 40 74      add	#64,r4
08062ef2: 1f d9      mov.l	0x8062f70,r9	! 806a424  ; =0x806a424
08062ef4: 4b 58      mov.l	@(44,r4),r8
08062ef6: 6c 35      add	r6,r5
08062ef8: a3 64      mov	r10,r4
08062efa: 0b 48      jsr	@r8  => CALL 0x806a424
08062efc: 08 e6      mov	#8,r6
08062efe: 1b d0      mov.l	0x8062f6c,r0	! 806954c  ; =0x806954c
08062f00: 0b 40      jsr	@r0  => CALL 0x806954c
08062f02: f8 7f      add	#-8,r15
08062f04: 00 e3      mov	#0,r3
08062f06: b3 67      mov	r11,r7
08062f08: 32 2f      mov.l	r3,@r15
08062f0a: 03 64      mov	r0,r4
08062f0c: 31 1f      mov.l	r3,@(4,r15)
08062f0e: 07 e5      mov	#7,r5
08062f10: 0b 49      jsr	@r9  => CALL 0x806a424
08062f12: 03 e6      mov	#3,r6
08062f14: 08 7f      add	#8,r15
08062f16: a3 60      mov	r10,r0
08062f18: 26 4f      lds.l	@r15+,pr
08062f1a: f6 6b      mov.l	@r15+,r11
08062f1c: f6 6a      mov.l	@r15+,r10
08062f1e: f6 69      mov.l	@r15+,r9
08062f20: 0b 00      rts
08062f22: f6 68      mov.l	@r15+,r8
08062f24: a2 62      mov.l	@r10,r2
08062f26: a3 64      mov	r10,r4
08062f28: 1f 91      mov.w	0x8062f6a,r1	! 180  ; =384 (0x180)
08062f2a: 08 e6      mov	#8,r6
08062f2c: 40 72      add	#64,r2
08062f2e: 93 65      mov	r9,r5
08062f30: 2b 58      mov.l	@(44,r2),r8
08062f32: 0b 48      jsr	@r8  => CALL 0x806a424
08062f34: 1c 35      add	r1,r5
08062f36: 0d d0      mov.l	0x8062f6c,r0	! 806954c  ; =0x806954c
08062f38: 0b 40      jsr	@r0  => CALL 0x806954c
08062f3a: f8 7f      add	#-8,r15
08062f3c: b3 67      mov	r11,r7
08062f3e: 0c db      mov.l	0x8062f70,r11	! 806a424  ; =0x806a424
08062f40: 00 e5      mov	#0,r5
08062f42: 03 64      mov	r0,r4
08062f44: 52 2f      mov.l	r5,@r15
08062f46: 02 e6      mov	#2,r6
08062f48: 51 1f      mov.l	r5,@(4,r15)
08062f4a: 0b 4b      jsr	@r11  => CALL 0x806a424
08062f4c: 07 e5      mov	#7,r5
08062f4e: 08 7f      add	#8,r15
08062f50: a3 60      mov	r10,r0
08062f52: 26 4f      lds.l	@r15+,pr
08062f54: f6 6b      mov.l	@r15+,r11
08062f56: f6 6a      mov.l	@r15+,r10
08062f58: f6 69      mov.l	@r15+,r9
08062f5a: 0b 00      rts
08062f5c: f6 68      mov.l	@r15+,r8
08062f5e: 44 01      mov.b	r4,@(r0,r1)
08062f60: ac 01      mov.b	@(r0,r10),r1
08062f62: 0c 01      mov.b	@(r0,r0),r1
08062f64: a4 01      mov.b	r10,@(r0,r1)
08062f66: 90 01      .word 0x0190
08062f68: 88 01      .word 0x0188
08062f6a: 80 01      .word 0x0180
08062f6c: 4c 95      mov.w	0x8063008,r5	! 6403  ; =25603 (0x6403)
08062f6e: 06 08      mov.l	r0,@(r0,r8)
08062f70: 24 a4      bra	0x80637bc
08062f72: 06 08      mov.l	r0,@(r0,r8)
08062f74: a2 67      mov.l	@r10,r7
08062f76: a3 64      mov	r10,r4
08062f78: 53 96      mov.w	0x8063022,r6	! 178  ; =376 (0x178)
08062f7a: 93 65      mov	r9,r5
08062f7c: 40 77      add	#64,r7
08062f7e: 2a d9      mov.l	0x8063028,r9	! 806954c  ; =0x806954c
08062f80: 7b 58      mov.l	@(44,r7),r8
08062f82: 6c 35      add	r6,r5
08062f84: 0b 48      jsr	@r8  => CALL 0x806a424
08062f86: 08 e6      mov	#8,r6
08062f88: 0b 49      jsr	@r9  => CALL 0x806954c
08062f8a: f8 7f      add	#-8,r15
08062f8c: 00 e4      mov	#0,r4
08062f8e: 42 2f      mov.l	r4,@r15
08062f90: 41 1f      mov.l	r4,@(4,r15)
08062f92: 03 64      mov	r0,r4
08062f94: 25 d0      mov.l	0x806302c,r0	! 806a424  ; =0x806a424
08062f96: b3 67      mov	r11,r7
08062f98: 07 e5      mov	#7,r5
08062f9a: 0b 40      jsr	@r0  => CALL 0x806a424
08062f9c: 01 e6      mov	#1,r6
08062f9e: 08 7f      add	#8,r15
08062fa0: a3 60      mov	r10,r0
08062fa2: 26 4f      lds.l	@r15+,pr
08062fa4: f6 6b      mov.l	@r15+,r11
08062fa6: f6 6a      mov.l	@r15+,r10
08062fa8: f6 69      mov.l	@r15+,r9
08062faa: 0b 00      rts
08062fac: f6 68      mov.l	@r15+,r8
08062fae: a2 63      mov.l	@r10,r3
08062fb0: a3 64      mov	r10,r4
08062fb2: 37 92      mov.w	0x8063024,r2	! 170  ; =368 (0x170)
08062fb4: 08 e6      mov	#8,r6
08062fb6: 40 73      add	#64,r3
08062fb8: 93 65      mov	r9,r5
08062fba: 3b 58      mov.l	@(44,r3),r8
08062fbc: 1a d9      mov.l	0x8063028,r9	! 806954c  ; =0x806954c
08062fbe: 0b 48      jsr	@r8  => CALL 0x806a424
08062fc0: 2c 35      add	r2,r5
08062fc2: 0b 49      jsr	@r9  => CALL 0x806954c
08062fc4: f8 7f      add	#-8,r15
08062fc6: b3 67      mov	r11,r7
08062fc8: 18 db      mov.l	0x806302c,r11	! 806a424  ; =0x806a424
08062fca: 00 e1      mov	#0,r1
08062fcc: 03 64      mov	r0,r4
08062fce: 12 2f      mov.l	r1,@r15
08062fd0: 07 e5      mov	#7,r5
08062fd2: 11 1f      mov.l	r1,@(4,r15)
08062fd4: 0b 4b      jsr	@r11  => CALL 0x806a424
08062fd6: 00 e6      mov	#0,r6
08062fd8: 08 7f      add	#8,r15
08062fda: a3 60      mov	r10,r0
08062fdc: 26 4f      lds.l	@r15+,pr
08062fde: f6 6b      mov.l	@r15+,r11
08062fe0: f6 6a      mov.l	@r15+,r10
08062fe2: f6 69      mov.l	@r15+,r9
08062fe4: 0b 00      rts
08062fe6: f6 68      mov.l	@r15+,r8
08062fe8: a2 61      mov.l	@r10,r1
08062fea: a3 64      mov	r10,r4
08062fec: 1b 97      mov.w	0x8063026,r7	! 100  ; =256 (0x100)
08062fee: 0c e6      mov	#12,r6
08062ff0: 40 71      add	#64,r1
08062ff2: 93 65      mov	r9,r5
08062ff4: 1b 50      mov.l	@(44,r1),r0
08062ff6: 0c d9      mov.l	0x8063028,r9	! 806954c  ; =0x806954c
08062ff8: 0c d8      mov.l	0x806302c,r8	! 806a424  ; =0x806a424
08062ffa: 0b 40      jsr	@r0  => CALL 0x806a424
08062ffc: 7c 35      add	r7,r5
08062ffe: 0b 49      jsr	@r9  => CALL 0x806954c
08063000: f8 7f      add	#-8,r15
08063002: 00 e5      mov	#0,r5
08063004: b3 67      mov	r11,r7
08063006: 52 2f      mov.l	r5,@r15
08063008: 03 64      mov	r0,r4
0806300a: 51 1f      mov.l	r5,@(4,r15)
0806300c: 08 e6      mov	#8,r6
0806300e: 0b 48      jsr	@r8  => CALL 0x806a424
08063010: 07 e5      mov	#7,r5
08063012: 08 7f      add	#8,r15
08063014: a3 60      mov	r10,r0
08063016: 26 4f      lds.l	@r15+,pr
08063018: f6 6b      mov.l	@r15+,r11
0806301a: f6 6a      mov.l	@r15+,r10
0806301c: f6 69      mov.l	@r15+,r9
0806301e: 0b 00      rts
08063020: f6 68      mov.l	@r15+,r8
08063022: 78 01      .word 0x0178
08063024: 70 01      .word 0x0170
08063026: 00 01      .word 0x0100
08063028: 4c 95      mov.w	0x80630c4,r5	! 2f86  ; =12166 (0x2f86)
0806302a: 06 08      mov.l	r0,@(r0,r8)
0806302c: 24 a4      bra	0x8063878
0806302e: 06 08      mov.l	r0,@(r0,r8)
08063030: 10 d2      mov.l	0x8063074,r2	! ffff  ; =0xffff
08063032: 43 60      mov	r4,r0
08063034: 86 2f      mov.l	r8,@-r15
08063036: 20 35      cmp/eq	r2,r5
08063038: 96 2f      mov.l	r9,@-r15
0806303a: 29 08      movt	r8
0806303c: 01 88      cmp/eq	#1,r0
0806303e: 29 01      movt	r1
08063040: 89 21      and	r8,r1
08063042: 18 21      tst	r1,r1
08063044: 43 69      mov	r4,r9
08063046: 0e 8f      bf.s	0x8063066
08063048: 22 4f      sts.l	pr,@-r15
0806304a: 98 29      tst	r9,r9
0806304c: 29 04      movt	r4
0806304e: 89 24      and	r8,r4
08063050: 48 24      tst	r4,r4
08063052: 03 8f      bf.s	0x806305c
08063054: 26 4f      lds.l	@r15+,pr
08063056: f6 69      mov.l	@r15+,r9
08063058: 0b 00      rts
0806305a: f6 68      mov.l	@r15+,r8
0806305c: 06 d5      mov.l	0x8063078,r5	! 804a370  ; =0x804a370
0806305e: f6 69      mov.l	@r15+,r9
08063060: 06 d4      mov.l	0x806307c,r4	! 80bc02c  ; =0x80bc02c
08063062: 2b 45      jmp	@r5
08063064: f6 68      mov.l	@r15+,r8
08063066: 06 d3      mov.l	0x8063080,r3	! 804a36c  ; =0x804a36c
08063068: 04 d4      mov.l	0x806307c,r4	! 80bc02c  ; =0x80bc02c
0806306a: 06 d5      mov.l	0x8063084,r5	! 80a9ad4  ; 'CProcessCh5_hfs'
0806306c: 0b 43      jsr	@r3  => CALL 0x804a36c
0806306e: 09 00      nop
08063070: ec af      bra	0x806304c
08063072: 98 29      tst	r9,r9
08063074: ff ff      .word 0xffff
08063076: 00 00      .word 0x0000
08063078: 70 a3      bra	0x806375c
0806307a: 04 08      mov.b	r0,@(r0,r8)
0806307c: 2c c0      mov.b	r0,@(44,gbr)
0806307e: 0b 08      .word 0x080b
08063080: 6c a3      bra	0x806375c
08063082: 04 08      mov.b	r0,@(r0,r8)
08063084: d4 9a      mov.w	0x8063230,r10	! 6483  ; =25731 (0x6483)
08063086: 0a 08      sts	mach,r8
08063088: 01 d1      mov.l	0x8063090,r1	! 8063030  ; =0x8063030
0806308a: 02 d5      mov.l	0x8063094,r5	! ffff  ; =0xffff
0806308c: 2b 41      jmp	@r1
0806308e: 01 e4      mov	#1,r4
08063090: 30 30      cmp/eq	r3,r0
08063092: 06 08      mov.l	r0,@(r0,r8)
08063094: ff ff      .word 0xffff
08063096: 00 00      .word 0x0000
08063098: 01 d1      mov.l	0x80630a0,r1	! 8063030  ; =0x8063030
0806309a: 02 d5      mov.l	0x80630a4,r5	! ffff  ; =0xffff
0806309c: 2b 41      jmp	@r1
0806309e: 00 e4      mov	#0,r4
080630a0: 30 30      cmp/eq	r3,r0
080630a2: 06 08      mov.l	r0,@(r0,r8)
080630a4: ff ff      .word 0xffff
080630a6: 00 00      .word 0x0000
080630a8: 04 d1      mov.l	0x80630bc,r1	! 80bc034  ; =0x80bc034
080630aa: 12 60      mov.l	@r1,r0
080630ac: 08 20      tst	r0,r0
080630ae: 01 89      bt	0x80630b4
080630b0: 0b 00      rts
080630b2: 09 00      nop
080630b4: 02 d0      mov.l	0x80630c0,r0	! 80a9c28  ; 'unknown'
080630b6: 0b 00      rts
080630b8: 09 00      nop
080630ba: 09 00      nop
080630bc: 34 c0      mov.b	r0,@(52,gbr)
080630be: 0b 08      .word 0x080b
080630c0: 28 9c      mov.w	0x8063114,r12	! 1dc2  ; =7618 (0x1dc2)
080630c2: 0a 08      sts	mach,r8
080630c4: 86 2f      mov.l	r8,@-r15
080630c6: 96 2f      mov.l	r9,@-r15
080630c8: 43 69      mov	r4,r9
080630ca: a6 2f      mov.l	r10,@-r15
080630cc: 93 68      mov	r9,r8
080630ce: b6 2f      mov.l	r11,@-r15
080630d0: 93 6b      mov	r9,r11
080630d2: 3d d1      mov.l	0x80631c8,r1	! 804a2a4  ; =0x804a2a4
080630d4: 7c 78      add	#124,r8
080630d6: c6 2f      mov.l	r12,@-r15
080630d8: 00 ec      mov	#0,r12
080630da: d6 2f      mov.l	r13,@-r15
080630dc: 22 4f      sts.l	pr,@-r15
080630de: 0b 41      jsr	@r1  => CALL 0x804a2a4
080630e0: 93 6d      mov	r9,r13
080630e2: 6b 90      mov.w	0x80631bc,r0	! bc  ; =188 (0xbc)
080630e4: 01 e4      mov	#1,r4
080630e6: 6a 96      mov.w	0x80631be,r6	! 13c  ; =316 (0x13c)
080630e8: c6 09      mov.l	r12,@(r0,r9)
080630ea: 69 90      mov.w	0x80631c0,r0	! 174  ; =372 (0x174)
080630ec: 6c 3b      add	r6,r11
080630ee: 40 76      add	#64,r6
080630f0: 36 d5      mov.l	0x80631cc,r5	! 804c580  ; =0x804c580
080630f2: c5 09      mov.w	r12,@(r0,r9)
080630f4: 0c 70      add	#12,r0
080630f6: c5 09      mov.w	r12,@(r0,r9)
080630f8: 6c 3d      add	r6,r13
080630fa: 62 90      mov.w	0x80631c2,r0	! 18c  ; =396 (0x18c)
080630fc: 34 d7      mov.l	0x80631d0,r7	! 80a9aec  ; =0x80a9aec
080630fe: c5 18      mov.l	r12,@(20,r8)
08063100: c6 18      mov.l	r12,@(24,r8)
08063102: c7 18      mov.l	r12,@(28,r8)
08063104: c8 18      mov.l	r12,@(32,r8)
08063106: c9 18      mov.l	r12,@(36,r8)
08063108: ca 18      mov.l	r12,@(40,r8)
0806310a: cb 18      mov.l	r12,@(44,r8)
0806310c: cb 1b      mov.l	r12,@(44,r11)
0806310e: cd 1b      mov.l	r12,@(52,r11)
08063110: cf 1b      mov.l	r12,@(60,r11)
08063112: c0 1d      mov.l	r12,@(0,r13)
08063114: c2 1d      mov.l	r12,@(8,r13)
08063116: c3 1d      mov.l	r12,@(12,r13)
08063118: 93 6c      mov	r9,r12
0806311a: 0c 3c      add	r0,r12
0806311c: 93 6d      mov	r9,r13
0806311e: 01 70      add	#1,r0
08063120: 72 29      mov.l	r7,@r9
08063122: 0c 3d      add	r0,r13
08063124: 40 2c      mov.b	r4,@r12
08063126: 03 70      add	#3,r0
08063128: 40 2d      mov.b	r4,@r13
0806312a: 93 64      mov	r9,r4
0806312c: 0b 45      jsr	@r5  => CALL 0x804c580
0806312e: 0c 34      add	r0,r4
08063130: 28 d3      mov.l	0x80631d4,r3	! 200d2  ; =0x200d2
08063132: 14 e6      mov	#20,r6
08063134: 28 da      mov.l	0x80631d8,r10	! 80453e8  ; =memset
08063136: 00 e5      mov	#0,r5
08063138: 3c 18      mov.l	r3,@(48,r8)
0806313a: 01 73      add	#1,r3
0806313c: 42 92      mov.w	0x80631c4,r2	! e8  ; =232 (0xe8)
0806313e: 93 64      mov	r9,r4
08063140: 3d 18      mov.l	r3,@(52,r8)
08063142: 01 73      add	#1,r3
08063144: 3e 18      mov.l	r3,@(56,r8)
08063146: 01 73      add	#1,r3
08063148: 3f 18      mov.l	r3,@(60,r8)
0806314a: 0b 4a      jsr	@r10  => CALL memset
0806314c: 2c 34      add	r2,r4
0806314e: 23 da      mov.l	0x80631dc,r10	! 8048288  ; =0x8048288
08063150: 0b 4a      jsr	@r10  => CALL 0x8048288
08063152: 09 00      nop
08063154: 02 61      mov.l	@r0,r1
08063156: 22 d5      mov.l	0x80631e0,r5	! 2021b  ; =0x2021b
08063158: 7c 71      add	#124,r1
0806315a: 11 5b      mov.l	@(4,r1),r11
0806315c: 0b 4b      jsr	@r11  => CALL 0x806a424
0806315e: 03 64      mov	r0,r4
08063160: 02 66      mov.l	@r0,r6
08063162: 03 68      mov	r0,r8
08063164: 93 65      mov	r9,r5
08063166: 83 64      mov	r8,r4
08063168: 6e 50      mov.l	@(56,r6),r0
0806316a: 0b 40      jsr	@r0  => CALL 0x80a9c28
0806316c: ff e6      mov	#-1,r6
0806316e: 82 65      mov.l	@r8,r5
08063170: 83 64      mov	r8,r4
08063172: 58 5b      mov.l	@(32,r5),r11
08063174: 0b 4b      jsr	@r11  => CALL 0x806a424
08063176: ff e5      mov	#-1,r5
08063178: 1a db      mov.l	0x80631e4,r11	! 804aa5e  ; =0x804aa5e
0806317a: 0b 4b      jsr	@r11  => CALL 0x804aa5e
0806317c: 03 64      mov	r0,r4
0806317e: 0b 4a      jsr	@r10  => CALL 0x8048288
08063180: 00 2c      mov.b	r0,@r12
08063182: 02 64      mov.l	@r0,r4
08063184: 18 d5      mov.l	0x80631e8,r5	! 2025f  ; =0x2025f
08063186: 7c 74      add	#124,r4
08063188: 41 5c      mov.l	@(4,r4),r12
0806318a: 0b 4c      jsr	@r12
0806318c: 03 64      mov	r0,r4
0806318e: 02 62      mov.l	@r0,r2
08063190: 03 68      mov	r0,r8
08063192: ff e6      mov	#-1,r6
08063194: 93 65      mov	r9,r5
08063196: 2e 5a      mov.l	@(56,r2),r10
08063198: 0b 4a      jsr	@r10  => CALL 0x8048288
0806319a: 03 64      mov	r0,r4
0806319c: 82 61      mov.l	@r8,r1
0806319e: 83 64      mov	r8,r4
080631a0: 18 50      mov.l	@(32,r1),r0
080631a2: 0b 40      jsr	@r0  => CALL 0x80a9c28
080631a4: ff e5      mov	#-1,r5
080631a6: 0b 4b      jsr	@r11  => CALL 0x804aa5e
080631a8: 03 64      mov	r0,r4
080631aa: 00 2d      mov.b	r0,@r13
080631ac: 26 4f      lds.l	@r15+,pr
080631ae: f6 6d      mov.l	@r15+,r13
080631b0: f6 6c      mov.l	@r15+,r12
080631b2: f6 6b      mov.l	@r15+,r11
080631b4: f6 6a      mov.l	@r15+,r10
080631b6: f6 69      mov.l	@r15+,r9
080631b8: 0b 00      rts
080631ba: f6 68      mov.l	@r15+,r8
080631bc: bc 00      mov.b	@(r0,r11),r0
080631be: 3c 01      mov.b	@(r0,r3),r1
080631c0: 74 01      mov.b	r7,@(r0,r1)
080631c2: 8c 01      mov.b	@(r0,r8),r1
080631c4: e8 00      .word 0x00e8
080631c6: 09 00      nop
080631c8: a4 a2      bra	0x8063714
080631ca: 04 08      mov.b	r0,@(r0,r8)
080631cc: 80 c5      mov.w	@(256,gbr),r0
080631ce: 04 08      mov.b	r0,@(r0,r8)
080631d0: ec 9a      mov.w	0x80633ac,r10	! 7f04  ; =32516 (0x7f04)
080631d2: 0a 08      sts	mach,r8
080631d4: d2 00      stc	r5_bank,r0
080631d6: 02 00      stc	sr,r0
080631d8: e8 53      mov.l	@(32,r14),r3
080631da: 04 08      mov.b	r0,@(r0,r8)
080631dc: 88 82      .word 0x8288
080631de: 04 08      mov.b	r0,@(r0,r8)
080631e0: 1b 02      .word 0x021b
080631e2: 02 00      stc	sr,r0
080631e4: 5e aa      bra	0x80626a4
080631e6: 04 08      mov.b	r0,@(r0,r8)
080631e8: 5f 02      mac.l	@r5+,@r2+
080631ea: 02 00      stc	sr,r0
080631ec: 07 d0      mov.l	0x806320c,r0	! 804a558  ; =0x804a558
080631ee: 86 2f      mov.l	r8,@-r15
080631f0: 43 68      mov	r4,r8
080631f2: 07 d3      mov.l	0x8063210,r3	! 80a9aec  ; =0x80a9aec
080631f4: 09 92      mov.w	0x806320a,r2	! 190  ; =400 (0x190)
080631f6: 22 4f      sts.l	pr,@-r15
080631f8: 32 24      mov.l	r3,@r4
080631fa: 0b 40      jsr	@r0  => CALL 0x804a558
080631fc: 2c 34      add	r2,r4
080631fe: 05 d1      mov.l	0x8063214,r1	! 804a1e0  ; =0x804a1e0
08063200: 0b 41      jsr	@r1  => CALL 0x804a1e0
08063202: 83 64      mov	r8,r4
08063204: 26 4f      lds.l	@r15+,pr
08063206: 0b 00      rts
08063208: f6 68      mov.l	@r15+,r8
0806320a: 90 01      .word 0x0190
0806320c: 58 a5      bra	0x8063cc0
0806320e: 04 08      mov.b	r0,@(r0,r8)
08063210: ec 9a      mov.w	0x80633ec,r10	! 2f86  ; =12166 (0x2f86)
08063212: 0a 08      sts	mach,r8
08063214: e0 a1      bra	0x80635d8
08063216: 04 08      mov.b	r0,@(r0,r8)
08063218: 86 2f      mov.l	r8,@-r15
0806321a: 43 68      mov	r4,r8
0806321c: 08 d2      mov.l	0x8063240,r2	! 804a558  ; =0x804a558
0806321e: 09 d4      mov.l	0x8063244,r4	! 80a9aec  ; =0x80a9aec
08063220: 0c 93      mov.w	0x806323c,r3	! 190  ; =400 (0x190)
08063222: 22 4f      sts.l	pr,@-r15
08063224: 42 28      mov.l	r4,@r8
08063226: 83 64      mov	r8,r4
08063228: 0b 42      jsr	@r2  => CALL 0x804a558
0806322a: 3c 34      add	r3,r4
0806322c: 06 d0      mov.l	0x8063248,r0	! 804a1e0  ; =0x804a1e0
0806322e: 0b 40      jsr	@r0  => CALL 0x804a1e0
08063230: 83 64      mov	r8,r4
08063232: 26 4f      lds.l	@r15+,pr
08063234: 05 d1      mov.l	0x806324c,r1	! 8091438  ; =_ZdlPv
08063236: 83 64      mov	r8,r4
08063238: 2b 41      jmp	@r1
0806323a: f6 68      mov.l	@r15+,r8
0806323c: 90 01      .word 0x0190
0806323e: 09 00      nop
08063240: 58 a5      bra	0x8063cf4
08063242: 04 08      mov.b	r0,@(r0,r8)
08063244: ec 9a      mov.w	0x8063420,r10	! d120  ; =-12000 (0xd120)
08063246: 0a 08      sts	mach,r8
08063248: e0 a1      bra	0x806360c
0806324a: 04 08      mov.b	r0,@(r0,r8)
0806324c: 38 14      mov.l	r3,@(32,r4)
0806324e: 09 08      .word 0x0809
08063250: 04 d1      mov.l	0x8063264,r1	! 80bc034  ; =0x80bc034
08063252: 10 35      cmp/eq	r1,r5
08063254: 02 8f      bf.s	0x806325c
08063256: 43 60      mov	r4,r0
08063258: 0b 00      rts
0806325a: 09 00      nop
0806325c: 02 d0      mov.l	0x8063268,r0	! 8045f68  ; =0x8045f68
0806325e: 2b 40      jmp	@r0
08063260: 09 00      nop
08063262: 09 00      nop
08063264: 34 c0      mov.b	r0,@(52,gbr)
08063266: 0b 08      .word 0x080b
08063268: 68 5f      mov.l	@(32,r6),r15
0806326a: 04 08      mov.b	r0,@(r0,r8)
0806326c: 86 2f      mov.l	r8,@-r15
0806326e: 73 60      mov	r7,r0
08063270: 96 2f      mov.l	r9,@-r15
08063272: 02 88      cmp/eq	#2,r0
08063274: a6 2f      mov.l	r10,@-r15
08063276: 43 6a      mov	r4,r10
08063278: b6 2f      mov.l	r11,@-r15
0806327a: c6 2f      mov.l	r12,@-r15
0806327c: 63 6c      mov	r6,r12
0806327e: 22 4f      sts.l	pr,@-r15
08063280: 02 8d      bt.s	0x8063288
08063282: fc 7f      add	#-4,r15
08063284: 8d a0      bra	0x80633a2
08063286: 73 65      mov	r7,r5
08063288: 98 90      mov.w	0x80633bc,r0	! 174  ; =372 (0x174)
0806328a: 43 69      mov	r4,r9
0806328c: 97 97      mov.w	0x80633be,r7	! 190  ; =400 (0x190)
0806328e: 4c d8      mov.l	0x80633c0,r8	! 804a99c  ; =0x804a99c
08063290: 4d 06      mov.w	@(r0,r4),r6
08063292: 7c 39      add	r7,r9
08063294: 93 64      mov	r9,r4
08063296: 0b 48      jsr	@r8  => CALL 0x804a99c
08063298: 6d 65      extu.w	r6,r5
0806329a: a2 65      mov.l	@r10,r5
0806329c: a3 64      mov	r10,r4
0806329e: 7c 75      add	#124,r5
080632a0: 51 50      mov.l	@(4,r5),r0
080632a2: 48 d5      mov.l	0x80633c4,r5	! 200d9  ; =0x200d9
080632a4: 0b 40      jsr	@r0  => CALL 0x8045f68
080632a6: 00 e8      mov	#0,r8
080632a8: 02 64      mov.l	@r0,r4
080632aa: 93 65      mov	r9,r5
080632ac: ff e6      mov	#-1,r6
080632ae: 46 d9      mov.l	0x80633c8,r9	! 804478c  ; =memcpy
080632b0: 45 5b      mov.l	@(20,r4),r11
080632b2: 0b 4b      jsr	@r11  => CALL 0x804aa5e
080632b4: 03 64      mov	r0,r4
080632b6: f3 64      mov	r15,r4
080632b8: c3 65      mov	r12,r5
080632ba: 02 e6      mov	#2,r6
080632bc: 0b 49      jsr	@r9  => CALL memcpy
080632be: 81 2f      mov.w	r8,@r15
080632c0: f3 6b      mov	r15,r11
080632c2: 02 7b      add	#2,r11
080632c4: 81 2b      mov.w	r8,@r11
080632c6: b3 64      mov	r11,r4
080632c8: c3 65      mov	r12,r5
080632ca: 02 e6      mov	#2,r6
080632cc: 0b 49      jsr	@r9  => CALL memcpy
080632ce: 02 75      add	#2,r5
080632d0: 3e d2      mov.l	0x80633cc,r2	! 80b9978  ; =0x80b9978
080632d2: 22 60      mov.l	@r2,r0
080632d4: 08 20      tst	r0,r0
080632d6: 53 89      bt	0x8063380
080632d8: 3d d0      mov.l	0x80633d0,r0	! 8046130  ; =0x8046130
080632da: 0b 40      jsr	@r0  => CALL 0x8046130
080632dc: fc 7f      add	#-4,r15
080632de: 04 e6      mov	#4,r6
080632e0: fc 36      add	r15,r6
080632e2: 61 65      mov.w	@r6,r5
080632e4: 3b d3      mov.l	0x80633d4,r3	! 8047d90  ; =0x8047d90
080632e6: b1 67      mov.w	@r11,r7
080632e8: 5d 64      extu.w	r5,r4
080632ea: 42 2f      mov.l	r4,@r15
080632ec: 03 65      mov	r0,r5
080632ee: 3a d4      mov.l	0x80633d8,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
080632f0: 3a d6      mov.l	0x80633dc,r6	! 80a9bbc  ; 'SpeedoPulse'
080632f2: 0b 43      jsr	@r3  => CALL 0x8047d90
080632f4: 7d 67      extu.w	r7,r7
080632f6: 04 7f      add	#4,r15
080632f8: 61 94      mov.w	0x80633be,r4	! 190  ; =400 (0x190)
080632fa: a3 6c      mov	r10,r12
080632fc: 30 d8      mov.l	0x80633c0,r8	! 804a99c  ; =0x804a99c
080632fe: f1 65      mov.w	@r15,r5
08063300: 4c 3c      add	r4,r12
08063302: c3 64      mov	r12,r4
08063304: 0b 48      jsr	@r8  => CALL 0x804a99c
08063306: 5d 65      extu.w	r5,r5
08063308: a2 67      mov.l	@r10,r7
0806330a: a3 68      mov	r10,r8
0806330c: 7c 78      add	#124,r8
0806330e: a3 64      mov	r10,r4
08063310: 7c 77      add	#124,r7
08063312: 71 5b      mov.l	@(4,r7),r11
08063314: 0b 4b      jsr	@r11  => CALL 0x804aa5e
08063316: 8c 55      mov.l	@(48,r8),r5
08063318: 02 63      mov.l	@r0,r3
0806331a: c3 65      mov	r12,r5
0806331c: ff e6      mov	#-1,r6
0806331e: 35 59      mov.l	@(20,r3),r9
08063320: 0b 49      jsr	@r9  => CALL memcpy
08063322: 03 64      mov	r0,r4
08063324: a2 61      mov.l	@r10,r1
08063326: a3 64      mov	r10,r4
08063328: 7c 71      add	#124,r1
0806332a: 11 50      mov.l	@(4,r1),r0
0806332c: 0b 40      jsr	@r0  => CALL 0x8046130
0806332e: 8d 55      mov.l	@(52,r8),r5
08063330: 02 66      mov.l	@r0,r6
08063332: c3 65      mov	r12,r5
08063334: 03 64      mov	r0,r4
08063336: 65 5b      mov.l	@(20,r6),r11
08063338: 0b 4b      jsr	@r11  => CALL 0x804aa5e
0806333a: ff e6      mov	#-1,r6
0806333c: a2 64      mov.l	@r10,r4
0806333e: 8e 55      mov.l	@(56,r8),r5
08063340: 7c 74      add	#124,r4
08063342: 41 59      mov.l	@(4,r4),r9
08063344: 0b 49      jsr	@r9  => CALL memcpy
08063346: a3 64      mov	r10,r4
08063348: 02 67      mov.l	@r0,r7
0806334a: 03 63      mov	r0,r3
0806334c: c3 65      mov	r12,r5
0806334e: 33 64      mov	r3,r4
08063350: 75 50      mov.l	@(20,r7),r0
08063352: 0b 40      jsr	@r0  => CALL 0x8046130
08063354: ff e6      mov	#-1,r6
08063356: a2 62      mov.l	@r10,r2
08063358: a3 64      mov	r10,r4
0806335a: 7c 72      add	#124,r2
0806335c: 21 5b      mov.l	@(4,r2),r11
0806335e: 0b 4b      jsr	@r11  => CALL 0x804aa5e
08063360: 8f 55      mov.l	@(60,r8),r5
08063362: 02 61      mov.l	@r0,r1
08063364: 03 64      mov	r0,r4
08063366: c3 65      mov	r12,r5
08063368: 15 5a      mov.l	@(20,r1),r10
0806336a: 0b 4a      jsr	@r10  => CALL 0x8048288
0806336c: ff e6      mov	#-1,r6
0806336e: 00 e0      mov	#0,r0
08063370: 04 7f      add	#4,r15
08063372: 26 4f      lds.l	@r15+,pr
08063374: f6 6c      mov.l	@r15+,r12
08063376: f6 6b      mov.l	@r15+,r11
08063378: f6 6a      mov.l	@r15+,r10
0806337a: f6 69      mov.l	@r15+,r9
0806337c: 0b 00      rts
0806337e: f6 68      mov.l	@r15+,r8
08063380: 13 d8      mov.l	0x80633d0,r8	! 8046130  ; =0x8046130
08063382: 17 dc      mov.l	0x80633e0,r12	! 8047dfc  ; =0x8047dfc
08063384: 0b 48      jsr	@r8  => CALL 0x8046130
08063386: fc 7f      add	#-4,r15
08063388: 04 e2      mov	#4,r2
0806338a: fc 32      add	r15,r2
0806338c: b1 69      mov.w	@r11,r9
0806338e: 03 65      mov	r0,r5
08063390: 21 6b      mov.w	@r2,r11
08063392: 11 d4      mov.l	0x80633d8,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063394: 9d 67      extu.w	r9,r7
08063396: bd 61      extu.w	r11,r1
08063398: 10 d6      mov.l	0x80633dc,r6	! 80a9bbc  ; 'SpeedoPulse'
0806339a: 0b 4c      jsr	@r12  => CALL 0x8047dfc
0806339c: 12 2f      mov.l	r1,@r15
0806339e: ab af      bra	0x80632f8
080633a0: 04 7f      add	#4,r15
080633a2: 10 d1      mov.l	0x80633e4,r1	! 8047d24  ; =0x8047d24
080633a4: 10 d4      mov.l	0x80633e8,r4	! 80a9c48  ; 'CProcessCh5::processSpeedoPulse length error %i/%i\n'
080633a6: 0b 41      jsr	@r1  => CALL 0x8047d24
080633a8: 02 e6      mov	#2,r6
080633aa: ff e0      mov	#-1,r0
080633ac: 04 7f      add	#4,r15
080633ae: 26 4f      lds.l	@r15+,pr
080633b0: f6 6c      mov.l	@r15+,r12
080633b2: f6 6b      mov.l	@r15+,r11
080633b4: f6 6a      mov.l	@r15+,r10
080633b6: f6 69      mov.l	@r15+,r9
080633b8: 0b 00      rts
080633ba: f6 68      mov.l	@r15+,r8
080633bc: 74 01      mov.b	r7,@(r0,r1)
080633be: 90 01      .word 0x0190
080633c0: 9c a9      bra	0x80626fc
080633c2: 04 08      mov.b	r0,@(r0,r8)
080633c4: d9 00      .word 0x00d9
080633c6: 02 00      stc	sr,r0
080633c8: 8c 47      shad	r8,r7
080633ca: 04 08      mov.b	r0,@(r0,r8)
080633cc: 78 99      mov.w	0x80634c0,r9	! 9c7c  ; =-25476 (0x9c7c)
080633ce: 0b 08      .word 0x080b
080633d0: 30 61      mov.b	@r3,r1
080633d2: 04 08      mov.b	r0,@(r0,r8)
080633d4: 90 7d      add	#-112,r13
080633d6: 04 08      mov.b	r0,@(r0,r8)
080633d8: 30 9c      mov.w	0x806343c,r12	! 6483  ; =25731 (0x6483)
080633da: 0a 08      sts	mach,r8
080633dc: bc 9b      mov.w	0x8063558,r11	! d621  ; =-10719 (0xd621)
080633de: 0a 08      sts	mach,r8
080633e0: fc 7d      add	#-4,r13
080633e2: 04 08      mov.b	r0,@(r0,r8)
080633e4: 24 7d      add	#36,r13
080633e6: 04 08      mov.b	r0,@(r0,r8)
080633e8: 48 9c      mov.w	0x806347c,r12	! 7f04  ; =32516 (0x7f04)
080633ea: 0a 08      sts	mach,r8
080633ec: 86 2f      mov.l	r8,@-r15
080633ee: 73 60      mov	r7,r0
080633f0: 96 2f      mov.l	r9,@-r15
080633f2: 01 88      cmp/eq	#1,r0
080633f4: 22 4f      sts.l	pr,@-r15
080633f6: 43 69      mov	r4,r9
080633f8: fc 7f      add	#-4,r15
080633fa: 40 8f      bf.s	0x806347e
080633fc: 63 65      mov	r6,r5
080633fe: 26 d0      mov.l	0x8063498,r0	! 804478c  ; =memcpy
08063400: 00 e3      mov	#0,r3
08063402: 54 64      mov.b	@r5+,r4
08063404: 02 e6      mov	#2,r6
08063406: 31 2f      mov.w	r3,@r15
08063408: 4c 68      extu.b	r4,r8
0806340a: 0b 40      jsr	@r0  => CALL memcpy
0806340c: f3 64      mov	r15,r4
0806340e: 23 d2      mov.l	0x806349c,r2	! 80b9978  ; =0x80b9978
08063410: 22 60      mov.l	@r2,r0
08063412: 08 20      tst	r0,r0
08063414: 25 89      bt	0x8063462
08063416: 22 d0      mov.l	0x80634a0,r0	! 8046130  ; =0x8046130
08063418: 0b 40      jsr	@r0  => CALL 0x8046130
0806341a: fc 7f      add	#-4,r15
0806341c: 82 2f      mov.l	r8,@r15
0806341e: 03 65      mov	r0,r5
08063420: 20 d1      mov.l	0x80634a4,r1	! 8047d90  ; =0x8047d90
08063422: 04 e0      mov	#4,r0
08063424: fd 02      mov.w	@(r0,r15),r2
08063426: 20 d4      mov.l	0x80634a8,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063428: 20 d6      mov.l	0x80634ac,r6	! 80a9be8  ; 'Tempr'
0806342a: 0b 41      jsr	@r1  => CALL 0x8047d90
0806342c: 2d 67      extu.w	r2,r7
0806342e: 04 7f      add	#4,r15
08063430: 30 94      mov.w	0x8063494,r4	! 190  ; =400 (0x190)
08063432: 93 68      mov	r9,r8
08063434: 1e d0      mov.l	0x80634b0,r0	! 804a970  ; =0x804a970
08063436: b0 e5      mov	#-80,r5
08063438: 4c 38      add	r4,r8
0806343a: 0b 40      jsr	@r0  => CALL 0x804a970
0806343c: 83 64      mov	r8,r4
0806343e: 92 63      mov.l	@r9,r3
08063440: 1c d5      mov.l	0x80634b4,r5	! 204a6  ; =0x204a6
08063442: 7c 73      add	#124,r3
08063444: 31 50      mov.l	@(4,r3),r0
08063446: 0b 40      jsr	@r0  => CALL 0x804a970
08063448: 93 64      mov	r9,r4
0806344a: 02 66      mov.l	@r0,r6
0806344c: 03 64      mov	r0,r4
0806344e: 83 65      mov	r8,r5
08063450: 65 59      mov.l	@(20,r6),r9
08063452: 0b 49      jsr	@r9  => CALL memcpy
08063454: ff e6      mov	#-1,r6
08063456: 00 e0      mov	#0,r0
08063458: 04 7f      add	#4,r15
0806345a: 26 4f      lds.l	@r15+,pr
0806345c: f6 69      mov.l	@r15+,r9
0806345e: 0b 00      rts
08063460: f6 68      mov.l	@r15+,r8
08063462: 0f d0      mov.l	0x80634a0,r0	! 8046130  ; =0x8046130
08063464: 0b 40      jsr	@r0  => CALL 0x8046130
08063466: fc 7f      add	#-4,r15
08063468: 82 2f      mov.l	r8,@r15
0806346a: 03 65      mov	r0,r5
0806346c: 12 d8      mov.l	0x80634b8,r8	! 8047dfc  ; =0x8047dfc
0806346e: 04 e0      mov	#4,r0
08063470: fd 07      mov.w	@(r0,r15),r7
08063472: 0d d4      mov.l	0x80634a8,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063474: 0d d6      mov.l	0x80634ac,r6	! 80a9be8  ; 'Tempr'
08063476: 0b 48      jsr	@r8  => CALL 0x8047dfc
08063478: 7d 67      extu.w	r7,r7
0806347a: d9 af      bra	0x8063430
0806347c: 04 7f      add	#4,r15
0806347e: 0f d1      mov.l	0x80634bc,r1	! 8047d24  ; =0x8047d24
08063480: 73 65      mov	r7,r5
08063482: 0f d4      mov.l	0x80634c0,r4	! 80a9c7c  ; 'CProcessCh5::processOutsideTemp length error %i/%i\n'
08063484: 0b 41      jsr	@r1  => CALL 0x8047d24
08063486: 01 e6      mov	#1,r6
08063488: ff e0      mov	#-1,r0
0806348a: 04 7f      add	#4,r15
0806348c: 26 4f      lds.l	@r15+,pr
0806348e: f6 69      mov.l	@r15+,r9
08063490: 0b 00      rts
08063492: f6 68      mov.l	@r15+,r8
08063494: 90 01      .word 0x0190
08063496: 09 00      nop
08063498: 8c 47      shad	r8,r7
0806349a: 04 08      mov.b	r0,@(r0,r8)
0806349c: 78 99      mov.w	0x8063590,r9	! 613c  ; =24892 (0x613c)
0806349e: 0b 08      .word 0x080b
080634a0: 30 61      mov.b	@r3,r1
080634a2: 04 08      mov.b	r0,@(r0,r8)
080634a4: 90 7d      add	#-112,r13
080634a6: 04 08      mov.b	r0,@(r0,r8)
080634a8: 30 9c      mov.w	0x806350c,r12	! 6483  ; =25731 (0x6483)
080634aa: 0a 08      sts	mach,r8
080634ac: e8 9b      mov.w	0x8063680,r11	! 4801  ; =18433 (0x4801)
080634ae: 0a 08      sts	mach,r8
080634b0: 70 a9      bra	0x8062794
080634b2: 04 08      mov.b	r0,@(r0,r8)
080634b4: a6 04      mov.l	r10,@(r0,r4)
080634b6: 02 00      stc	sr,r0
080634b8: fc 7d      add	#-4,r13
080634ba: 04 08      mov.b	r0,@(r0,r8)
080634bc: 24 7d      add	#36,r13
080634be: 04 08      mov.b	r0,@(r0,r8)
080634c0: 7c 9c      mov.w	0x80635bc,r12	! 174  ; =372 (0x174)
080634c2: 0a 08      sts	mach,r8
080634c4: 86 2f      mov.l	r8,@-r15
080634c6: 73 60      mov	r7,r0
080634c8: 96 2f      mov.l	r9,@-r15
080634ca: 03 88      cmp/eq	#3,r0
080634cc: a6 2f      mov.l	r10,@-r15
080634ce: 43 6a      mov	r4,r10
080634d0: b6 2f      mov.l	r11,@-r15
080634d2: c6 2f      mov.l	r12,@-r15
080634d4: 63 6c      mov	r6,r12
080634d6: 22 4f      sts.l	pr,@-r15
080634d8: 62 8f      bf.s	0x80635a0
080634da: fc 7f      add	#-4,r15
080634dc: 6e 90      mov.w	0x80635bc,r0	! 174  ; =372 (0x174)
080634de: a3 68      mov	r10,r8
080634e0: 37 d9      mov.l	0x80635c0,r9	! 804a99c  ; =0x804a99c
080634e2: 63 6b      mov	r6,r11
080634e4: 6b 94      mov.w	0x80635be,r4	! 190  ; =400 (0x190)
080634e6: ad 05      mov.w	@(r0,r10),r5
080634e8: 4c 38      add	r4,r8
080634ea: 83 64      mov	r8,r4
080634ec: 0b 49      jsr	@r9  => CALL 0x804a99c
080634ee: 5d 65      extu.w	r5,r5
080634f0: a2 63      mov.l	@r10,r3
080634f2: 34 d5      mov.l	0x80635c4,r5	! 20367  ; =0x20367
080634f4: 7c 73      add	#124,r3
080634f6: 31 50      mov.l	@(4,r3),r0
080634f8: 0b 40      jsr	@r0  => CALL 0x8046130
080634fa: a3 64      mov	r10,r4
080634fc: 02 61      mov.l	@r0,r1
080634fe: 03 62      mov	r0,r2
08063500: 83 65      mov	r8,r5
08063502: 23 64      mov	r2,r4
08063504: 15 50      mov.l	@(20,r1),r0
08063506: 0b 40      jsr	@r0  => CALL 0x8046130
08063508: ff e6      mov	#-1,r6
0806350a: c1 67      mov.w	@r12,r7
0806350c: 83 64      mov	r8,r4
0806350e: 0b 49      jsr	@r9  => CALL 0x804a99c
08063510: 7d 65      extu.w	r7,r5
08063512: a2 66      mov.l	@r10,r6
08063514: 2c d5      mov.l	0x80635c8,r5	! 20366  ; =0x20366
08063516: 7c 76      add	#124,r6
08063518: 61 50      mov.l	@(4,r6),r0
0806351a: 0b 40      jsr	@r0  => CALL 0x8046130
0806351c: a3 64      mov	r10,r4
0806351e: 02 64      mov.l	@r0,r4
08063520: 83 65      mov	r8,r5
08063522: ff e6      mov	#-1,r6
08063524: 29 d8      mov.l	0x80635cc,r8	! 804478c  ; =memcpy
08063526: 45 59      mov.l	@(20,r4),r9
08063528: 0b 49      jsr	@r9  => CALL 0x804a99c
0806352a: 03 64      mov	r0,r4
0806352c: 00 e3      mov	#0,r3
0806352e: f3 64      mov	r15,r4
08063530: 31 2f      mov.w	r3,@r15
08063532: c3 65      mov	r12,r5
08063534: 02 e6      mov	#2,r6
08063536: 0b 48      jsr	@r8  => CALL memcpy
08063538: 03 75      add	#3,r5
0806353a: 25 d2      mov.l	0x80635d0,r2	! 80b9978  ; =0x80b9978
0806353c: 22 60      mov.l	@r2,r0
0806353e: 08 20      tst	r0,r0
08063540: 1a 8b      bf	0x8063578
08063542: 24 da      mov.l	0x80635d4,r10	! 8046130  ; =0x8046130
08063544: 0b 4a      jsr	@r10  => CALL 0x8046130
08063546: f8 7f      add	#-8,r15
08063548: b5 69      mov.w	@r11+,r9
0806354a: 03 65      mov	r0,r5
0806354c: 22 da      mov.l	0x80635d8,r10	! 8047dfc  ; =0x8047dfc
0806354e: 08 e0      mov	#8,r0
08063550: 9d 66      extu.w	r9,r6
08063552: 22 d4      mov.l	0x80635dc,r4	! 80a9cb0  ; '[%010lu]!%s %04X %04X %02X\n'
08063554: 62 2f      mov.l	r6,@r15
08063556: b0 68      mov.b	@r11,r8
08063558: 21 d6      mov.l	0x80635e0,r6	! 80a9c00  ; 'StWhe'
0806355a: 8c 6c      extu.b	r8,r12
0806355c: c1 1f      mov.l	r12,@(4,r15)
0806355e: fd 0b      mov.w	@(r0,r15),r11
08063560: 0b 4a      jsr	@r10  => CALL 0x8047dfc
08063562: bd 67      extu.w	r11,r7
08063564: 08 7f      add	#8,r15
08063566: 00 e0      mov	#0,r0
08063568: 04 7f      add	#4,r15
0806356a: 26 4f      lds.l	@r15+,pr
0806356c: f6 6c      mov.l	@r15+,r12
0806356e: f6 6b      mov.l	@r15+,r11
08063570: f6 6a      mov.l	@r15+,r10
08063572: f6 69      mov.l	@r15+,r9
08063574: 0b 00      rts
08063576: f6 68      mov.l	@r15+,r8
08063578: 16 db      mov.l	0x80635d4,r11	! 8046130  ; =0x8046130
0806357a: 0b 4b      jsr	@r11  => CALL 0x8046130
0806357c: f8 7f      add	#-8,r15
0806357e: c5 64      mov.w	@r12+,r4
08063580: 18 d2      mov.l	0x80635e4,r2	! 8047d90  ; =0x8047d90
08063582: 4d 65      extu.w	r4,r5
08063584: 16 d6      mov.l	0x80635e0,r6	! 80a9c00  ; 'StWhe'
08063586: 52 2f      mov.l	r5,@r15
08063588: 03 65      mov	r0,r5
0806358a: c0 63      mov.b	@r12,r3
0806358c: 08 e0      mov	#8,r0
0806358e: 13 d4      mov.l	0x80635dc,r4	! 80a9cb0  ; '[%010lu]!%s %04X %04X %02X\n'
08063590: 3c 61      extu.b	r3,r1
08063592: 11 1f      mov.l	r1,@(4,r15)
08063594: fd 07      mov.w	@(r0,r15),r7
08063596: 0b 42      jsr	@r2  => CALL 0x8047d90
08063598: 7d 67      extu.w	r7,r7
0806359a: 08 7f      add	#8,r15
0806359c: e4 af      bra	0x8063568
0806359e: 00 e0      mov	#0,r0
080635a0: 11 d1      mov.l	0x80635e8,r1	! 8047d24  ; =0x8047d24
080635a2: 73 65      mov	r7,r5
080635a4: 11 d4      mov.l	0x80635ec,r4	! 80a9ccc  ; 'CProcessCh5::processSTR_ANGLE length error data/length received %i/%i\n'
080635a6: 0b 41      jsr	@r1  => CALL 0x8047d24
080635a8: 03 e6      mov	#3,r6
080635aa: ff e0      mov	#-1,r0
080635ac: 04 7f      add	#4,r15
080635ae: 26 4f      lds.l	@r15+,pr
080635b0: f6 6c      mov.l	@r15+,r12
080635b2: f6 6b      mov.l	@r15+,r11
080635b4: f6 6a      mov.l	@r15+,r10
080635b6: f6 69      mov.l	@r15+,r9
080635b8: 0b 00      rts
080635ba: f6 68      mov.l	@r15+,r8
080635bc: 74 01      mov.b	r7,@(r0,r1)
080635be: 90 01      .word 0x0190
080635c0: 9c a9      bra	0x80628fc
080635c2: 04 08      mov.b	r0,@(r0,r8)
080635c4: 67 03      mul.l	r6,r3
080635c6: 02 00      stc	sr,r0
080635c8: 66 03      mov.l	r6,@(r0,r3)
080635ca: 02 00      stc	sr,r0
080635cc: 8c 47      shad	r8,r7
080635ce: 04 08      mov.b	r0,@(r0,r8)
080635d0: 78 99      mov.w	0x80636c4,r9	! 5025  ; =20517 (0x5025)
080635d2: 0b 08      .word 0x080b
080635d4: 30 61      mov.b	@r3,r1
080635d6: 04 08      mov.b	r0,@(r0,r8)
080635d8: fc 7d      add	#-4,r13
080635da: 04 08      mov.b	r0,@(r0,r8)
080635dc: b0 9c      mov.w	0x8063740,r12	! 7704  ; =30468 (0x7704)
080635de: 0a 08      sts	mach,r8
080635e0: 00 9c      mov.w	0x80635e4,r12	! 7d90  ; =32144 (0x7d90)
080635e2: 0a 08      sts	mach,r8
080635e4: 90 7d      add	#-112,r13
080635e6: 04 08      mov.b	r0,@(r0,r8)
080635e8: 24 7d      add	#36,r13
080635ea: 04 08      mov.b	r0,@(r0,r8)
080635ec: cc 9c      mov.w	0x8063788,r12	! db0c  ; =-9460 (0xdb0c)
080635ee: 0a 08      sts	mach,r8
080635f0: 86 2f      mov.l	r8,@-r15
080635f2: 34 e0      mov	#52,r0
080635f4: 96 2f      mov.l	r9,@-r15
080635f6: 07 e2      mov	#7,r2
080635f8: a6 2f      mov.l	r10,@-r15
080635fa: 73 65      mov	r7,r5
080635fc: b6 2f      mov.l	r11,@-r15
080635fe: 43 6b      mov	r4,r11
08063600: c6 2f      mov.l	r12,@-r15
08063602: d6 2f      mov.l	r13,@-r15
08063604: e6 2f      mov.l	r14,@-r15
08063606: 22 4f      sts.l	pr,@-r15
08063608: ec 7f      add	#-20,r15
0806360a: fc 03      mov.b	@(r0,r15),r3
0806360c: 73 60      mov	r7,r0
0806360e: ff 70      add	#-1,r0
08063610: 64 1f      mov.l	r6,@(16,r15)
08063612: 0d 61      extu.w	r0,r1
08063614: 26 31      cmp/hi	r2,r1
08063616: 02 8f      bf.s	0x806361e
08063618: 3c 6c      extu.b	r3,r12
0806361a: 2d a1      bra	0x8063878
0806361c: 7c 74      add	#124,r4
0806361e: 00 e9      mov	#0,r9
08063620: f3 6e      mov	r15,r14
08063622: 91 2f      mov.w	r9,@r15
08063624: 02 7e      add	#2,r14
08063626: f4 5a      mov.l	@(16,r15),r10
08063628: 00 e6      mov	#0,r6
0806362a: 91 2e      mov.w	r9,@r14
0806362c: 00 e5      mov	#0,r5
0806362e: bb 90      mov.w	0x80637a8,r0	! 174  ; =372 (0x174)
08063630: b3 68      mov	r11,r8
08063632: 62 1f      mov.l	r6,@(8,r15)
08063634: 51 1f      mov.l	r5,@(4,r15)
08063636: b8 94      mov.w	0x80637aa,r4	! 190  ; =400 (0x190)
08063638: 5d dd      mov.l	0x80637b0,r13	! 804a99c  ; =0x804a99c
0806363a: bd 03      mov.w	@(r0,r11),r3
0806363c: 4c 38      add	r4,r8
0806363e: 83 64      mov	r8,r4
08063640: 0b 4d      jsr	@r13  => CALL 0x804a99c
08063642: 3d 65      extu.w	r3,r5
08063644: b2 61      mov.l	@r11,r1
08063646: 5b d5      mov.l	0x80637b4,r5	! 200d9  ; =0x200d9
08063648: 7c 71      add	#124,r1
0806364a: 5b dd      mov.l	0x80637b8,r13	! 804478c  ; =memcpy
0806364c: 11 50      mov.l	@(4,r1),r0
0806364e: 0b 40      jsr	@r0  => CALL 0x8046130
08063650: b3 64      mov	r11,r4
08063652: 02 62      mov.l	@r0,r2
08063654: 83 65      mov	r8,r5
08063656: 03 64      mov	r0,r4
08063658: ff e6      mov	#-1,r6
0806365a: 25 5e      mov.l	@(20,r2),r14
0806365c: c3 68      mov	r12,r8
0806365e: 0b 4e      jsr	@r14
08063660: b3 6c      mov	r11,r12
08063662: a2 95      mov.w	0x80637aa,r5	! 190  ; =400 (0x190)
08063664: f3 6e      mov	r15,r14
08063666: 04 7e      add	#4,r14
08063668: 0e a0      bra	0x8063688
0806366a: 5c 3c      add	r5,r12
0806366c: 1c 31      add	r1,r1
0806366e: a3 65      mov	r10,r5
08063670: e3 64      mov	r14,r4
08063672: 02 e6      mov	#2,r6
08063674: 0b 4d      jsr	@r13  => CALL memcpy
08063676: 1c 34      add	r1,r4
08063678: 93 63      mov	r9,r3
0806367a: 01 73      add	#1,r3
0806367c: 3c 69      extu.b	r3,r9
0806367e: 03 e2      mov	#3,r2
08063680: 01 48      shlr	r8
08063682: 26 39      cmp/hi	r2,r9
08063684: 2f 8d      bt.s	0x80636e6
08063686: 02 7a      add	#2,r10
08063688: 83 60      mov	r8,r0
0806368a: 01 c9      and	#1,r0
0806368c: 08 20      tst	r0,r0
0806368e: ed 8d      bt.s	0x806366c
08063690: 93 61      mov	r9,r1
08063692: a3 65      mov	r10,r5
08063694: 02 e6      mov	#2,r6
08063696: f3 64      mov	r15,r4
08063698: 0b 4d      jsr	@r13  => CALL memcpy
0806369a: 01 48      shlr	r8
0806369c: 44 d7      mov.l	0x80637b0,r7	! 804a99c  ; =0x804a99c
0806369e: c3 64      mov	r12,r4
080636a0: f1 65      mov.w	@r15,r5
080636a2: 0b 47      jsr	@r7  => CALL 0x804a99c
080636a4: 5d 65      extu.w	r5,r5
080636a6: b2 64      mov.l	@r11,r4
080636a8: 93 66      mov	r9,r6
080636aa: 7f 91      mov.w	0x80637ac,r1	! ac  ; =172 (0xac)
080636ac: 08 46      shll2	r6
080636ae: 7c 74      add	#124,r4
080636b0: 41 53      mov.l	@(4,r4),r3
080636b2: bc 36      add	r11,r6
080636b4: 63 60      mov	r6,r0
080636b6: b3 64      mov	r11,r4
080636b8: 0b 43      jsr	@r3  => CALL 0x8047d90
080636ba: 1e 05      mov.l	@(r0,r1),r5
080636bc: 02 62      mov.l	@r0,r2
080636be: 03 67      mov	r0,r7
080636c0: c3 65      mov	r12,r5
080636c2: 73 64      mov	r7,r4
080636c4: 25 50      mov.l	@(20,r2),r0
080636c6: 0b 40      jsr	@r0  => CALL 0x8046130
080636c8: ff e6      mov	#-1,r6
080636ca: 93 61      mov	r9,r1
080636cc: 1c 31      add	r1,r1
080636ce: a3 65      mov	r10,r5
080636d0: e3 64      mov	r14,r4
080636d2: 02 e6      mov	#2,r6
080636d4: 0b 4d      jsr	@r13  => CALL memcpy
080636d6: 1c 34      add	r1,r4
080636d8: 93 63      mov	r9,r3
080636da: 01 73      add	#1,r3
080636dc: 3c 69      extu.b	r3,r9
080636de: 03 e2      mov	#3,r2
080636e0: 26 39      cmp/hi	r2,r9
080636e2: d1 8f      bf.s	0x8063688
080636e4: 02 7a      add	#2,r10
080636e6: 34 de      mov.l	0x80637b8,r14	! 804478c  ; =memcpy
080636e8: f3 69      mov	r15,r9
080636ea: 02 79      add	#2,r9
080636ec: a3 65      mov	r10,r5
080636ee: 93 64      mov	r9,r4
080636f0: 0b 4e      jsr	@r14  => CALL memcpy
080636f2: 02 e6      mov	#2,r6
080636f4: 31 d4      mov.l	0x80637bc,r4	! 80b99b8  ; =0x80b99b8
080636f6: 00 e0      mov	#0,r0
080636f8: 91 67      mov.w	@r9,r7
080636fa: 41 6a      mov.w	@r4,r10
080636fc: 57 9c      mov.w	0x80637ae,r12	! 13c  ; =316 (0x13c)
080636fe: 7d 66      extu.w	r7,r6
08063700: ad 68      extu.w	r10,r8
08063702: 63 6a      mov	r6,r10
08063704: bc 3c      add	r11,r12
08063706: 02 e6      mov	#2,r6
08063708: cf 55      mov.l	@(60,r12),r5
0806370a: 88 3a      sub	r8,r10
0806370c: cd 52      mov.l	@(52,r12),r2
0806370e: f3 68      mov	r15,r8
08063710: 0c 78      add	#12,r8
08063712: 2b dd      mov.l	0x80637c0,r13	! 80b9978  ; =0x80b9978
08063714: 01 28      mov.w	r0,@r8
08063716: 23 6c      mov	r2,r12
08063718: 58 3c      sub	r5,r12
0806371a: f4 55      mov.l	@(16,r15),r5
0806371c: 83 64      mov	r8,r4
0806371e: 0b 4e      jsr	@r14  => CALL memcpy
08063720: 08 75      add	#8,r5
08063722: d2 69      mov.l	@r13,r9
08063724: 98 29      tst	r9,r9
08063726: 57 8b      bf	0x80637d8
08063728: 26 d0      mov.l	0x80637c4,r0	! 8046130  ; =0x8046130
0806372a: 0b 40      jsr	@r0  => CALL 0x8046130
0806372c: f0 7f      add	#-16,r15
0806372e: f3 67      mov	r15,r7
08063730: 14 77      add	#20,r7
08063732: 71 61      mov.w	@r7,r1
08063734: f3 62      mov	r15,r2
08063736: 81 6d      mov.w	@r8,r13
08063738: 16 72      add	#22,r2
0806373a: 1d 63      extu.w	r1,r3
0806373c: f3 68      mov	r15,r8
0806373e: 32 2f      mov.l	r3,@r15
08063740: 04 77      add	#4,r7
08063742: 21 65      mov.w	@r2,r5
08063744: 1a 78      add	#26,r8
08063746: 20 d3      mov.l	0x80637c8,r3	! 8047dfc  ; =0x8047dfc
08063748: 5d 69      extu.w	r5,r9
0806374a: 03 65      mov	r0,r5
0806374c: 91 1f      mov.l	r9,@(4,r15)
0806374e: 71 64      mov.w	@r7,r4
08063750: dd 67      extu.w	r13,r7
08063752: 4d 66      extu.w	r4,r6
08063754: 1d d4      mov.l	0x80637cc,r4	! 80a9d14  ; '[%010lu]!%s %04X %04X %04X %04X %04X\n'
08063756: 62 1f      mov.l	r6,@(8,r15)
08063758: 81 6e      mov.w	@r8,r14
0806375a: 5a e8      mov	#90,r8
0806375c: 1c d6      mov.l	0x80637d0,r6	! 80a9c10  ; 'RizW4'
0806375e: ed 61      extu.w	r14,r1
08063760: 0b 43      jsr	@r3  => CALL 0x8047dfc
08063762: 13 1f      mov.l	r1,@(12,r15)
08063764: c3 6e      mov	r12,r14
08063766: c4 7e      add	#-60,r14
08063768: 86 3e      cmp/hi	r8,r14
0806376a: 58 8d      bt.s	0x806381e
0806376c: 10 7f      add	#16,r15
0806376e: a3 66      mov	r10,r6
08063770: c4 76      add	#-60,r6
08063772: 86 36      cmp/hi	r8,r6
08063774: 03 8b      bf	0x806377e
08063776: 17 d7      mov.l	0x80637d4,r7	! ffc3  ; =0xffc3
08063778: ac 37      add	r10,r7
0806377a: 86 37      cmp/hi	r8,r7
0806377c: 5f 89      bt	0x806383e
0806377e: 16 96      mov.w	0x80637ae,r6	! 13c  ; =316 (0x13c)
08063780: b3 69      mov	r11,r9
08063782: f3 64      mov	r15,r4
08063784: 02 74      add	#2,r4
08063786: 6c 39      add	r6,r9
08063788: 0c db      mov.l	0x80637bc,r11	! 80b99b8  ; =0x80b99b8
0806378a: 9d 55      mov.l	@(52,r9),r5
0806378c: 00 e0      mov	#0,r0
0806378e: 5f 19      mov.l	r5,@(60,r9)
08063790: 41 6c      mov.w	@r4,r12
08063792: c1 2b      mov.w	r12,@r11
08063794: 14 7f      add	#20,r15
08063796: 26 4f      lds.l	@r15+,pr
08063798: f6 6e      mov.l	@r15+,r14
0806379a: f6 6d      mov.l	@r15+,r13
0806379c: f6 6c      mov.l	@r15+,r12
0806379e: f6 6b      mov.l	@r15+,r11
080637a0: f6 6a      mov.l	@r15+,r10
080637a2: f6 69      mov.l	@r15+,r9
080637a4: 0b 00      rts
080637a6: f6 68      mov.l	@r15+,r8
080637a8: 74 01      mov.b	r7,@(r0,r1)
080637aa: 90 01      .word 0x0190
080637ac: ac 00      mov.b	@(r0,r10),r0
080637ae: 3c 01      mov.b	@(r0,r3),r1
080637b0: 9c a9      bra	0x8062aec
080637b2: 04 08      mov.b	r0,@(r0,r8)
080637b4: d9 00      .word 0x00d9
080637b6: 02 00      stc	sr,r0
080637b8: 8c 47      shad	r8,r7
080637ba: 04 08      mov.b	r0,@(r0,r8)
080637bc: b8 99      mov.w	0x8063930,r9	! 6702  ; =26370 (0x6702)
080637be: 0b 08      .word 0x080b
080637c0: 78 99      mov.w	0x80638b4,r9	! 6bf6  ; =27638 (0x6bf6)
080637c2: 0b 08      .word 0x080b
080637c4: 30 61      mov.b	@r3,r1
080637c6: 04 08      mov.b	r0,@(r0,r8)
080637c8: fc 7d      add	#-4,r13
080637ca: 04 08      mov.b	r0,@(r0,r8)
080637cc: 14 9d      mov.w	0x80637f8,r13	! 623d  ; =25149 (0x623d)
080637ce: 0a 08      sts	mach,r8
080637d0: 10 9c      mov.w	0x80637f4,r12	! 6311  ; =25361 (0x6311)
080637d2: 0a 08      sts	mach,r8
080637d4: c3 ff      fdiv	fr12,fr15
080637d6: 00 00      .word 0x0000
080637d8: 3a d0      mov.l	0x80638c4,r0	! 8046130  ; =0x8046130
080637da: 0b 40      jsr	@r0  => CALL 0x8046130
080637dc: f0 7f      add	#-16,r15
080637de: f3 65      mov	r15,r5
080637e0: 14 75      add	#20,r5
080637e2: 81 6e      mov.w	@r8,r14
080637e4: f3 61      mov	r15,r1
080637e6: 51 68      mov.w	@r5,r8
080637e8: 16 71      add	#22,r1
080637ea: 04 75      add	#4,r5
080637ec: f3 64      mov	r15,r4
080637ee: 8d 6d      extu.w	r8,r13
080637f0: d2 2f      mov.l	r13,@r15
080637f2: 1a 74      add	#26,r4
080637f4: 11 63      mov.w	@r1,r3
080637f6: 34 dd      mov.l	0x80638c8,r13	! 8047d90  ; =0x8047d90
080637f8: 3d 62      extu.w	r3,r2
080637fa: 21 1f      mov.l	r2,@(4,r15)
080637fc: 51 69      mov.w	@r5,r9
080637fe: 03 65      mov	r0,r5
08063800: 9d 67      extu.w	r9,r7
08063802: 72 1f      mov.l	r7,@(8,r15)
08063804: ed 67      extu.w	r14,r7
08063806: 41 66      mov.w	@r4,r6
08063808: 30 d4      mov.l	0x80638cc,r4	! 80a9d14  ; '[%010lu]!%s %04X %04X %04X %04X %04X\n'
0806380a: 6d 68      extu.w	r6,r8
0806380c: 30 d6      mov.l	0x80638d0,r6	! 80a9c10  ; 'RizW4'
0806380e: 83 1f      mov.l	r8,@(12,r15)
08063810: 0b 4d      jsr	@r13  => CALL 0x8047d90
08063812: 5a e8      mov	#90,r8
08063814: c3 6e      mov	r12,r14
08063816: c4 7e      add	#-60,r14
08063818: 86 3e      cmp/hi	r8,r14
0806381a: a8 8f      bf.s	0x806376e
0806381c: 10 7f      add	#16,r15
0806381e: 4e 95      mov.w	0x80638be,r5	! 13c  ; =316 (0x13c)
08063820: fc 7f      add	#-4,r15
08063822: 4d 90      mov.w	0x80638c0,r0	! 174  ; =372 (0x174)
08063824: bc 35      add	r11,r5
08063826: 5f 56      mov.l	@(60,r5),r6
08063828: 5d 57      mov.l	@(52,r5),r7
0806382a: c3 65      mov	r12,r5
0806382c: bd 09      mov.w	@(r0,r11),r9
0806382e: 29 dc      mov.l	0x80638d4,r12	! 8047d24  ; =0x8047d24
08063830: 9d 64      extu.w	r9,r4
08063832: 42 2f      mov.l	r4,@r15
08063834: 28 d4      mov.l	0x80638d8,r4	! 80a9d3c  ; 'RIZ: JITTER OWN CPU [%d] ms, prev/current [%d/%d], mNaviTimestamp [%d]\n'
08063836: 0b 4c      jsr	@r12  => CALL 0x8047d24
08063838: 09 00      nop
0806383a: 98 af      bra	0x806376e
0806383c: 04 7f      add	#4,r15
0806383e: 3f 90      mov.w	0x80638c0,r0	! 174  ; =372 (0x174)
08063840: fc 7f      add	#-4,r15
08063842: 26 de      mov.l	0x80638dc,r14	! 80b99b8  ; =0x80b99b8
08063844: a3 65      mov	r10,r5
08063846: bd 0d      mov.w	@(r0,r11),r13
08063848: f3 68      mov	r15,r8
0806384a: 22 da      mov.l	0x80638d4,r10	! 8047d24  ; =0x8047d24
0806384c: 06 78      add	#6,r8
0806384e: e1 63      mov.w	@r14,r3
08063850: dd 61      extu.w	r13,r1
08063852: 81 62      mov.w	@r8,r2
08063854: b3 69      mov	r11,r9
08063856: 12 2f      mov.l	r1,@r15
08063858: 3d 66      extu.w	r3,r6
0806385a: 21 d4      mov.l	0x80638e0,r4	! 80a9d84  ; 'RIZ: JITTER IOC [%d] ms, prev/current [%d/%d], mNaviTimestamp [%d]\n'
0806385c: 0b 4a      jsr	@r10  => CALL 0x8047d24
0806385e: 2d 67      extu.w	r2,r7
08063860: 2d 96      mov.w	0x80638be,r6	! 13c  ; =316 (0x13c)
08063862: 04 7f      add	#4,r15
08063864: f3 64      mov	r15,r4
08063866: 02 74      add	#2,r4
08063868: 6c 39      add	r6,r9
0806386a: 1c db      mov.l	0x80638dc,r11	! 80b99b8  ; =0x80b99b8
0806386c: 9d 55      mov.l	@(52,r9),r5
0806386e: 00 e0      mov	#0,r0
08063870: 5f 19      mov.l	r5,@(60,r9)
08063872: 41 6c      mov.w	@r4,r12
08063874: 8e af      bra	0x8063794
08063876: c1 2b      mov.w	r12,@r11
08063878: 0a e3      mov	#10,r3
0806387a: 45 56      mov.l	@(20,r4),r6
0806387c: 63 67      mov	r6,r7
0806387e: 01 77      add	#1,r7
08063880: 37 37      cmp/gt	r3,r7
08063882: 0d 8f      bf.s	0x80638a0
08063884: 75 14      mov.l	r7,@(20,r4)
08063886: 17 dc      mov.l	0x80638e4,r12	! 66666667  ; =0x66666667
08063888: 73 69      mov	r7,r9
0806388a: cd 37      dmuls.l	r12,r7
0806388c: 0a 0a      sts	mach,r10
0806388e: 21 4a      shar	r10
08063890: 21 4a      shar	r10
08063892: 00 49      shll	r9
08063894: 9a 39      subc	r9,r9
08063896: 98 3a      sub	r9,r10
08063898: 37 0a      mul.l	r3,r10
0806389a: 1a 08      sts	macl,r8
0806389c: 80 37      cmp/eq	r8,r7
0806389e: 03 8b      bf	0x80638a8
080638a0: 0c dd      mov.l	0x80638d4,r13	! 8047d24  ; =0x8047d24
080638a2: 11 d4      mov.l	0x80638e8,r4	! 80a9dc8  ; 'CProcessCh5::processRIZ length error %u/%i/%ld\n'
080638a4: 0b 4d      jsr	@r13  => CALL 0x8047d24
080638a6: 08 e6      mov	#8,r6
080638a8: ff e0      mov	#-1,r0
080638aa: 14 7f      add	#20,r15
080638ac: 26 4f      lds.l	@r15+,pr
080638ae: f6 6e      mov.l	@r15+,r14
080638b0: f6 6d      mov.l	@r15+,r13
080638b2: f6 6c      mov.l	@r15+,r12
080638b4: f6 6b      mov.l	@r15+,r11
080638b6: f6 6a      mov.l	@r15+,r10
080638b8: f6 69      mov.l	@r15+,r9
080638ba: 0b 00      rts
080638bc: f6 68      mov.l	@r15+,r8
080638be: 3c 01      mov.b	@(r0,r3),r1
080638c0: 74 01      mov.b	r7,@(r0,r1)
080638c2: 09 00      nop
080638c4: 30 61      mov.b	@r3,r1
080638c6: 04 08      mov.b	r0,@(r0,r8)
080638c8: 90 7d      add	#-112,r13
080638ca: 04 08      mov.b	r0,@(r0,r8)
080638cc: 14 9d      mov.w	0x80638f8,r13	! 6b43  ; =27459 (0x6b43)
080638ce: 0a 08      sts	mach,r8
080638d0: 10 9c      mov.w	0x80638f4,r12	! 2fa6  ; =12198 (0x2fa6)
080638d2: 0a 08      sts	mach,r8
080638d4: 24 7d      add	#36,r13
080638d6: 04 08      mov.b	r0,@(r0,r8)
080638d8: 3c 9d      mov.w	0x8063954,r13	! 4e0b  ; =19979 (0x4e0b)
080638da: 0a 08      sts	mach,r8
080638dc: b8 99      mov.w	0x8063a50,r9	! d618  ; =-10728 (0xd618)
080638de: 0b 08      .word 0x080b
080638e0: 84 9d      mov.w	0x80639ec,r13	! 6583  ; =25987 (0x6583)
080638e2: 0a 08      sts	mach,r8
080638e4: 67 66      not	r6,r6
080638e6: 66 66      mov.l	@r6+,r6
080638e8: c8 9d      mov.w	0x8063a7c,r13	! de  ; =222 (0xde)
080638ea: 0a 08      sts	mach,r8
080638ec: 86 2f      mov.l	r8,@-r15
080638ee: 73 60      mov	r7,r0
080638f0: 96 2f      mov.l	r9,@-r15
080638f2: 06 88      cmp/eq	#6,r0
080638f4: a6 2f      mov.l	r10,@-r15
080638f6: b6 2f      mov.l	r11,@-r15
080638f8: 43 6b      mov	r4,r11
080638fa: c6 2f      mov.l	r12,@-r15
080638fc: d6 2f      mov.l	r13,@-r15
080638fe: e6 2f      mov.l	r14,@-r15
08063900: 22 4f      sts.l	pr,@-r15
08063902: dc 7f      add	#-36,r15
08063904: 02 8d      bt.s	0x806390c
08063906: 67 1f      mov.l	r6,@(28,r15)
08063908: 2f a1      bra	0x8063b6a
0806390a: 73 65      mov	r7,r5
0806390c: f7 5d      mov.l	@(28,r15),r13
0806390e: 43 68      mov	r4,r8
08063910: ad 90      mov.w	0x8063a6e,r0	! 174  ; =372 (0x174)
08063912: ad 93      mov.w	0x8063a70,r3	! 190  ; =400 (0x190)
08063914: d8 1f      mov.l	r13,@(32,r15)
08063916: 57 d9      mov.l	0x8063a74,r9	! 804a99c  ; =0x804a99c
08063918: 3c 38      add	r3,r8
0806391a: 4d 02      mov.w	@(r0,r4),r2
0806391c: 83 64      mov	r8,r4
0806391e: 56 dd      mov.l	0x8063a78,r13	! 804aa82  ; =0x804aa82
08063920: 0b 49      jsr	@r9  => CALL 0x804a99c
08063922: 2d 65      extu.w	r2,r5
08063924: b2 61      mov.l	@r11,r1
08063926: 55 d5      mov.l	0x8063a7c,r5	! 200de  ; =0x200de
08063928: 7c 71      add	#124,r1
0806392a: 11 5c      mov.l	@(4,r1),r12
0806392c: 0b 4c      jsr	@r12  => CALL 0x66666667
0806392e: b3 64      mov	r11,r4
08063930: 02 67      mov.l	@r0,r7
08063932: 03 66      mov	r0,r6
08063934: 83 65      mov	r8,r5
08063936: 63 64      mov	r6,r4
08063938: 75 50      mov.l	@(20,r7),r0
0806393a: 51 d8      mov.l	0x8063a80,r8	! 804aa94  ; =0x804aa94
0806393c: 0b 40      jsr	@r0  => CALL 0x8046130
0806393e: ff e6      mov	#-1,r6
08063940: b2 65      mov.l	@r11,r5
08063942: 7c 75      add	#124,r5
08063944: 51 5a      mov.l	@(4,r5),r10
08063946: 4f d5      mov.l	0x8063a84,r5	! 200dc  ; =0x200dc
08063948: 0b 4a      jsr	@r10  => CALL 0x8047d24
0806394a: b3 64      mov	r11,r4
0806394c: 02 64      mov.l	@r0,r4
0806394e: ff e5      mov	#-1,r5
08063950: 03 6a      mov	r0,r10
08063952: 48 5e      mov.l	@(32,r4),r14
08063954: 0b 4e      jsr	@r14  => CALL 0x80b99b8
08063956: 03 64      mov	r0,r4
08063958: 0b 4d      jsr	@r13  => CALL 0x804aa82
0806395a: 03 64      mov	r0,r4
0806395c: b2 63      mov.l	@r11,r3
0806395e: 03 6e      mov	r0,r14
08063960: 49 d5      mov.l	0x8063a88,r5	! 200dd  ; =0x200dd
08063962: 7c 73      add	#124,r3
08063964: 31 59      mov.l	@(4,r3),r9
08063966: 0b 49      jsr	@r9  => CALL 0x804a99c
08063968: b3 64      mov	r11,r4
0806396a: 02 62      mov.l	@r0,r2
0806396c: 03 64      mov	r0,r4
0806396e: ff e5      mov	#-1,r5
08063970: 28 5c      mov.l	@(32,r2),r12
08063972: 0b 4c      jsr	@r12  => CALL 0x66666667
08063974: 03 69      mov	r0,r9
08063976: 0b 48      jsr	@r8  => CALL 0x804aa94
08063978: 03 64      mov	r0,r4
0806397a: b3 63      mov	r11,r3
0806397c: 7c 73      add	#124,r3
0806397e: 03 6d      mov	r0,r13
08063980: 38 50      mov.l	@(32,r3),r0
08063982: 08 20      tst	r0,r0
08063984: 01 89      bt	0x806398a
08063986: 97 a0      bra	0x8063ab8
08063988: f8 58      mov.l	@(32,r15),r8
0806398a: 01 ea      mov	#1,r10
0806398c: a8 13      mov.l	r10,@(32,r3)
0806398e: f8 5c      mov.l	@(32,r15),r12
08063990: b3 66      mov	r11,r6
08063992: 7c 76      add	#124,r6
08063994: 6c 97      mov.w	0x8063a70,r7	! 190  ; =400 (0x190)
08063996: 04 7c      add	#4,r12
08063998: 36 d0      mov.l	0x8063a74,r0	! 804a99c  ; =0x804a99c
0806399a: c1 63      mov.w	@r12,r3
0806399c: b3 68      mov	r11,r8
0806399e: 7c 38      add	r7,r8
080639a0: 3d 64      extu.w	r3,r4
080639a2: 4b 16      mov.l	r4,@(44,r6)
080639a4: 83 64      mov	r8,r4
080639a6: f8 55      mov.l	@(32,r15),r5
080639a8: 52 62      mov.l	@r5,r2
080639aa: d3 65      mov	r13,r5
080639ac: 0b 40      jsr	@r0  => CALL 0x804a99c
080639ae: 29 16      mov.l	r2,@(36,r6)
080639b0: 92 61      mov.l	@r9,r1
080639b2: 93 64      mov	r9,r4
080639b4: 83 65      mov	r8,r5
080639b6: 15 5a      mov.l	@(20,r1),r10
080639b8: 0b 4a      jsr	@r10  => CALL 0x8047d24
080639ba: ff e6      mov	#-1,r6
080639bc: 33 d0      mov.l	0x8063a8c,r0	! 804478c  ; =memcpy
080639be: 00 e3      mov	#0,r3
080639c0: f7 55      mov.l	@(28,r15),r5
080639c2: 02 e6      mov	#2,r6
080639c4: 31 2f      mov.w	r3,@r15
080639c6: f3 64      mov	r15,r4
080639c8: 0b 40      jsr	@r0  => CALL memcpy
080639ca: 06 75      add	#6,r5
080639cc: b2 64      mov.l	@r11,r4
080639ce: 30 d5      mov.l	0x8063a90,r5	! 21100  ; =0x21100
080639d0: 7c 74      add	#124,r4
080639d2: 41 58      mov.l	@(4,r4),r8
080639d4: 0b 48      jsr	@r8  => CALL 0x804aa94
080639d6: b3 64      mov	r11,r4
080639d8: 2e d2      mov.l	0x8063a94,r2	! 804c1f8  ; =0x804c1f8
080639da: f3 68      mov	r15,r8
080639dc: f1 65      mov.w	@r15,r5
080639de: 04 78      add	#4,r8
080639e0: 03 69      mov	r0,r9
080639e2: 83 64      mov	r8,r4
080639e4: 02 6a      mov.l	@r0,r10
080639e6: 0b 42      jsr	@r2  => CALL 0x804c1f8
080639e8: 5d 65      extu.w	r5,r5
080639ea: a5 50      mov.l	@(20,r10),r0
080639ec: 83 65      mov	r8,r5
080639ee: 93 64      mov	r9,r4
080639f0: 29 d9      mov.l	0x8063a98,r9	! 80b9978  ; =0x80b9978
080639f2: 0b 40      jsr	@r0  => CALL memcpy
080639f4: ff e6      mov	#-1,r6
080639f6: 29 d6      mov.l	0x8063a9c,r6	! 804a558  ; =0x804a558
080639f8: 83 64      mov	r8,r4
080639fa: 29 d8      mov.l	0x8063aa0,r8	! 806954c  ; =0x806954c
080639fc: 0b 46      jsr	@r6  => CALL 0x804a558
080639fe: 09 00      nop
08063a00: f3 67      mov	r15,r7
08063a02: 18 77      add	#24,r7
08063a04: e5 1f      mov.l	r14,@(20,r15)
08063a06: f8 7f      add	#-8,r15
08063a08: 0b 48      jsr	@r8  => CALL 0x806954c
08063a0a: d1 27      mov.w	r13,@r7
08063a0c: 25 dd      mov.l	0x8063aa4,r13	! 806a424  ; =0x806a424
08063a0e: 03 6e      mov	r0,r14
08063a10: 2f 91      mov.w	0x8063a72,r1	! 170  ; =368 (0x170)
08063a12: b3 60      mov	r11,r0
08063a14: f3 63      mov	r15,r3
08063a16: 08 e2      mov	#8,r2
08063a18: 1c 73      add	#28,r3
08063a1a: 1e 07      mov.l	@(r0,r1),r7
08063a1c: e3 64      mov	r14,r4
08063a1e: 32 2f      mov.l	r3,@r15
08063a20: 21 1f      mov.l	r2,@(4,r15)
08063a22: 02 e5      mov	#2,r5
08063a24: 0b 4d      jsr	@r13  => CALL 0x806a424
08063a26: 01 e6      mov	#1,r6
08063a28: 92 6b      mov.l	@r9,r11
08063a2a: b8 2b      tst	r11,r11
08063a2c: 02 8d      bt.s	0x8063a34
08063a2e: 08 7f      add	#8,r15
08063a30: 7c a0      bra	0x8063b2c
08063a32: 09 00      nop
08063a34: 1c d8      mov.l	0x8063aa8,r8	! 8046130  ; =0x8046130
08063a36: 0b 48      jsr	@r8  => CALL 0x8046130
08063a38: f8 7f      add	#-8,r15
08063a3a: c1 6a      mov.w	@r12,r10
08063a3c: 03 65      mov	r0,r5
08063a3e: fa 5e      mov.l	@(40,r15),r14
08063a40: 08 e0      mov	#8,r0
08063a42: ad 69      extu.w	r10,r9
08063a44: 19 dc      mov.l	0x8063aac,r12	! 8047dfc  ; =0x8047dfc
08063a46: 92 2f      mov.l	r9,@r15
08063a48: e2 6d      mov.l	@r14,r13
08063a4a: 19 d4      mov.l	0x8063ab0,r4	! 80a9df8  ; '[%010lu]!%s %04X %04X %08X\n'
08063a4c: d1 1f      mov.l	r13,@(4,r15)
08063a4e: fd 0b      mov.w	@(r0,r15),r11
08063a50: 18 d6      mov.l	0x8063ab4,r6	! 80a9c20  ; 'IGyro'
08063a52: 0b 4c      jsr	@r12  => CALL 0x8047dfc
08063a54: bd 67      extu.w	r11,r7
08063a56: 08 7f      add	#8,r15
08063a58: 00 e0      mov	#0,r0
08063a5a: 24 7f      add	#36,r15
08063a5c: 26 4f      lds.l	@r15+,pr
08063a5e: f6 6e      mov.l	@r15+,r14
08063a60: f6 6d      mov.l	@r15+,r13
08063a62: f6 6c      mov.l	@r15+,r12
08063a64: f6 6b      mov.l	@r15+,r11
08063a66: f6 6a      mov.l	@r15+,r10
08063a68: f6 69      mov.l	@r15+,r9
08063a6a: 0b 00      rts
08063a6c: f6 68      mov.l	@r15+,r8
08063a6e: 74 01      mov.b	r7,@(r0,r1)
08063a70: 90 01      .word 0x0190
08063a72: 70 01      .word 0x0170
08063a74: 9c a9      bra	0x8062db0
08063a76: 04 08      mov.b	r0,@(r0,r8)
08063a78: 82 aa      bra	0x8062f80
08063a7a: 04 08      mov.b	r0,@(r0,r8)
08063a7c: de 00      mov.l	@(r0,r13),r0
08063a7e: 02 00      stc	sr,r0
08063a80: 94 aa      bra	0x8062fac
08063a82: 04 08      mov.b	r0,@(r0,r8)
08063a84: dc 00      mov.b	@(r0,r13),r0
08063a86: 02 00      stc	sr,r0
08063a88: dd 00      mov.w	@(r0,r13),r0
08063a8a: 02 00      stc	sr,r0
08063a8c: 8c 47      shad	r8,r7
08063a8e: 04 08      mov.b	r0,@(r0,r8)
08063a90: 00 11      mov.l	r0,@(0,r1)
08063a92: 02 00      stc	sr,r0
08063a94: f8 c1      mov.w	r0,@(496,gbr)
08063a96: 04 08      mov.b	r0,@(r0,r8)
08063a98: 78 99      mov.w	0x8063b8c,r9	! 190  ; =400 (0x190)
08063a9a: 0b 08      .word 0x080b
08063a9c: 58 a5      bra	0x8064550
08063a9e: 04 08      mov.b	r0,@(r0,r8)
08063aa0: 4c 95      mov.w	0x8063b3c,r5	! 6503  ; =25859 (0x6503)
08063aa2: 06 08      mov.l	r0,@(r0,r8)
08063aa4: 24 a4      bra	0x80642f0
08063aa6: 06 08      mov.l	r0,@(r0,r8)
08063aa8: 30 61      mov.b	@r3,r1
08063aaa: 04 08      mov.b	r0,@(r0,r8)
08063aac: fc 7d      add	#-4,r13
08063aae: 04 08      mov.b	r0,@(r0,r8)
08063ab0: f8 9d      mov.w	0x8063ca4,r13	! 8b37  ; =-29897 (0x8b37)
08063ab2: 0a 08      sts	mach,r8
08063ab4: 20 9c      mov.w	0x8063af8,r12	! 63b3  ; =25523 (0x63b3)
08063ab6: 0a 08      sts	mach,r8
08063ab8: 3b 55      mov.l	@(44,r3),r5
08063aba: 04 78      add	#4,r8
08063abc: 81 64      mov.w	@r8,r4
08063abe: 58 34      sub	r5,r4
08063ac0: 4d 67      extu.w	r4,r7
08063ac2: 78 27      tst	r7,r7
08063ac4: 23 8d      bt.s	0x8063b0e
08063ac6: f8 52      mov.l	@(32,r15),r2
08063ac8: 5e 90      mov.w	0x8063b88,r0	! 18c  ; =396 (0x18c)
08063aca: bc 00      mov.b	@(r0,r11),r0
08063acc: 39 56      mov.l	@(36,r3),r6
08063ace: 22 61      mov.l	@r2,r1
08063ad0: 01 c9      and	#1,r0
08063ad2: 3a 5c      mov.l	@(40,r3),r12
08063ad4: 08 20      tst	r0,r0
08063ad6: 68 31      sub	r6,r1
08063ad8: 13 66      mov	r1,r6
08063ada: 3b 8f      bf.s	0x8063b54
08063adc: cc 36      add	r12,r6
08063ade: 2c d2      mov.l	0x8063b90,r2	! 8045068  ; =__udivsi3_i4
08063ae0: 73 65      mov	r7,r5
08063ae2: 0b 42      jsr	@r2  => CALL __udivsi3_i4
08063ae4: 63 64      mov	r6,r4
08063ae6: 5a 0c      sts	fpul,r12
08063ae8: e3 65      mov	r14,r5
08063aea: 4e 90      mov.w	0x8063b8a,r0	! 200  ; =512 (0x200)
08063aec: c8 35      sub	r12,r5
08063aee: 0c 35      add	r0,r5
08063af0: 5f 6e      exts.w	r5,r14
08063af2: 27 dc      mov.l	0x8063b90,r12	! 8045068  ; =__udivsi3_i4
08063af4: 63 64      mov	r6,r4
08063af6: 73 65      mov	r7,r5
08063af8: b3 63      mov	r11,r3
08063afa: 0b 4c      jsr	@r12  => CALL __udivsi3_i4
08063afc: 7c 73      add	#124,r3
08063afe: 5a 08      sts	fpul,r8
08063b00: 77 08      mul.l	r7,r8
08063b02: d3 67      mov	r13,r7
08063b04: 01 77      add	#1,r7
08063b06: 7d 6d      extu.w	r7,r13
08063b08: 1a 04      sts	macl,r4
08063b0a: 48 36      sub	r4,r6
08063b0c: 6a 13      mov.l	r6,@(40,r3)
08063b0e: 3d 95      mov.w	0x8063b8c,r5	! 190  ; =400 (0x190)
08063b10: b3 68      mov	r11,r8
08063b12: 20 dc      mov.l	0x8063b94,r12	! 804a970  ; =0x804a970
08063b14: 5c 38      add	r5,r8
08063b16: 83 64      mov	r8,r4
08063b18: 0b 4c      jsr	@r12  => CALL 0x804a970
08063b1a: e3 65      mov	r14,r5
08063b1c: a2 66      mov.l	@r10,r6
08063b1e: a3 64      mov	r10,r4
08063b20: 83 65      mov	r8,r5
08063b22: 65 50      mov.l	@(20,r6),r0
08063b24: 0b 40      jsr	@r0  => CALL memcpy
08063b26: ff e6      mov	#-1,r6
08063b28: 32 af      bra	0x8063990
08063b2a: f8 5c      mov.l	@(32,r15),r12
08063b2c: 1a db      mov.l	0x8063b98,r11	! 8046130  ; =0x8046130
08063b2e: 0b 4b      jsr	@r11  => CALL 0x8046130
08063b30: f8 7f      add	#-8,r15
08063b32: c1 64      mov.w	@r12,r4
08063b34: fa 52      mov.l	@(40,r15),r2
08063b36: 4d 65      extu.w	r4,r5
08063b38: 18 d1      mov.l	0x8063b9c,r1	! 8047d90  ; =0x8047d90
08063b3a: 52 2f      mov.l	r5,@r15
08063b3c: 03 65      mov	r0,r5
08063b3e: 22 66      mov.l	@r2,r6
08063b40: 08 e0      mov	#8,r0
08063b42: 17 d4      mov.l	0x8063ba0,r4	! 80a9df8  ; '[%010lu]!%s %04X %04X %08X\n'
08063b44: 61 1f      mov.l	r6,@(4,r15)
08063b46: fd 07      mov.w	@(r0,r15),r7
08063b48: 16 d6      mov.l	0x8063ba4,r6	! 80a9c20  ; 'IGyro'
08063b4a: 0b 41      jsr	@r1  => CALL 0x8047d90
08063b4c: 7d 67      extu.w	r7,r7
08063b4e: 08 7f      add	#8,r15
08063b50: 83 af      bra	0x8063a5a
08063b52: 00 e0      mov	#0,r0
08063b54: 0e d8      mov.l	0x8063b90,r8	! 8045068  ; =__udivsi3_i4
08063b56: 63 64      mov	r6,r4
08063b58: e3 63      mov	r14,r3
08063b5a: 18 9e      mov.w	0x8063b8e,r14	! fe00  ; =-512 (0xfe00)
08063b5c: 0b 48      jsr	@r8  => CALL __udivsi3_i4
08063b5e: 73 65      mov	r7,r5
08063b60: 5a 04      sts	fpul,r4
08063b62: 4c 33      add	r4,r3
08063b64: ec 33      add	r14,r3
08063b66: c4 af      bra	0x8063af2
08063b68: 3f 6e      exts.w	r3,r14
08063b6a: 0f d1      mov.l	0x8063ba8,r1	! 8047d24  ; =0x8047d24
08063b6c: 0f d4      mov.l	0x8063bac,r4	! 80a9e14  ; 'CProcessCh5::processGYRO length error data/length received %i/%i\n'
08063b6e: 0b 41      jsr	@r1  => CALL 0x8047d24
08063b70: 06 e6      mov	#6,r6
08063b72: ff e0      mov	#-1,r0
08063b74: 24 7f      add	#36,r15
08063b76: 26 4f      lds.l	@r15+,pr
08063b78: f6 6e      mov.l	@r15+,r14
08063b7a: f6 6d      mov.l	@r15+,r13
08063b7c: f6 6c      mov.l	@r15+,r12
08063b7e: f6 6b      mov.l	@r15+,r11
08063b80: f6 6a      mov.l	@r15+,r10
08063b82: f6 69      mov.l	@r15+,r9
08063b84: 0b 00      rts
08063b86: f6 68      mov.l	@r15+,r8
08063b88: 8c 01      mov.b	@(r0,r8),r1
08063b8a: 00 02      .word 0x0200
08063b8c: 90 01      .word 0x0190
08063b8e: 00 fe      fadd	fr0,fr14
08063b90: 68 50      mov.l	@(32,r6),r0
08063b92: 04 08      mov.b	r0,@(r0,r8)
08063b94: 70 a9      bra	0x8062e78
08063b96: 04 08      mov.b	r0,@(r0,r8)
08063b98: 30 61      mov.b	@r3,r1
08063b9a: 04 08      mov.b	r0,@(r0,r8)
08063b9c: 90 7d      add	#-112,r13
08063b9e: 04 08      mov.b	r0,@(r0,r8)
08063ba0: f8 9d      mov.w	0x8063d94,r13	! 6130  ; =24880 (0x6130)
08063ba2: 0a 08      sts	mach,r8
08063ba4: 20 9c      mov.w	0x8063be8,r12	! 7d06  ; =32006 (0x7d06)
08063ba6: 0a 08      sts	mach,r8
08063ba8: 24 7d      add	#36,r13
08063baa: 04 08      mov.b	r0,@(r0,r8)
08063bac: 14 9e      mov.w	0x8063bd8,r14	! 2008  ; =8200 (0x2008)
08063bae: 0a 08      sts	mach,r8
08063bb0: 86 2f      mov.l	r8,@-r15
08063bb2: 73 60      mov	r7,r0
08063bb4: 96 2f      mov.l	r9,@-r15
08063bb6: 08 88      cmp/eq	#8,r0
08063bb8: a6 2f      mov.l	r10,@-r15
08063bba: b6 2f      mov.l	r11,@-r15
08063bbc: 43 6b      mov	r4,r11
08063bbe: c6 2f      mov.l	r12,@-r15
08063bc0: d6 2f      mov.l	r13,@-r15
08063bc2: e6 2f      mov.l	r14,@-r15
08063bc4: 22 4f      sts.l	pr,@-r15
08063bc6: f8 7f      add	#-8,r15
08063bc8: 02 8d      bt.s	0x8063bd0
08063bca: 61 1f      mov.l	r6,@(4,r15)
08063bcc: c0 a0      bra	0x8063d50
08063bce: 73 65      mov	r7,r5
08063bd0: cd 92      mov.w	0x8063d6e,r2	! 17c  ; =380 (0x17c)
08063bd2: 43 67      mov	r4,r7
08063bd4: 2c 37      add	r2,r7
08063bd6: 70 50      mov.l	@(0,r7),r0
08063bd8: 08 20      tst	r0,r0
08063bda: 02 8d      bt.s	0x8063be2
08063bdc: f1 5e      mov.l	@(4,r15),r14
08063bde: 81 a0      bra	0x8063ce4
08063be0: e3 69      mov	r14,r9
08063be2: 01 e3      mov	#1,r3
08063be4: 30 17      mov.l	r3,@(0,r7)
08063be6: e3 6d      mov	r14,r13
08063be8: 06 7d      add	#6,r13
08063bea: d1 66      mov.w	@r13,r6
08063bec: b3 6a      mov	r11,r10
08063bee: bf 90      mov.w	0x8063d70,r0	! 180  ; =384 (0x180)
08063bf0: bd 9c      mov.w	0x8063d6e,r12	! 17c  ; =380 (0x17c)
08063bf2: 65 0b      mov.w	r6,@(r0,r11)
08063bf4: f4 70      add	#-12,r0
08063bf6: cc 3a      add	r12,r10
08063bf8: bb 99      mov.w	0x8063d72,r9	! 190  ; =400 (0x190)
08063bfa: e3 6c      mov	r14,r12
08063bfc: c6 68      mov.l	@r12+,r8
08063bfe: bd 05      mov.w	@(r0,r11),r5
08063c00: 82 1a      mov.l	r8,@(8,r10)
08063c02: b3 68      mov	r11,r8
08063c04: 9c 38      add	r9,r8
08063c06: 5b d9      mov.l	0x8063d74,r9	! 804a99c  ; =0x804a99c
08063c08: 83 64      mov	r8,r4
08063c0a: 0b 49      jsr	@r9  => CALL 0x804a99c
08063c0c: 5d 65      extu.w	r5,r5
08063c0e: b2 64      mov.l	@r11,r4
08063c10: 59 d5      mov.l	0x8063d78,r5	! 200e2  ; =0x200e2
08063c12: 7c 74      add	#124,r4
08063c14: 41 50      mov.l	@(4,r4),r0
08063c16: 0b 40      jsr	@r0  => CALL memcpy
08063c18: b3 64      mov	r11,r4
08063c1a: 02 67      mov.l	@r0,r7
08063c1c: 03 63      mov	r0,r3
08063c1e: ff e6      mov	#-1,r6
08063c20: 33 64      mov	r3,r4
08063c22: 75 50      mov.l	@(20,r7),r0
08063c24: 0b 40      jsr	@r0  => CALL memcpy
08063c26: 83 65      mov	r8,r5
08063c28: 54 d0      mov.l	0x8063d7c,r0	! 804a9c8  ; =0x804a9c8
08063c2a: 83 64      mov	r8,r4
08063c2c: 0b 40      jsr	@r0  => CALL 0x804a9c8
08063c2e: a3 55      mov.l	@(12,r10),r5
08063c30: b2 62      mov.l	@r11,r2
08063c32: 53 d5      mov.l	0x8063d80,r5	! 200df  ; =0x200df
08063c34: 7c 72      add	#124,r2
08063c36: 21 5a      mov.l	@(4,r2),r10
08063c38: 0b 4a      jsr	@r10  => CALL 0x8047d24
08063c3a: b3 64      mov	r11,r4
08063c3c: 02 61      mov.l	@r0,r1
08063c3e: 03 66      mov	r0,r6
08063c40: 83 65      mov	r8,r5
08063c42: 63 64      mov	r6,r4
08063c44: 15 50      mov.l	@(20,r1),r0
08063c46: 0b 40      jsr	@r0  => CALL 0x804a9c8
08063c48: ff e6      mov	#-1,r6
08063c4a: c1 65      mov.w	@r12,r5
08063c4c: 83 64      mov	r8,r4
08063c4e: 0b 49      jsr	@r9  => CALL 0x804a99c
08063c50: 5d 65      extu.w	r5,r5
08063c52: b2 64      mov.l	@r11,r4
08063c54: 4b d5      mov.l	0x8063d84,r5	! 200e0  ; =0x200e0
08063c56: 7c 74      add	#124,r4
08063c58: 41 5a      mov.l	@(4,r4),r10
08063c5a: 0b 4a      jsr	@r10  => CALL 0x8047d24
08063c5c: b3 64      mov	r11,r4
08063c5e: 02 67      mov.l	@r0,r7
08063c60: 03 63      mov	r0,r3
08063c62: ff e6      mov	#-1,r6
08063c64: 33 64      mov	r3,r4
08063c66: 75 50      mov.l	@(20,r7),r0
08063c68: 0b 40      jsr	@r0  => CALL 0x804a9c8
08063c6a: 83 65      mov	r8,r5
08063c6c: d1 62      mov.w	@r13,r2
08063c6e: 83 64      mov	r8,r4
08063c70: 0b 49      jsr	@r9  => CALL 0x804a99c
08063c72: 2d 65      extu.w	r2,r5
08063c74: b2 61      mov.l	@r11,r1
08063c76: b3 64      mov	r11,r4
08063c78: 43 d5      mov.l	0x8063d88,r5	! 200e1  ; =0x200e1
08063c7a: 7c 71      add	#124,r1
08063c7c: 43 db      mov.l	0x8063d8c,r11	! 80b9978  ; =0x80b9978
08063c7e: 11 5a      mov.l	@(4,r1),r10
08063c80: 0b 4a      jsr	@r10  => CALL 0x8047d24
08063c82: 09 00      nop
08063c84: 02 66      mov.l	@r0,r6
08063c86: 83 65      mov	r8,r5
08063c88: 03 64      mov	r0,r4
08063c8a: 41 d8      mov.l	0x8063d90,r8	! 804478c  ; =memcpy
08063c8c: 65 59      mov.l	@(20,r6),r9
08063c8e: 0b 49      jsr	@r9  => CALL 0x804a99c
08063c90: ff e6      mov	#-1,r6
08063c92: f1 55      mov.l	@(4,r15),r5
08063c94: 00 e4      mov	#0,r4
08063c96: 02 e6      mov	#2,r6
08063c98: 41 2f      mov.w	r4,@r15
08063c9a: 08 75      add	#8,r5
08063c9c: 0b 48      jsr	@r8  => CALL memcpy
08063c9e: f3 64      mov	r15,r4
08063ca0: b2 67      mov.l	@r11,r7
08063ca2: 78 27      tst	r7,r7
08063ca4: 37 8b      bf	0x8063d16
08063ca6: 3b d9      mov.l	0x8063d94,r9	! 8046130  ; =0x8046130
08063ca8: 0b 49      jsr	@r9  => CALL 0x8046130
08063caa: f4 7f      add	#-12,r15
08063cac: d1 63      mov.w	@r13,r3
08063cae: 03 65      mov	r0,r5
08063cb0: 0c e0      mov	#12,r0
08063cb2: 39 d4      mov.l	0x8063d98,r4	! 80a9e58  ; '[%010lu]!%s %04X %04X %08X %04X\n'
08063cb4: 3d 6a      extu.w	r3,r10
08063cb6: 39 d6      mov.l	0x8063d9c,r6	! 80a9c18  ; 'EGyro'
08063cb8: a2 2f      mov.l	r10,@r15
08063cba: e2 62      mov.l	@r14,r2
08063cbc: 38 de      mov.l	0x8063da0,r14	! 8047dfc  ; =0x8047dfc
08063cbe: 21 1f      mov.l	r2,@(4,r15)
08063cc0: c1 61      mov.w	@r12,r1
08063cc2: 1d 6b      extu.w	r1,r11
08063cc4: b2 1f      mov.l	r11,@(8,r15)
08063cc6: fd 0d      mov.w	@(r0,r15),r13
08063cc8: 0b 4e      jsr	@r14  => CALL 0x8047dfc
08063cca: dd 67      extu.w	r13,r7
08063ccc: 0c 7f      add	#12,r15
08063cce: 00 e0      mov	#0,r0
08063cd0: 08 7f      add	#8,r15
08063cd2: 26 4f      lds.l	@r15+,pr
08063cd4: f6 6e      mov.l	@r15+,r14
08063cd6: f6 6d      mov.l	@r15+,r13
08063cd8: f6 6c      mov.l	@r15+,r12
08063cda: f6 6b      mov.l	@r15+,r11
08063cdc: f6 6a      mov.l	@r15+,r10
08063cde: f6 69      mov.l	@r15+,r9
08063ce0: 0b 00      rts
08063ce2: f6 68      mov.l	@r15+,r8
08063ce4: 44 90      mov.w	0x8063d70,r0	! 180  ; =384 (0x180)
08063ce6: 06 79      add	#6,r9
08063ce8: 72 56      mov.l	@(8,r7),r6
08063cea: 4d 08      mov.w	@(r0,r4),r8
08063cec: 0d 70      add	#13,r0
08063cee: 91 65      mov.w	@r9,r5
08063cf0: bc 00      mov.b	@(r0,r11),r0
08063cf2: 88 35      sub	r8,r5
08063cf4: e2 64      mov.l	@r14,r4
08063cf6: 5d 63      extu.w	r5,r3
08063cf8: 28 43      shll16	r3
08063cfa: 01 43      shlr	r3
08063cfc: 01 c9      and	#1,r0
08063cfe: 68 34      sub	r6,r4
08063d00: 08 20      tst	r0,r0
08063d02: 43 62      mov	r4,r2
08063d04: 1d 8d      bt.s	0x8063d42
08063d06: 38 32      sub	r3,r2
08063d08: 0a ed      mov	#10,r13
08063d0a: 73 5a      mov.l	@(12,r7),r10
08063d0c: d7 02      mul.l	r13,r2
08063d0e: 1a 0c      sts	macl,r12
08063d10: cc 3a      add	r12,r10
08063d12: 68 af      bra	0x8063be6
08063d14: a3 17      mov.l	r10,@(12,r7)
08063d16: 1f da      mov.l	0x8063d94,r10	! 8046130  ; =0x8046130
08063d18: 22 d8      mov.l	0x8063da4,r8	! 8047d90  ; =0x8047d90
08063d1a: 0b 4a      jsr	@r10  => CALL 0x8046130
08063d1c: f4 7f      add	#-12,r15
08063d1e: d1 6b      mov.w	@r13,r11
08063d20: bd 6d      extu.w	r11,r13
08063d22: d2 2f      mov.l	r13,@r15
08063d24: e2 66      mov.l	@r14,r6
08063d26: 61 1f      mov.l	r6,@(4,r15)
08063d28: c1 65      mov.w	@r12,r5
08063d2a: 1c d6      mov.l	0x8063d9c,r6	! 80a9c18  ; 'EGyro'
08063d2c: 5d 64      extu.w	r5,r4
08063d2e: 03 65      mov	r0,r5
08063d30: 42 1f      mov.l	r4,@(8,r15)
08063d32: 0c e0      mov	#12,r0
08063d34: fd 07      mov.w	@(r0,r15),r7
08063d36: 18 d4      mov.l	0x8063d98,r4	! 80a9e58  ; '[%010lu]!%s %04X %04X %08X %04X\n'
08063d38: 0b 48      jsr	@r8  => CALL 0x8047d90
08063d3a: 7d 67      extu.w	r7,r7
08063d3c: 0c 7f      add	#12,r15
08063d3e: c7 af      bra	0x8063cd0
08063d40: 00 e0      mov	#0,r0
08063d42: 0a e0      mov	#10,r0
08063d44: 73 51      mov.l	@(12,r7),r1
08063d46: 07 02      mul.l	r0,r2
08063d48: 1a 02      sts	macl,r2
08063d4a: 28 31      sub	r2,r1
08063d4c: 4b af      bra	0x8063be6
08063d4e: 13 17      mov.l	r1,@(12,r7)
08063d50: 15 d1      mov.l	0x8063da8,r1	! 8047d24  ; =0x8047d24
08063d52: 16 d4      mov.l	0x8063dac,r4	! 80a9e7c  ; 'CProcessCh5::processExternalGYRO length error data/length received %i/%i\n'
08063d54: 0b 41      jsr	@r1  => CALL 0x8047d24
08063d56: 08 e6      mov	#8,r6
08063d58: ff e0      mov	#-1,r0
08063d5a: 08 7f      add	#8,r15
08063d5c: 26 4f      lds.l	@r15+,pr
08063d5e: f6 6e      mov.l	@r15+,r14
08063d60: f6 6d      mov.l	@r15+,r13
08063d62: f6 6c      mov.l	@r15+,r12
08063d64: f6 6b      mov.l	@r15+,r11
08063d66: f6 6a      mov.l	@r15+,r10
08063d68: f6 69      mov.l	@r15+,r9
08063d6a: 0b 00      rts
08063d6c: f6 68      mov.l	@r15+,r8
08063d6e: 7c 01      mov.b	@(r0,r7),r1
08063d70: 80 01      .word 0x0180
08063d72: 90 01      .word 0x0190
08063d74: 9c a9      bra	0x80630b0
08063d76: 04 08      mov.b	r0,@(r0,r8)
08063d78: e2 00      stc	r6_bank,r0
08063d7a: 02 00      stc	sr,r0
08063d7c: c8 a9      bra	0x8063110
08063d7e: 04 08      mov.b	r0,@(r0,r8)
08063d80: df 00      mac.l	@r13+,@r0+
08063d82: 02 00      stc	sr,r0
08063d84: e0 00      .word 0x00e0
08063d86: 02 00      stc	sr,r0
08063d88: e1 00      .word 0x00e1
08063d8a: 02 00      stc	sr,r0
08063d8c: 78 99      mov.w	0x8063e80,r9	! 7ffc  ; =32764 (0x7ffc)
08063d8e: 0b 08      .word 0x080b
08063d90: 8c 47      shad	r8,r7
08063d92: 04 08      mov.b	r0,@(r0,r8)
08063d94: 30 61      mov.b	@r3,r1
08063d96: 04 08      mov.b	r0,@(r0,r8)
08063d98: 58 9e      mov.w	0x8063e4c,r14	! 9  ; =9 (0x9)
08063d9a: 0a 08      sts	mach,r8
08063d9c: 18 9c      mov.w	0x8063dd0,r12	! 381c  ; =14364 (0x381c)
08063d9e: 0a 08      sts	mach,r8
08063da0: fc 7d      add	#-4,r13
08063da2: 04 08      mov.b	r0,@(r0,r8)
08063da4: 90 7d      add	#-112,r13
08063da6: 04 08      mov.b	r0,@(r0,r8)
08063da8: 24 7d      add	#36,r13
08063daa: 04 08      mov.b	r0,@(r0,r8)
08063dac: 7c 9e      mov.w	0x8063ea8,r14	! e0ff  ; =-7937 (0xe0ff)
08063dae: 0a 08      sts	mach,r8
08063db0: 86 2f      mov.l	r8,@-r15
08063db2: 73 60      mov	r7,r0
08063db4: 96 2f      mov.l	r9,@-r15
08063db6: 0a 88      cmp/eq	#10,r0
08063db8: a6 2f      mov.l	r10,@-r15
08063dba: 43 6a      mov	r4,r10
08063dbc: b6 2f      mov.l	r11,@-r15
08063dbe: 63 6b      mov	r6,r11
08063dc0: 22 4f      sts.l	pr,@-r15
08063dc2: 6b 8f      bf.s	0x8063e9c
08063dc4: f0 7f      add	#-16,r15
08063dc6: 77 90      mov.w	0x8063eb8,r0	! 174  ; =372 (0x174)
08063dc8: 43 68      mov	r4,r8
08063dca: 76 91      mov.w	0x8063eba,r1	! 190  ; =400 (0x190)
08063dcc: 3b d9      mov.l	0x8063ebc,r9	! 804a99c  ; =0x804a99c
08063dce: 4d 07      mov.w	@(r0,r4),r7
08063dd0: 1c 38      add	r1,r8
08063dd2: 83 64      mov	r8,r4
08063dd4: 0b 49      jsr	@r9  => CALL 0x804a99c
08063dd6: 7d 65      extu.w	r7,r5
08063dd8: a2 66      mov.l	@r10,r6
08063dda: 39 d5      mov.l	0x8063ec0,r5	! 200db  ; =0x200db
08063ddc: 7c 76      add	#124,r6
08063dde: 61 50      mov.l	@(4,r6),r0
08063de0: 0b 40      jsr	@r0  => CALL 0x804a9c8
08063de2: a3 64      mov	r10,r4
08063de4: 02 64      mov.l	@r0,r4
08063de6: 83 65      mov	r8,r5
08063de8: ff e6      mov	#-1,r6
08063dea: 36 d8      mov.l	0x8063ec4,r8	! 804478c  ; =memcpy
08063dec: 45 59      mov.l	@(20,r4),r9
08063dee: 0b 49      jsr	@r9  => CALL 0x804a99c
08063df0: 03 64      mov	r0,r4
08063df2: f3 64      mov	r15,r4
08063df4: b3 65      mov	r11,r5
08063df6: 0a e6      mov	#10,r6
08063df8: 0b 48      jsr	@r8  => CALL memcpy
08063dfa: f3 69      mov	r15,r9
08063dfc: 0c 79      add	#12,r9
08063dfe: 00 e3      mov	#0,r3
08063e00: 93 64      mov	r9,r4
08063e02: 31 29      mov.w	r3,@r9
08063e04: b3 65      mov	r11,r5
08063e06: 02 e6      mov	#2,r6
08063e08: 0b 48      jsr	@r8  => CALL memcpy
08063e0a: 0a 75      add	#10,r5
08063e0c: 2e d2      mov.l	0x8063ec8,r2	! 80b9978  ; =0x80b9978
08063e0e: 22 60      mov.l	@r2,r0
08063e10: 08 20      tst	r0,r0
08063e12: 32 89      bt	0x8063e7a
08063e14: 2d db      mov.l	0x8063ecc,r11	! 8046130  ; =0x8046130
08063e16: 0b 4b      jsr	@r11  => CALL 0x8046130
08063e18: fc 7f      add	#-4,r15
08063e1a: f3 61      mov	r15,r1
08063e1c: 0d 71      add	#13,r1
08063e1e: 91 67      mov.w	@r9,r7
08063e20: 03 65      mov	r0,r5
08063e22: 10 66      mov.b	@r1,r6
08063e24: 2a d9      mov.l	0x8063ed0,r9	! 8047d90  ; =0x8047d90
08063e26: 6c 64      extu.b	r6,r4
08063e28: 2a d6      mov.l	0x8063ed4,r6	! 80a9bac  ; 'GearPosition'
08063e2a: 42 2f      mov.l	r4,@r15
08063e2c: 2a d4      mov.l	0x8063ed8,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063e2e: 0b 49      jsr	@r9  => CALL 0x8047d90
08063e30: 7d 67      extu.w	r7,r7
08063e32: 04 7f      add	#4,r15
08063e34: 41 96      mov.w	0x8063eba,r6	! 190  ; =400 (0x190)
08063e36: a3 68      mov	r10,r8
08063e38: f3 64      mov	r15,r4
08063e3a: 28 da      mov.l	0x8063edc,r10	! 804a918  ; =0x804a918
08063e3c: 09 74      add	#9,r4
08063e3e: 28 db      mov.l	0x8063ee0,r11	! 8048288  ; =0x8048288
08063e40: 40 67      mov.b	@r4,r7
08063e42: 6c 38      add	r6,r8
08063e44: 83 64      mov	r8,r4
08063e46: 0b 4a      jsr	@r10  => CALL 0x804a918
08063e48: 7c 65      extu.b	r7,r5
08063e4a: 0b 4b      jsr	@r11  => CALL 0x8048288
08063e4c: 09 00      nop
08063e4e: 02 69      mov.l	@r0,r9
08063e50: 03 65      mov	r0,r5
08063e52: 53 64      mov	r5,r4
08063e54: 23 d5      mov.l	0x8063ee4,r5	! 200da  ; =0x200da
08063e56: 7c 79      add	#124,r9
08063e58: 91 50      mov.l	@(4,r9),r0
08063e5a: 0b 40      jsr	@r0  => CALL 0x804a9c8
08063e5c: 09 00      nop
08063e5e: 02 63      mov.l	@r0,r3
08063e60: 03 64      mov	r0,r4
08063e62: 83 65      mov	r8,r5
08063e64: 35 5a      mov.l	@(20,r3),r10
08063e66: 0b 4a      jsr	@r10  => CALL 0x804a918
08063e68: ff e6      mov	#-1,r6
08063e6a: 00 e0      mov	#0,r0
08063e6c: 10 7f      add	#16,r15
08063e6e: 26 4f      lds.l	@r15+,pr
08063e70: f6 6b      mov.l	@r15+,r11
08063e72: f6 6a      mov.l	@r15+,r10
08063e74: f6 69      mov.l	@r15+,r9
08063e76: 0b 00      rts
08063e78: f6 68      mov.l	@r15+,r8
08063e7a: 14 d0      mov.l	0x8063ecc,r0	! 8046130  ; =0x8046130
08063e7c: 1a db      mov.l	0x8063ee8,r11	! 8047dfc  ; =0x8047dfc
08063e7e: 0b 40      jsr	@r0  => CALL 0x8046130
08063e80: fc 7f      add	#-4,r15
08063e82: f3 65      mov	r15,r5
08063e84: 0d 75      add	#13,r5
08063e86: 50 68      mov.b	@r5,r8
08063e88: 03 65      mov	r0,r5
08063e8a: 91 62      mov.w	@r9,r2
08063e8c: 8c 63      extu.b	r8,r3
08063e8e: 12 d4      mov.l	0x8063ed8,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063e90: 32 2f      mov.l	r3,@r15
08063e92: 10 d6      mov.l	0x8063ed4,r6	! 80a9bac  ; 'GearPosition'
08063e94: 0b 4b      jsr	@r11  => CALL 0x8047dfc
08063e96: 2d 67      extu.w	r2,r7
08063e98: cc af      bra	0x8063e34
08063e9a: 04 7f      add	#4,r15
08063e9c: 13 d1      mov.l	0x8063eec,r1	! 8047d24  ; =0x8047d24
08063e9e: 73 65      mov	r7,r5
08063ea0: 13 d4      mov.l	0x8063ef0,r4	! 80a9ec8  ; 'CProcessCh5::processGearPosition length error-is: %i, should:%i, sizeof:%i\n'
08063ea2: 0a e6      mov	#10,r6
08063ea4: 0b 41      jsr	@r1  => CALL 0x8047d24
08063ea6: 0a e7      mov	#10,r7
08063ea8: ff e0      mov	#-1,r0
08063eaa: 10 7f      add	#16,r15
08063eac: 26 4f      lds.l	@r15+,pr
08063eae: f6 6b      mov.l	@r15+,r11
08063eb0: f6 6a      mov.l	@r15+,r10
08063eb2: f6 69      mov.l	@r15+,r9
08063eb4: 0b 00      rts
08063eb6: f6 68      mov.l	@r15+,r8
08063eb8: 74 01      mov.b	r7,@(r0,r1)
08063eba: 90 01      .word 0x0190
08063ebc: 9c a9      bra	0x80631f8
08063ebe: 04 08      mov.b	r0,@(r0,r8)
08063ec0: db 00      .word 0x00db
08063ec2: 02 00      stc	sr,r0
08063ec4: 8c 47      shad	r8,r7
08063ec6: 04 08      mov.b	r0,@(r0,r8)
08063ec8: 78 99      mov.w	0x8063fbc,r9	! d411  ; =-11247 (0xd411)
08063eca: 0b 08      .word 0x080b
08063ecc: 30 61      mov.b	@r3,r1
08063ece: 04 08      mov.b	r0,@(r0,r8)
08063ed0: 90 7d      add	#-112,r13
08063ed2: 04 08      mov.b	r0,@(r0,r8)
08063ed4: ac 9b      mov.w	0x8064030,r11	! 2fc6  ; =12230 (0x2fc6)
08063ed6: 0a 08      sts	mach,r8
08063ed8: 30 9c      mov.w	0x8063f3c,r12	! e6ff  ; =-6401 (0xe6ff)
08063eda: 0a 08      sts	mach,r8
08063edc: 18 a9      bra	0x8063110
08063ede: 04 08      mov.b	r0,@(r0,r8)
08063ee0: 88 82      .word 0x8288
08063ee2: 04 08      mov.b	r0,@(r0,r8)
08063ee4: da 00      .word 0x00da
08063ee6: 02 00      stc	sr,r0
08063ee8: fc 7d      add	#-4,r13
08063eea: 04 08      mov.b	r0,@(r0,r8)
08063eec: 24 7d      add	#36,r13
08063eee: 04 08      mov.b	r0,@(r0,r8)
08063ef0: c8 9e      mov.w	0x8064084,r14	! 5075  ; =20597 (0x5075)
08063ef2: 0a 08      sts	mach,r8
08063ef4: 86 2f      mov.l	r8,@-r15
08063ef6: 73 60      mov	r7,r0
08063ef8: 96 2f      mov.l	r9,@-r15
08063efa: 01 88      cmp/eq	#1,r0
08063efc: a6 2f      mov.l	r10,@-r15
08063efe: 63 69      mov	r6,r9
08063f00: b6 2f      mov.l	r11,@-r15
08063f02: 43 6b      mov	r4,r11
08063f04: 22 4f      sts.l	pr,@-r15
08063f06: 5f 8f      bf.s	0x8063fc8
08063f08: fc 7f      add	#-4,r15
08063f0a: 6a 90      mov.w	0x8063fe2,r0	! 174  ; =372 (0x174)
08063f0c: 43 68      mov	r4,r8
08063f0e: 69 93      mov.w	0x8063fe4,r3	! 190  ; =400 (0x190)
08063f10: 4d 02      mov.w	@(r0,r4),r2
08063f12: 35 d0      mov.l	0x8063fe8,r0	! 804a99c  ; =0x804a99c
08063f14: 3c 38      add	r3,r8
08063f16: 2d 65      extu.w	r2,r5
08063f18: 34 da      mov.l	0x8063fec,r10	! 8048288  ; =0x8048288
08063f1a: 0b 40      jsr	@r0  => CALL 0x804a99c
08063f1c: 83 64      mov	r8,r4
08063f1e: 0b 4a      jsr	@r10  => CALL 0x8048288
08063f20: 09 00      nop
08063f22: 02 61      mov.l	@r0,r1
08063f24: 03 67      mov	r0,r7
08063f26: 32 d5      mov.l	0x8063ff0,r5	! 20202  ; =0x20202
08063f28: 7c 71      add	#124,r1
08063f2a: 11 50      mov.l	@(4,r1),r0
08063f2c: 0b 40      jsr	@r0  => CALL 0x804a99c
08063f2e: 73 64      mov	r7,r4
08063f30: 02 66      mov.l	@r0,r6
08063f32: 83 65      mov	r8,r5
08063f34: 03 64      mov	r0,r4
08063f36: 2f d8      mov.l	0x8063ff4,r8	! 804478c  ; =memcpy
08063f38: 65 5a      mov.l	@(20,r6),r10
08063f3a: 0b 4a      jsr	@r10  => CALL 0x8048288
08063f3c: ff e6      mov	#-1,r6
08063f3e: 94 64      mov.b	@r9+,r4
08063f40: 00 e3      mov	#0,r3
08063f42: 02 e6      mov	#2,r6
08063f44: 31 2f      mov.w	r3,@r15
08063f46: 4c 6a      extu.b	r4,r10
08063f48: 93 65      mov	r9,r5
08063f4a: 0b 48      jsr	@r8  => CALL memcpy
08063f4c: f3 64      mov	r15,r4
08063f4e: 2a d2      mov.l	0x8063ff8,r2	! 80b9978  ; =0x80b9978
08063f50: 22 60      mov.l	@r2,r0
08063f52: 08 20      tst	r0,r0
08063f54: 2a 89      bt	0x8063fac
08063f56: 29 d8      mov.l	0x8063ffc,r8	! 8046130  ; =0x8046130
08063f58: 0b 48      jsr	@r8  => CALL 0x8046130
08063f5a: fc 7f      add	#-4,r15
08063f5c: a2 2f      mov.l	r10,@r15
08063f5e: 03 65      mov	r0,r5
08063f60: 27 d1      mov.l	0x8064000,r1	! 8047d90  ; =0x8047d90
08063f62: 04 e0      mov	#4,r0
08063f64: fd 07      mov.w	@(r0,r15),r7
08063f66: 27 d4      mov.l	0x8064004,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063f68: 27 d6      mov.l	0x8064008,r6	! 80a9bc8  ; 'RevGear'
08063f6a: 0b 41      jsr	@r1  => CALL 0x8047d90
08063f6c: 7d 67      extu.w	r7,r7
08063f6e: 04 7f      add	#4,r15
08063f70: 38 93      mov.w	0x8063fe4,r3	! 190  ; =400 (0x190)
08063f72: b3 69      mov	r11,r9
08063f74: 25 d8      mov.l	0x806400c,r8	! 804a918  ; =0x804a918
08063f76: a3 65      mov	r10,r5
08063f78: 3c 39      add	r3,r9
08063f7a: 0b 48      jsr	@r8  => CALL 0x804a918
08063f7c: 93 64      mov	r9,r4
08063f7e: 1b d0      mov.l	0x8063fec,r0	! 8048288  ; =0x8048288
08063f80: 0b 40      jsr	@r0  => CALL 0x8048288
08063f82: 09 00      nop
08063f84: 02 62      mov.l	@r0,r2
08063f86: 22 d5      mov.l	0x8064010,r5	! 200da  ; =0x200da
08063f88: 7c 72      add	#124,r2
08063f8a: 21 5a      mov.l	@(4,r2),r10
08063f8c: 0b 4a      jsr	@r10  => CALL 0x8048288
08063f8e: 03 64      mov	r0,r4
08063f90: 02 64      mov.l	@r0,r4
08063f92: 93 65      mov	r9,r5
08063f94: ff e6      mov	#-1,r6
08063f96: 45 5b      mov.l	@(20,r4),r11
08063f98: 0b 4b      jsr	@r11  => CALL 0x8047dfc
08063f9a: 03 64      mov	r0,r4
08063f9c: 00 e0      mov	#0,r0
08063f9e: 04 7f      add	#4,r15
08063fa0: 26 4f      lds.l	@r15+,pr
08063fa2: f6 6b      mov.l	@r15+,r11
08063fa4: f6 6a      mov.l	@r15+,r10
08063fa6: f6 69      mov.l	@r15+,r9
08063fa8: 0b 00      rts
08063faa: f6 68      mov.l	@r15+,r8
08063fac: 13 d9      mov.l	0x8063ffc,r9	! 8046130  ; =0x8046130
08063fae: 0b 49      jsr	@r9  => CALL 0x8046130
08063fb0: fc 7f      add	#-4,r15
08063fb2: a2 2f      mov.l	r10,@r15
08063fb4: 03 65      mov	r0,r5
08063fb6: 17 d9      mov.l	0x8064014,r9	! 8047dfc  ; =0x8047dfc
08063fb8: 04 e0      mov	#4,r0
08063fba: fd 08      mov.w	@(r0,r15),r8
08063fbc: 11 d4      mov.l	0x8064004,r4	! 80a9c30  ; '[%010lu]!%s %04X %02X\n'
08063fbe: 12 d6      mov.l	0x8064008,r6	! 80a9bc8  ; 'RevGear'
08063fc0: 0b 49      jsr	@r9  => CALL 0x8047dfc
08063fc2: 8d 67      extu.w	r8,r7
08063fc4: d4 af      bra	0x8063f70
08063fc6: 04 7f      add	#4,r15
08063fc8: 13 d1      mov.l	0x8064018,r1	! 8047d24  ; =0x8047d24
08063fca: 73 65      mov	r7,r5
08063fcc: 13 d4      mov.l	0x806401c,r4	! 80a9f14  ; 'CProcessCh5::processRevGear length error %i/%i\n'
08063fce: 0b 41      jsr	@r1  => CALL 0x8047d24
08063fd0: 01 e6      mov	#1,r6
08063fd2: ff e0      mov	#-1,r0
08063fd4: 04 7f      add	#4,r15
08063fd6: 26 4f      lds.l	@r15+,pr
08063fd8: f6 6b      mov.l	@r15+,r11
08063fda: f6 6a      mov.l	@r15+,r10
08063fdc: f6 69      mov.l	@r15+,r9
08063fde: 0b 00      rts
08063fe0: f6 68      mov.l	@r15+,r8
08063fe2: 74 01      mov.b	r7,@(r0,r1)
08063fe4: 90 01      .word 0x0190
08063fe6: 09 00      nop
08063fe8: 9c a9      bra	0x8063324
08063fea: 04 08      mov.b	r0,@(r0,r8)
08063fec: 88 82      .word 0x8288
08063fee: 04 08      mov.b	r0,@(r0,r8)
08063ff0: 02 02      stc	sr,r2
08063ff2: 02 00      stc	sr,r0
08063ff4: 8c 47      shad	r8,r7
08063ff6: 04 08      mov.b	r0,@(r0,r8)
08063ff8: 78 99      mov.w	0x80640ec,r9	! 64f3  ; =25843 (0x64f3)
08063ffa: 0b 08      .word 0x080b
08063ffc: 30 61      mov.b	@r3,r1
08063ffe: 04 08      mov.b	r0,@(r0,r8)
08064000: 90 7d      add	#-112,r13
08064002: 04 08      mov.b	r0,@(r0,r8)
08064004: 30 9c      mov.w	0x8064068,r12	! 40cc  ; =16588 (0x40cc)
08064006: 0a 08      sts	mach,r8
08064008: c8 9b      mov.w	0x806419c,r11	! 7dfc  ; =32252 (0x7dfc)
0806400a: 0a 08      sts	mach,r8
0806400c: 18 a9      bra	0x8063240
0806400e: 04 08      mov.b	r0,@(r0,r8)
08064010: da 00      .word 0x00da
08064012: 02 00      stc	sr,r0
08064014: fc 7d      add	#-4,r13
08064016: 04 08      mov.b	r0,@(r0,r8)
08064018: 24 7d      add	#36,r13
0806401a: 04 08      mov.b	r0,@(r0,r8)
0806401c: 14 9f      mov.w	0x8064048,r15	! 60dc  ; =24796 (0x60dc)
0806401e: 0a 08      sts	mach,r8
08064020: 86 2f      mov.l	r8,@-r15
08064022: 73 60      mov	r7,r0
08064024: 96 2f      mov.l	r9,@-r15
08064026: 01 88      cmp/eq	#1,r0
08064028: a6 2f      mov.l	r10,@-r15
0806402a: 43 6a      mov	r4,r10
0806402c: b6 2f      mov.l	r11,@-r15
0806402e: 63 6b      mov	r6,r11
08064030: c6 2f      mov.l	r12,@-r15
08064032: d6 2f      mov.l	r13,@-r15
08064034: e6 2f      mov.l	r14,@-r15
08064036: 22 4f      sts.l	pr,@-r15
08064038: 02 8d      bt.s	0x8064040
0806403a: f8 7f      add	#-8,r15
0806403c: 8e a0      bra	0x806415c
0806403e: 73 65      mov	r7,r5
08064040: b4 6d      mov.b	@r11+,r13
08064042: 30 e8      mov	#48,r8
08064044: 99 99      mov.w	0x806417a,r9	! 190  ; =400 (0x190)
08064046: 0c e2      mov	#12,r2
08064048: dc 60      extu.b	r13,r0
0806404a: 03 ed      mov	#3,r13
0806404c: 09 28      and	r0,r8
0806404e: fa ec      mov	#-6,r12
08064050: 09 48      shlr2	r8
08064052: 09 48      shlr2	r8
08064054: 81 1f      mov.l	r8,@(4,r15)
08064056: 43 68      mov	r4,r8
08064058: 9c 38      add	r9,r8
0806405a: 48 d9      mov.l	0x806417c,r9	! 804a918  ; =0x804a918
0806405c: 09 22      and	r0,r2
0806405e: 83 64      mov	r8,r4
08064060: 09 2d      and	r0,r13
08064062: 23 6e      mov	r2,r14
08064064: c0 c9      and	#192,r0
08064066: d3 65      mov	r13,r5
08064068: cc 40      shad	r12,r0
0806406a: 09 4e      shlr2	r14
0806406c: 0b 49      jsr	@r9  => CALL 0x804a918
0806406e: 0c 6c      extu.b	r0,r12
08064070: a2 61      mov.l	@r10,r1
08064072: 43 d5      mov.l	0x8064180,r5	! 20398  ; =0x20398
08064074: 7c 71      add	#124,r1
08064076: 11 50      mov.l	@(4,r1),r0
08064078: 0b 40      jsr	@r0  => CALL 0x8048288
0806407a: a3 64      mov	r10,r4
0806407c: 02 67      mov.l	@r0,r7
0806407e: 03 66      mov	r0,r6
08064080: 83 65      mov	r8,r5
08064082: 63 64      mov	r6,r4
08064084: 75 50      mov.l	@(20,r7),r0
08064086: 0b 40      jsr	@r0  => CALL 0x8048288
08064088: ff e6      mov	#-1,r6
0806408a: 83 64      mov	r8,r4
0806408c: 0b 49      jsr	@r9  => CALL 0x804a918
0806408e: e3 65      mov	r14,r5
08064090: a2 64      mov.l	@r10,r4
08064092: 3c d5      mov.l	0x8064184,r5	! 20399  ; =0x20399
08064094: 7c 74      add	#124,r4
08064096: 41 50      mov.l	@(4,r4),r0
08064098: 0b 40      jsr	@r0  => CALL 0x8048288
0806409a: a3 64      mov	r10,r4
0806409c: 02 65      mov.l	@r0,r5
0806409e: 03 63      mov	r0,r3
080640a0: ff e6      mov	#-1,r6
080640a2: 33 64      mov	r3,r4
080640a4: 55 50      mov.l	@(20,r5),r0
080640a6: 0b 40      jsr	@r0  => CALL 0x8048288
080640a8: 83 65      mov	r8,r5
080640aa: 83 64      mov	r8,r4
080640ac: 0b 49      jsr	@r9  => CALL 0x804a918
080640ae: f1 55      mov.l	@(4,r15),r5
080640b0: a2 62      mov.l	@r10,r2
080640b2: 35 d5      mov.l	0x8064188,r5	! 2039a  ; =0x2039a
080640b4: 7c 72      add	#124,r2
080640b6: 21 50      mov.l	@(4,r2),r0
080640b8: 0b 40      jsr	@r0  => CALL 0x8048288
080640ba: a3 64      mov	r10,r4
080640bc: 02 61      mov.l	@r0,r1
080640be: 03 67      mov	r0,r7
080640c0: 83 65      mov	r8,r5
080640c2: 73 64      mov	r7,r4
080640c4: 15 50      mov.l	@(20,r1),r0
080640c6: 0b 40      jsr	@r0  => CALL 0x8048288
080640c8: ff e6      mov	#-1,r6
080640ca: 83 64      mov	r8,r4
080640cc: 0b 49      jsr	@r9  => CALL 0x804a918
080640ce: c3 65      mov	r12,r5
080640d0: a2 66      mov.l	@r10,r6
080640d2: 2e d5      mov.l	0x806418c,r5	! 2039b  ; =0x2039b
080640d4: 7c 76      add	#124,r6
080640d6: 61 50      mov.l	@(4,r6),r0
080640d8: 0b 40      jsr	@r0  => CALL 0x8048288
080640da: a3 64      mov	r10,r4
080640dc: 02 64      mov.l	@r0,r4
080640de: 83 65      mov	r8,r5
080640e0: ff e6      mov	#-1,r6
080640e2: 2b d8      mov.l	0x8064190,r8	! 804478c  ; =memcpy
080640e4: 45 59      mov.l	@(20,r4),r9
080640e6: 0b 49      jsr	@r9  => CALL 0x804a918
080640e8: 03 64      mov	r0,r4
080640ea: 00 e3      mov	#0,r3
080640ec: f3 64      mov	r15,r4
080640ee: 31 2f      mov.w	r3,@r15
080640f0: b3 65      mov	r11,r5
080640f2: 0b 48      jsr	@r8  => CALL memcpy
080640f4: 02 e6      mov	#2,r6
080640f6: 27 d2      mov.l	0x8064194,r2	! 80b9978  ; =0x80b9978
080640f8: 22 60      mov.l	@r2,r0
080640fa: 08 20      tst	r0,r0
080640fc: 1b 8b      bf	0x8064136
080640fe: 26 d9      mov.l	0x8064198,r9	! 8046130  ; =0x8046130
08064100: 26 da      mov.l	0x806419c,r10	! 8047dfc  ; =0x8047dfc
08064102: 0b 49      jsr	@r9  => CALL 0x8046130
08064104: f0 7f      add	#-16,r15
08064106: e1 1f      mov.l	r14,@(4,r15)
08064108: 03 65      mov	r0,r5
0806410a: f5 5e      mov.l	@(20,r15),r14
0806410c: 10 e0      mov	#16,r0
0806410e: d2 2f      mov.l	r13,@r15
08064110: e2 1f      mov.l	r14,@(8,r15)
08064112: c3 1f      mov.l	r12,@(12,r15)
08064114: fd 0b      mov.w	@(r0,r15),r11
08064116: 22 d4      mov.l	0x80641a0,r4	! 80a9f44  ; '[%010lu]!%s %04X %02X %02X %02X %02X \n'
08064118: 22 d6      mov.l	0x80641a4,r6	! 80a9bf0  ; 'TrBrk'
0806411a: 0b 4a      jsr	@r10  => CALL 0x8047dfc
0806411c: bd 67      extu.w	r11,r7
0806411e: 10 7f      add	#16,r15
08064120: 00 e0      mov	#0,r0
08064122: 08 7f      add	#8,r15
08064124: 26 4f      lds.l	@r15+,pr
08064126: f6 6e      mov.l	@r15+,r14
08064128: f6 6d      mov.l	@r15+,r13
0806412a: f6 6c      mov.l	@r15+,r12
0806412c: f6 6b      mov.l	@r15+,r11
0806412e: f6 6a      mov.l	@r15+,r10
08064130: f6 69      mov.l	@r15+,r9
08064132: 0b 00      rts
08064134: f6 68      mov.l	@r15+,r8
08064136: 18 d8      mov.l	0x8064198,r8	! 8046130  ; =0x8046130
08064138: 0b 48      jsr	@r8  => CALL 0x8046130
0806413a: f0 7f      add	#-16,r15
0806413c: f5 55      mov.l	@(20,r15),r5
0806413e: d2 2f      mov.l	r13,@r15
08064140: 52 1f      mov.l	r5,@(8,r15)
08064142: e1 1f      mov.l	r14,@(4,r15)
08064144: 03 65      mov	r0,r5
08064146: c3 1f      mov.l	r12,@(12,r15)
08064148: 10 e0      mov	#16,r0
0806414a: 17 d3      mov.l	0x80641a8,r3	! 8047d90  ; =0x8047d90
0806414c: fd 07      mov.w	@(r0,r15),r7
0806414e: 14 d4      mov.l	0x80641a0,r4	! 80a9f44  ; '[%010lu]!%s %04X %02X %02X %02X %02X \n'
08064150: 14 d6      mov.l	0x80641a4,r6	! 80a9bf0  ; 'TrBrk'
08064152: 0b 43      jsr	@r3  => CALL 0x8047d90
08064154: 7d 67      extu.w	r7,r7
08064156: 10 7f      add	#16,r15
08064158: e3 af      bra	0x8064122
0806415a: 00 e0      mov	#0,r0
0806415c: 13 d1      mov.l	0x80641ac,r1	! 8047d24  ; =0x8047d24
0806415e: 14 d4      mov.l	0x80641b0,r4	! 80a9f6c  ; 'CProcessCh5::processTractionBrake length error %i/%i\n'
08064160: 0b 41      jsr	@r1  => CALL 0x8047d24
08064162: 01 e6      mov	#1,r6
08064164: ff e0      mov	#-1,r0
08064166: 08 7f      add	#8,r15
08064168: 26 4f      lds.l	@r15+,pr
0806416a: f6 6e      mov.l	@r15+,r14
0806416c: f6 6d      mov.l	@r15+,r13
0806416e: f6 6c      mov.l	@r15+,r12
08064170: f6 6b      mov.l	@r15+,r11
08064172: f6 6a      mov.l	@r15+,r10
08064174: f6 69      mov.l	@r15+,r9
08064176: 0b 00      rts
08064178: f6 68      mov.l	@r15+,r8
0806417a: 90 01      .word 0x0190
0806417c: 18 a9      bra	0x80633b0
0806417e: 04 08      mov.b	r0,@(r0,r8)
08064180: 98 03      .word 0x0398
08064182: 02 00      stc	sr,r0
08064184: 99 03      .word 0x0399
08064186: 02 00      stc	sr,r0
08064188: 9a 03      .word 0x039a
0806418a: 02 00      stc	sr,r0
0806418c: 9b 03      .word 0x039b
0806418e: 02 00      stc	sr,r0
08064190: 8c 47      shad	r8,r7
08064192: 04 08      mov.b	r0,@(r0,r8)
08064194: 78 99      mov.w	0x8064288,r9	! 420b  ; =16907 (0x420b)
08064196: 0b 08      .word 0x080b
08064198: 30 61      mov.b	@r3,r1
0806419a: 04 08      mov.b	r0,@(r0,r8)
0806419c: fc 7d      add	#-4,r13
0806419e: 04 08      mov.b	r0,@(r0,r8)
080641a0: 44 9f      mov.w	0x806422c,r15	! 6022  ; =24610 (0x6022)
080641a2: 0a 08      sts	mach,r8
080641a4: f0 9b      mov.w	0x8064388,r11  ; =8200 (0x2008)
080641a6: 0a 08      sts	mach,r8
080641a8: 90 7d      add	#-112,r13
080641aa: 04 08      mov.b	r0,@(r0,r8)
080641ac: 24 7d      add	#36,r13
080641ae: 04 08      mov.b	r0,@(r0,r8)
080641b0: 6c 9f      mov.w	0x806428c,r15	! 7f08  ; =32520 (0x7f08)
080641b2: 0a 08      sts	mach,r8
080641b4: 86 2f      mov.l	r8,@-r15
080641b6: 73 60      mov	r7,r0
080641b8: 96 2f      mov.l	r9,@-r15
080641ba: 02 88      cmp/eq	#2,r0
080641bc: a6 2f      mov.l	r10,@-r15
080641be: 43 6a      mov	r4,r10
080641c0: b6 2f      mov.l	r11,@-r15
080641c2: c6 2f      mov.l	r12,@-r15
080641c4: d6 2f      mov.l	r13,@-r15
080641c6: 63 6d      mov	r6,r13
080641c8: 22 4f      sts.l	pr,@-r15
080641ca: 62 8f      bf.s	0x8064292
080641cc: fc 7f      add	#-4,r15
080641ce: 6f 9b      mov.w	0x80642b0,r11	! 190  ; =400 (0x190)
080641d0: 43 68      mov	r4,r8
080641d2: 38 d9      mov.l	0x80642b4,r9	! 804a918  ; =0x804a918
080641d4: bc 38      add	r11,r8
080641d6: 63 6b      mov	r6,r11
080641d8: b4 65      mov.b	@r11+,r5
080641da: 83 64      mov	r8,r4
080641dc: 0b 49      jsr	@r9  => CALL 0x804a918
080641de: 5c 65      extu.b	r5,r5
080641e0: a2 63      mov.l	@r10,r3
080641e2: 35 d5      mov.l	0x80642b8,r5	! 20395  ; =0x20395
080641e4: 7c 73      add	#124,r3
080641e6: 31 50      mov.l	@(4,r3),r0
080641e8: 0b 40      jsr	@r0  => CALL 0x8048288
080641ea: a3 64      mov	r10,r4
080641ec: 02 61      mov.l	@r0,r1
080641ee: 03 62      mov	r0,r2
080641f0: 83 65      mov	r8,r5
080641f2: 23 64      mov	r2,r4
080641f4: 15 50      mov.l	@(20,r1),r0
080641f6: 0b 40      jsr	@r0  => CALL 0x8048288
080641f8: ff e6      mov	#-1,r6
080641fa: b0 67      mov.b	@r11,r7
080641fc: 83 64      mov	r8,r4
080641fe: 0b 49      jsr	@r9  => CALL 0x804a918
08064200: 7c 65      extu.b	r7,r5
08064202: a2 66      mov.l	@r10,r6
08064204: 2d d5      mov.l	0x80642bc,r5	! 20396  ; =0x20396
08064206: 7c 76      add	#124,r6
08064208: 61 50      mov.l	@(4,r6),r0
0806420a: 0b 40      jsr	@r0  => CALL 0x8048288
0806420c: a3 64      mov	r10,r4
0806420e: 02 64      mov.l	@r0,r4
08064210: 83 65      mov	r8,r5
08064212: ff e6      mov	#-1,r6
08064214: 2a d8      mov.l	0x80642c0,r8	! 804478c  ; =memcpy
08064216: 45 59      mov.l	@(20,r4),r9
08064218: 0b 49      jsr	@r9  => CALL 0x804a918
0806421a: 03 64      mov	r0,r4
0806421c: 00 e3      mov	#0,r3
0806421e: f3 64      mov	r15,r4
08064220: 31 2f      mov.w	r3,@r15
08064222: d3 65      mov	r13,r5
08064224: 02 e6      mov	#2,r6
08064226: 0b 48      jsr	@r8  => CALL memcpy
08064228: 02 75      add	#2,r5
0806422a: 26 d2      mov.l	0x80642c4,r2	! 80b9978  ; =0x80b9978
0806422c: 22 60      mov.l	@r2,r0
0806422e: 08 20      tst	r0,r0
08064230: 1b 8b      bf	0x806426a
08064232: 25 d9      mov.l	0x80642c8,r9	! 8046130  ; =0x8046130
08064234: 25 da      mov.l	0x80642cc,r10	! 8047dfc  ; =0x8047dfc
08064236: 0b 49      jsr	@r9  => CALL 0x8046130
08064238: f8 7f      add	#-8,r15
0806423a: d0 66      mov.b	@r13,r6
0806423c: 03 65      mov	r0,r5
0806423e: 08 e0      mov	#8,r0
08064240: 6c 64      extu.b	r6,r4
08064242: 23 d6      mov.l	0x80642d0,r6	! 80a9bf8  ; 'BrESP'
08064244: 42 2f      mov.l	r4,@r15
08064246: b0 68      mov.b	@r11,r8
08064248: 22 d4      mov.l	0x80642d4,r4	! 80a9fa4  ; '[%010lu]!%s %04X %02X %02X\n'
0806424a: 8c 6d      extu.b	r8,r13
0806424c: d1 1f      mov.l	r13,@(4,r15)
0806424e: fd 0c      mov.w	@(r0,r15),r12
08064250: 0b 4a      jsr	@r10  => CALL 0x8047dfc
08064252: cd 67      extu.w	r12,r7
08064254: 08 7f      add	#8,r15
08064256: 00 e0      mov	#0,r0
08064258: 04 7f      add	#4,r15
0806425a: 26 4f      lds.l	@r15+,pr
0806425c: f6 6d      mov.l	@r15+,r13
0806425e: f6 6c      mov.l	@r15+,r12
08064260: f6 6b      mov.l	@r15+,r11
08064262: f6 6a      mov.l	@r15+,r10
08064264: f6 69      mov.l	@r15+,r9
08064266: 0b 00      rts
08064268: f6 68      mov.l	@r15+,r8
0806426a: 17 dc      mov.l	0x80642c8,r12	! 8046130  ; =0x8046130
0806426c: 0b 4c      jsr	@r12  => CALL 0x8046130
0806426e: f8 7f      add	#-8,r15
08064270: d0 6a      mov.b	@r13,r10
08064272: 19 d2      mov.l	0x80642d8,r2	! 8047d90  ; =0x8047d90
08064274: ac 65      extu.b	r10,r5
08064276: 17 d4      mov.l	0x80642d4,r4	! 80a9fa4  ; '[%010lu]!%s %04X %02X %02X\n'
08064278: 52 2f      mov.l	r5,@r15
0806427a: 03 65      mov	r0,r5
0806427c: b0 63      mov.b	@r11,r3
0806427e: 08 e0      mov	#8,r0
08064280: 13 d6      mov.l	0x80642d0,r6	! 80a9bf8  ; 'BrESP'
08064282: 3c 61      extu.b	r3,r1
08064284: 11 1f      mov.l	r1,@(4,r15)
08064286: fd 07      mov.w	@(r0,r15),r7
08064288: 0b 42      jsr	@r2  => CALL 0x8047d90
0806428a: 7d 67      extu.w	r7,r7
0806428c: 08 7f      add	#8,r15
0806428e: e3 af      bra	0x8064258
08064290: 00 e0      mov	#0,r0
08064292: 12 d1      mov.l	0x80642dc,r1	! 8047d24  ; =0x8047d24
08064294: 73 65      mov	r7,r5
08064296: 12 d4      mov.l	0x80642e0,r4	! 80a9fc0  ; 'CProcessCh5::processBrakeLightESP length error %i/%i\n'
08064298: 0b 41      jsr	@r1  => CALL 0x8047d24
0806429a: 02 e6      mov	#2,r6
0806429c: ff e0      mov	#-1,r0
0806429e: 04 7f      add	#4,r15
080642a0: 26 4f      lds.l	@r15+,pr
080642a2: f6 6d      mov.l	@r15+,r13
080642a4: f6 6c      mov.l	@r15+,r12
080642a6: f6 6b      mov.l	@r15+,r11
080642a8: f6 6a      mov.l	@r15+,r10
080642aa: f6 69      mov.l	@r15+,r9
080642ac: 0b 00      rts
080642ae: f6 68      mov.l	@r15+,r8
080642b0: 90 01      .word 0x0190
080642b2: 09 00      nop
080642b4: 18 a9      bra	0x80634e8
080642b6: 04 08      mov.b	r0,@(r0,r8)
080642b8: 95 03      mov.w	r9,@(r0,r3)
080642ba: 02 00      stc	sr,r0
080642bc: 96 03      mov.l	r9,@(r0,r3)
080642be: 02 00      stc	sr,r0
080642c0: 8c 47      shad	r8,r7
080642c2: 04 08      mov.b	r0,@(r0,r8)
080642c4: 78 99      mov.w	0x80643b8,r9  ; =29956 (0x7504)
080642c6: 0b 08      .word 0x080b
080642c8: 30 61      mov.b	@r3,r1
080642ca: 04 08      mov.b	r0,@(r0,r8)
080642cc: fc 7d      add	#-4,r13
080642ce: 04 08      mov.b	r0,@(r0,r8)
080642d0: f8 9b      mov.w	0x80644c4,r11  ; =8065 (0x1f81)
080642d2: 0a 08      sts	mach,r8
080642d4: a4 9f      mov.w	0x8064420,r15  ; =25699 (0x6463)
080642d6: 0a 08      sts	mach,r8
080642d8: 90 7d      add	#-112,r13
080642da: 04 08      mov.b	r0,@(r0,r8)
080642dc: 24 7d      add	#36,r13
080642de: 04 08      mov.b	r0,@(r0,r8)
080642e0: c0 9f      mov.w	0x8064464,r15  ; =16395 (0x400b)
080642e2: 0a 08      sts	mach,r8
080642e4: 86 2f      mov.l	r8,@-r15
080642e6: 30 e0      mov	#48,r0
080642e8: 96 2f      mov.l	r9,@-r15
080642ea: 03 e2      mov	#3,r2
080642ec: a6 2f      mov.l	r10,@-r15
080642ee: 73 65      mov	r7,r5
080642f0: b6 2f      mov.l	r11,@-r15
080642f2: 43 6a      mov	r4,r10
080642f4: c6 2f      mov.l	r12,@-r15
080642f6: d6 2f      mov.l	r13,@-r15
080642f8: 63 6d      mov	r6,r13
080642fa: e6 2f      mov.l	r14,@-r15
080642fc: 22 4f      sts.l	pr,@-r15
080642fe: f0 7f      add	#-16,r15
08064300: fc 03      mov.b	@(r0,r15),r3
08064302: 73 60      mov	r7,r0
08064304: ff 70      add	#-1,r0
08064306: 0d 61      extu.w	r0,r1
08064308: 26 31      cmp/hi	r2,r1
0806430a: 02 8f      bf.s	0x8064312
0806430c: 3c 6b      extu.b	r3,r11
0806430e: fe a0      bra	0x806450e
08064310: 7c 74      add	#124,r4
08064312: 2d 90      mov.w	0x8064370,r0  ; =372 (0x174)
08064314: 00 ee      mov	#0,r14
08064316: e1 1f      mov.l	r14,@(4,r15)
08064318: a3 68      mov	r10,r8
0806431a: e2 1f      mov.l	r14,@(8,r15)
0806431c: 63 69      mov	r6,r9
0806431e: e3 1f      mov.l	r14,@(12,r15)
08064320: ad 03      mov.w	@(r0,r10),r3
08064322: 26 94      mov.w	0x8064372,r4  ; =400 (0x190)
08064324: 13 d0      mov.l	0x8064374,r0  ; =0x804a99c
08064326: 3d 65      extu.w	r3,r5
08064328: 4c 38      add	r4,r8
0806432a: 0b 40      jsr	@r0  => CALL 0x804a99c
0806432c: 83 64      mov	r8,r4
0806432e: a2 61      mov.l	@r10,r1
08064330: 11 d5      mov.l	0x8064378,r5  ; =0x200db
08064332: 7c 71      add	#124,r1
08064334: 11 5c      mov.l	@(4,r1),r12
08064336: 0b 4c      jsr	@r12  => CALL 0x8046130
08064338: a3 64      mov	r10,r4
0806433a: 02 62      mov.l	@r0,r2
0806433c: 03 67      mov	r0,r7
0806433e: 83 65      mov	r8,r5
08064340: 73 64      mov	r7,r4
08064342: 25 50      mov.l	@(20,r2),r0
08064344: ff e6      mov	#-1,r6
08064346: 0b 40      jsr	@r0  => CALL 0x804a99c
08064348: 00 ec      mov	#0,r12
0806434a: f3 53      mov.l	@(12,r15),r3
0806434c: 03 e5      mov	#3,r5
0806434e: 56 33      cmp/hi	r5,r3
