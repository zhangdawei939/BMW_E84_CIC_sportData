08065590: 22 4f      sts.l	pr,@-r15
08065592: 04 e3      mov	#4,r3
08065594: fc 33      add	r15,r3
08065596: 30 61      mov.b	@r3,r1
08065598: 63 62      mov	r6,r2
0806559a: 28 22      tst	r2,r2
0806559c: 53 60      mov	r5,r0
0806559e: 74 8d      bt.s	0x806568a
080655a0: 1c 66      extu.b	r1,r6
080655a2: 0a 88      cmp/eq	#10,r0
080655a4: 69 8d      bt.s	0x806567a
080655a6: 0a e5      mov	#10,r5
080655a8: 57 30      cmp/gt	r5,r0
080655aa: 21 8d      bt.s	0x80655f0
080655ac: 0f 88      cmp/eq	#15,r0
080655ae: 05 88      cmp/eq	#5,r0
080655b0: 01 8b      bf	0x80655b6
080655b2: 88 a0      bra	0x80656c6
080655b4: fc 7f      add	#-4,r15
080655b6: 05 e1      mov	#5,r1
080655b8: 17 30      cmp/gt	r1,r0
080655ba: 36 8f      bf.s	0x806562a
080655bc: 02 88      cmp/eq	#2,r0
080655be: 07 88      cmp/eq	#7,r0
080655c0: 01 8b      bf	0x80655c6
080655c2: c0 a0      bra	0x8065746
080655c4: fc 7f      add	#-4,r15
080655c6: 07 e5      mov	#7,r5
080655c8: 53 30      cmp/ge	r5,r0
080655ca: 01 89      bt	0x80655d0
080655cc: 8b a0      bra	0x80656e6
080655ce: 03 65      mov	r0,r5
080655d0: 08 88      cmp/eq	#8,r0
080655d2: 01 8b      bf	0x80655d8
080655d4: bf a0      bra	0x8065756
080655d6: fc 7f      add	#-4,r15
080655d8: 09 88      cmp/eq	#9,r0
080655da: 01 8b      bf	0x80655e0
080655dc: 7b a0      bra	0x80656d6
080655de: fc 7f      add	#-4,r15
080655e0: 6d d2      mov.l	0x8065798,r2	! 8047d24  ; =0x8047d24
080655e2: 6e d4      mov.l	0x806579c,r4  ; 'no valid ch5 ID! %i\n'
080655e4: 0b 42      jsr	@r2  => CALL 0x8047d24
080655e6: 03 65      mov	r0,r5
080655e8: 00 e0      mov	#0,r0
080655ea: 26 4f      lds.l	@r15+,pr
080655ec: 0b 00      rts
080655ee: 09 00      nop
080655f0: 60 89      bt	0x80656b4
080655f2: 0f e1      mov	#15,r1
080655f4: 17 30      cmp/gt	r1,r0
080655f6: 2a 8d      bt.s	0x806564e
080655f8: 11 88      cmp/eq	#17,r0
080655fa: 0c 88      cmp/eq	#12,r0
080655fc: 01 8b      bf	0x8065602
080655fe: 92 a0      bra	0x8065726
08065600: fc 7f      add	#-4,r15
08065602: 0c e3      mov	#12,r3
08065604: 33 30      cmp/ge	r3,r0
08065606: 01 89      bt	0x806560c
08065608: 7d a0      bra	0x8065706
0806560a: 03 65      mov	r0,r5
0806560c: 0d 88      cmp/eq	#13,r0
0806560e: 01 8b      bf	0x8065614
08065610: a9 a0      bra	0x8065766
08065612: fc 7f      add	#-4,r15
08065614: 0e 88      cmp/eq	#14,r0
08065616: e3 8b      bf	0x80655e0
08065618: fc 7f      add	#-4,r15
0806561a: 61 d0      mov.l	0x80657a0,r0  ; =0x8063db0
0806561c: 62 2f      mov.l	r6,@r15
0806561e: 0e e5      mov	#14,r5
08065620: 0b 40      jsr	@r0  => CALL 0x8063db0
08065622: 23 66      mov	r2,r6
08065624: 04 7f      add	#4,r15
08065626: e0 af      bra	0x80655ea
08065628: 00 e0      mov	#0,r0
0806562a: 01 8b      bf	0x8065630
0806562c: 83 a0      bra	0x8065736
0806562e: fc 7f      add	#-4,r15
08065630: 02 e3      mov	#2,r3
08065632: 37 30      cmp/gt	r3,r0
08065634: 30 8d      bt.s	0x8065698
08065636: 03 88      cmp/eq	#3,r0
08065638: 01 88      cmp/eq	#1,r0
0806563a: d1 8b      bf	0x80655e0
0806563c: fc 7f      add	#-4,r15
0806563e: 59 d0      mov.l	0x80657a4,r0  ; =0x80638ec
08065640: 62 2f      mov.l	r6,@r15
08065642: 01 e5      mov	#1,r5
08065644: 0b 40      jsr	@r0  => CALL 0x80638ec
08065646: 23 66      mov	r2,r6
08065648: 04 7f      add	#4,r15
0806564a: ce af      bra	0x80655ea
0806564c: 00 e0      mov	#0,r0
0806564e: 62 8d      bt.s	0x8065716
08065650: 11 e5      mov	#17,r5
08065652: 53 30      cmp/ge	r5,r0
08065654: 4f 8f      bf.s	0x80656f6
08065656: 03 65      mov	r0,r5
08065658: 9c 91      mov.w	0x8065794,r1	! f0  ; =240 (0xf0)
0806565a: 10 30      cmp/eq	r1,r0
0806565c: 01 8b      bf	0x8065662
0806565e: 8a a0      bra	0x8065776
08065660: fc 7f      add	#-4,r15
08065662: 0f 71      add	#15,r1
08065664: 10 30      cmp/eq	r1,r0
08065666: bb 8b      bf	0x80655e0
08065668: 03 65      mov	r0,r5
0806566a: 4f d0      mov.l	0x80657a8,r0  ; =0x80652a0
0806566c: fc 7f      add	#-4,r15
0806566e: 62 2f      mov.l	r6,@r15
08065670: 0b 40      jsr	@r0  => CALL 0x80652a0
08065672: 23 66      mov	r2,r6
08065674: 04 7f      add	#4,r15
08065676: b8 af      bra	0x80655ea
08065678: 00 e0      mov	#0,r0
0806567a: 4c d0      mov.l	0x80657ac,r0  ; =0x8064668
0806567c: fc 7f      add	#-4,r15
0806567e: 62 2f      mov.l	r6,@r15
08065680: 0b 40      jsr	@r0  => CALL 0x8064668
08065682: 23 66      mov	r2,r6
08065684: 04 7f      add	#4,r15
08065686: b0 af      bra	0x80655ea
08065688: 00 e0      mov	#0,r0
0806568a: 43 d0      mov.l	0x8065798,r0	! 8047d24  ; =0x8047d24
0806568c: 48 d4      mov.l	0x80657b0,r4  ; 'CProcessCh5::interpretBuffer null pointer tag/subtag/length %u/%u/%u \n'
0806568e: 0b 40      jsr	@r0  => CALL 0x8047d24
08065690: 09 00      nop
08065692: 26 4f      lds.l	@r15+,pr
08065694: 0b 00      rts
08065696: 00 e0      mov	#0,r0
08065698: 01 8b      bf	0x806569e
0806569a: 73 a0      bra	0x8065784
0806569c: fc 7f      add	#-4,r15
0806569e: 04 88      cmp/eq	#4,r0
080656a0: 9e 8b      bf	0x80655e0
080656a2: fc 7f      add	#-4,r15
080656a4: 43 d0      mov.l	0x80657b4,r0  ; =0x80634c4
080656a6: 62 2f      mov.l	r6,@r15
080656a8: 04 e5      mov	#4,r5
080656aa: 0b 40      jsr	@r0  => CALL 0x80634c4
080656ac: 23 66      mov	r2,r6
080656ae: 04 7f      add	#4,r15
080656b0: 9b af      bra	0x80655ea
080656b2: 00 e0      mov	#0,r0
080656b4: 40 d0      mov.l	0x80657b8,r0  ; =0x8065008
080656b6: fc 7f      add	#-4,r15
080656b8: 62 2f      mov.l	r6,@r15
080656ba: 0f e5      mov	#15,r5
080656bc: 0b 40      jsr	@r0  => CALL 0x8065008
080656be: 23 66      mov	r2,r6
080656c0: 04 7f      add	#4,r15
080656c2: 92 af      bra	0x80655ea
080656c4: 00 e0      mov	#0,r0
080656c6: 3d d0      mov.l	0x80657bc,r0  ; =0x8063bb0
080656c8: 62 2f      mov.l	r6,@r15
080656ca: 05 e5      mov	#5,r5
080656cc: 0b 40      jsr	@r0  => CALL 0x8063bb0
080656ce: 23 66      mov	r2,r6
080656d0: 04 7f      add	#4,r15
080656d2: 8a af      bra	0x80655ea
080656d4: 00 e0      mov	#0,r0
080656d6: 3a d0      mov.l	0x80657c0,r0  ; =0x80647d4
080656d8: 62 2f      mov.l	r6,@r15
080656da: 09 e5      mov	#9,r5
080656dc: 0b 40      jsr	@r0  => CALL 0x80647d4
080656de: 23 66      mov	r2,r6
080656e0: 04 7f      add	#4,r15
080656e2: 82 af      bra	0x80655ea
080656e4: 00 e0      mov	#0,r0
080656e6: 37 d0      mov.l	0x80657c4,r0  ; =0x80641b4
080656e8: fc 7f      add	#-4,r15
080656ea: 62 2f      mov.l	r6,@r15
080656ec: 0b 40      jsr	@r0  => CALL 0x80641b4
080656ee: 23 66      mov	r2,r6
080656f0: 04 7f      add	#4,r15
080656f2: 7a af      bra	0x80655ea
080656f4: 00 e0      mov	#0,r0
080656f6: 34 d0      mov.l	0x80657c8,r0  ; =0x80649d0
080656f8: fc 7f      add	#-4,r15
080656fa: 62 2f      mov.l	r6,@r15
080656fc: 0b 40      jsr	@r0  => CALL 0x80649d0
080656fe: 23 66      mov	r2,r6
08065700: 04 7f      add	#4,r15
08065702: 72 af      bra	0x80655ea
08065704: 00 e0      mov	#0,r0
08065706: 31 d0      mov.l	0x80657cc,r0  ; =0x8064598
08065708: fc 7f      add	#-4,r15
0806570a: 62 2f      mov.l	r6,@r15
0806570c: 0b 40      jsr	@r0  => CALL 0x8064598
0806570e: 23 66      mov	r2,r6
08065710: 04 7f      add	#4,r15
08065712: 6a af      bra	0x80655ea
08065714: 00 e0      mov	#0,r0
08065716: 2e d0      mov.l	0x80657d0,r0  ; =0x80648ec
08065718: fc 7f      add	#-4,r15
0806571a: 62 2f      mov.l	r6,@r15
0806571c: 0b 40      jsr	@r0  => CALL 0x80648ec
0806571e: 23 66      mov	r2,r6
08065720: 04 7f      add	#4,r15
08065722: 62 af      bra	0x80655ea
08065724: 00 e0      mov	#0,r0
08065726: 2b d0      mov.l	0x80657d4,r0  ; =0x8063ef4
08065728: 62 2f      mov.l	r6,@r15
0806572a: 0c e5      mov	#12,r5
0806572c: 0b 40      jsr	@r0  => CALL 0x8063ef4
0806572e: 23 66      mov	r2,r6
08065730: 04 7f      add	#4,r15
08065732: 5a af      bra	0x80655ea
08065734: 00 e0      mov	#0,r0
08065736: 28 d0      mov.l	0x80657d8,r0  ; =0x80635f0
08065738: 62 2f      mov.l	r6,@r15
0806573a: 02 e5      mov	#2,r5
0806573c: 0b 40      jsr	@r0  => CALL 0x80635f0
0806573e: 23 66      mov	r2,r6
08065740: 04 7f      add	#4,r15
08065742: 52 af      bra	0x80655ea
08065744: 00 e0      mov	#0,r0
08065746: 25 d0      mov.l	0x80657dc,r0  ; =0x8064020
08065748: 62 2f      mov.l	r6,@r15
0806574a: 07 e5      mov	#7,r5
0806574c: 0b 40      jsr	@r0  => CALL 0x8064020
0806574e: 23 66      mov	r2,r6
08065750: 04 7f      add	#4,r15
08065752: 4a af      bra	0x80655ea
08065754: 00 e0      mov	#0,r0
08065756: 22 d0      mov.l	0x80657e0,r0  ; =0x80633ec
08065758: 62 2f      mov.l	r6,@r15
0806575a: 08 e5      mov	#8,r5
0806575c: 0b 40      jsr	@r0  => CALL 0x80633ec
0806575e: 23 66      mov	r2,r6
08065760: 04 7f      add	#4,r15
08065762: 42 af      bra	0x80655ea
08065764: 00 e0      mov	#0,r0
08065766: 1f d0      mov.l	0x80657e4,r0  ; =0x806326c
08065768: 62 2f      mov.l	r6,@r15
0806576a: 0d e5      mov	#13,r5
0806576c: 0b 40      jsr	@r0  => CALL 0x806326c
0806576e: 23 66      mov	r2,r6
08065770: 04 7f      add	#4,r15
08065772: 3a af      bra	0x80655ea
08065774: 00 e0      mov	#0,r0
08065776: 1c d0      mov.l	0x80657e8,r0  ; =0x80653cc
08065778: 62 2f      mov.l	r6,@r15
0806577a: 0b 40      jsr	@r0  => CALL 0x80653cc
0806577c: 23 66      mov	r2,r6
0806577e: 04 7f      add	#4,r15
08065780: 33 af      bra	0x80655ea
08065782: 00 e0      mov	#0,r0
08065784: 19 d0      mov.l	0x80657ec,r0  ; =0x80642e4
08065786: 62 2f      mov.l	r6,@r15
08065788: 03 e5      mov	#3,r5
0806578a: 0b 40      jsr	@r0  => CALL 0x80642e4
0806578c: 23 66      mov	r2,r6
0806578e: 04 7f      add	#4,r15
08065790: 2b af      bra	0x80655ea
08065792: 00 e0      mov	#0,r0
08065794: f0 00      .word 0x00f0
08065796: 09 00      nop
08065798: 24 7d      add	#36,r13
0806579a: 04 08      mov.b	r0,@(r0,r8)
