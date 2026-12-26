080598a0: 68 00      .word 0x0068
080598a2: 03 00      bsrf	r0
080598a4: 28 66      swap.b	r2,r6
080598a6: 85 08      mov.w	r8,@(r0,r8)
080598a8: 5c 55      mov.l	@(48,r5),r5
080598aa: 07 08      mul.l	r0,r8
080598ac: 68 00      .word 0x0068
080598ae: 04 00      mov.b	r0,@(r0,r0)
080598b0: 3c 66      extu.b	r3,r6
080598b2: 85 08      mov.w	r8,@(r0,r8)
080598b4: 0b 41      jsr	@r1
080598b6: 09 00      nop
080598b8: 75 d1      mov.l	0x8059a90,r1  ; =0x8075898
080598ba: 83 64      mov	r8,r4
080598bc: 75 d6      mov.l	0x8059a94,r6  ; 'AnalogTemperatureThread'
080598be: 0b 41      jsr	@r1  => CALL 0x8075898
080598c0: 13 e5      mov	#19,r5
080598c2: 75 d1      mov.l	0x8059a98,r1  ; =0x8075be0
080598c4: 73 d5      mov.l	0x8059a94,r5  ; 'AnalogTemperatureThread'
080598c6: 75 d6      mov.l	0x8059a9c,r6  ; 'AnalogTemperatureThread_DiagnosticTemperatureController'
080598c8: 0b 41      jsr	@r1  => CALL 0x8075be0
080598ca: 83 64      mov	r8,r4
080598cc: d1 95      mov.w	0x8059a72,r5  ; =304 (0x130)
080598ce: a3 64      mov	r10,r4
080598d0: 73 d1      mov.l	0x8059aa0,r1  ; =0x50068
080598d2: cf 96      mov.w	0x8059a74,r6  ; =308 (0x134)
080598d4: ec 35      add	r14,r5
080598d6: 12 25      mov.l	r1,@r5
080598d8: ec 36      add	r14,r6
080598da: 0b 4d      jsr	@r13
080598dc: 82 26      mov.l	r8,@r6
080598de: ca 94      mov.w	0x8059a76,r4  ; =148 (0x94)
080598e0: 0b 4c      jsr	@r12
080598e2: 09 00      nop
080598e4: 08 20      tst	r0,r0
080598e6: 04 8d      bt.s	0x80598f2
080598e8: 03 68      mov	r0,r8
080598ea: 6e d1      mov.l	0x8059aa4,r1  ; =0x8074bb4
080598ec: 6e d5      mov.l	0x8059aa8,r5  ; 'DiagnosticDVDController'
080598ee: 0b 41      jsr	@r1  => CALL 0x8074bb4
080598f0: 03 64      mov	r0,r4
080598f2: c1 95      mov.w	0x8059a78,r5  ; =190 (0xbe)
080598f4: 0b 49      jsr	@r9
080598f6: 83 64      mov	r8,r4
080598f8: 83 64      mov	r8,r4
080598fa: 0b 49      jsr	@r9
080598fc: 6a e5      mov	#106,r5
080598fe: bc 95      mov.w	0x8059a7a,r5  ; =133 (0x85)
08059900: 0b 49      jsr	@r9
08059902: 83 64      mov	r8,r4
08059904: 83 64      mov	r8,r4
08059906: 0b 49      jsr	@r9
08059908: 02 e5      mov	#2,r5
0805990a: 83 64      mov	r8,r4
0805990c: 0b 49      jsr	@r9
0805990e: 1c e5      mov	#28,r5
08059910: b4 95      mov.w	0x8059a7c,r5  ; =143 (0x8f)
08059912: 0b 49      jsr	@r9
08059914: 83 64      mov	r8,r4
08059916: 65 d1      mov.l	0x8059aac,r1  ; =0x807555c
08059918: b1 95      mov.w	0x8059a7e,r5  ; =251 (0xfb)
0805991a: 0b 41      jsr	@r1  => CALL 0x807555c
0805991c: 83 64      mov	r8,r4
0805991e: 63 d1      mov.l	0x8059aac,r1  ; =0x807555c
08059920: 83 64      mov	r8,r4
08059922: 0b 41      jsr	@r1  => CALL 0x807555c
08059924: 32 e5      mov	#50,r5
08059926: 5a d1      mov.l	0x8059a90,r1  ; =0x8075898
08059928: 83 64      mov	r8,r4
0805992a: 61 d6      mov.l	0x8059ab0,r6  ; 'DiagnosticDVDDriveDiagnosisThread'
0805992c: 0b 41      jsr	@r1  => CALL 0x8075898
0805992e: 14 e5      mov	#20,r5
08059930: 59 d1      mov.l	0x8059a98,r1  ; =0x8075be0
08059932: 5f d5      mov.l	0x8059ab0,r5  ; 'DiagnosticDVDDriveDiagnosisThread'
08059934: 5f d6      mov.l	0x8059ab4,r6  ; 'DiagnosticDVDDriveDiagnosisThread_DiagnosticDVDController'
08059936: 0b 41      jsr	@r1  => CALL 0x8075be0
08059938: 83 64      mov	r8,r4
0805993a: a1 95      mov.w	0x8059a80,r5  ; =312 (0x138)
0805993c: a3 64      mov	r10,r4
0805993e: 5e d1      mov.l	0x8059ab8,r1  ; =0x60068
08059940: 9f 96      mov.w	0x8059a82,r6  ; =316 (0x13c)
08059942: ec 35      add	r14,r5
08059944: 12 25      mov.l	r1,@r5
08059946: ec 36      add	r14,r6
08059948: 0b 4d      jsr	@r13
0805994a: 82 26      mov.l	r8,@r6
0805994c: 93 94      mov.w	0x8059a76,r4  ; =148 (0x94)
0805994e: 0b 4c      jsr	@r12
08059950: 09 00      nop
08059952: 08 20      tst	r0,r0
08059954: 04 8d      bt.s	0x8059960
08059956: 03 68      mov	r0,r8
08059958: 52 d1      mov.l	0x8059aa4,r1  ; =0x8074bb4
0805995a: 58 d5      mov.l	0x8059abc,r5  ; 'DeviceInfoServer'
0805995c: 0b 41      jsr	@r1  => CALL 0x8074bb4
0805995e: 03 64      mov	r0,r4
08059960: 83 64      mov	r8,r4
08059962: 0b 49      jsr	@r9
08059964: 1c e5      mov	#28,r5
08059966: 8d 95      mov.w	0x8059a84,r5  ; =172 (0xac)
08059968: 0b 49      jsr	@r9
0805996a: 83 64      mov	r8,r4
0805996c: 83 64      mov	r8,r4
0805996e: 0b 49      jsr	@r9
08059970: 06 e5      mov	#6,r5
08059972: 83 64      mov	r8,r4
08059974: 0b 49      jsr	@r9
08059976: 1e e5      mov	#30,r5
08059978: 85 95      mov.w	0x8059a86,r5  ; =320 (0x140)
0805997a: a3 64      mov	r10,r4
0805997c: 50 d1      mov.l	0x8059ac0,r1  ; =0x70068
0805997e: 83 96      mov.w	0x8059a88,r6  ; =324 (0x144)
08059980: ec 35      add	r14,r5
08059982: 12 25      mov.l	r1,@r5
08059984: ec 36      add	r14,r6
08059986: 0b 4d      jsr	@r13
08059988: 82 26      mov.l	r8,@r6
0805998a: 74 94      mov.w	0x8059a76,r4  ; =148 (0x94)
0805998c: 0b 4c      jsr	@r12
0805998e: 09 00      nop
08059990: 08 20      tst	r0,r0
08059992: 04 8d      bt.s	0x805999e
08059994: 03 68      mov	r0,r8
08059996: 43 d1      mov.l	0x8059aa4,r1  ; =0x8074bb4
08059998: 4a d5      mov.l	0x8059ac4,r5  ; 'SwdlDevCtrl'
0805999a: 0b 41      jsr	@r1  => CALL 0x8074bb4
0805999c: 03 64      mov	r0,r4
0805999e: 4a d1      mov.l	0x8059ac8,r1  ; =0x8075bb8
080599a0: 4a d5      mov.l	0x8059acc,r5  ; '/dev/ipc/ioc/ch7'
080599a2: 4b d6      mov.l	0x8059ad0,r6  ; 'PGSWDLChannel'
080599a4: 0b 41      jsr	@r1  => CALL 0x8075bb8
080599a6: 83 64      mov	r8,r4
080599a8: 39 d1      mov.l	0x8059a90,r1  ; =0x8075898
080599aa: 83 64      mov	r8,r4
080599ac: 49 d6      mov.l	0x8059ad4,r6  ; 'SWDLDataHandler'
080599ae: 0b 41      jsr	@r1  => CALL 0x8075898
080599b0: 15 e5      mov	#21,r5
080599b2: 39 d1      mov.l	0x8059a98,r1  ; =0x8075be0
080599b4: 47 d5      mov.l	0x8059ad4,r5  ; 'SWDLDataHandler'
080599b6: 48 d6      mov.l	0x8059ad8,r6  ; 'SWDLDataHandler_SwdlDevCtrl'
080599b8: 0b 41      jsr	@r1  => CALL 0x8075be0
080599ba: 83 64      mov	r8,r4
080599bc: 34 d1      mov.l	0x8059a90,r1  ; =0x8075898
080599be: 83 64      mov	r8,r4
080599c0: 46 d6      mov.l	0x8059adc,r6  ; 'SWDLJobWorkerThread'
080599c2: 0b 41      jsr	@r1  => CALL 0x8075898
080599c4: 16 e5      mov	#22,r5
080599c6: 34 d1      mov.l	0x8059a98,r1  ; =0x8075be0
080599c8: 44 d5      mov.l	0x8059adc,r5  ; 'SWDLJobWorkerThread'
080599ca: 45 d6      mov.l	0x8059ae0,r6  ; 'SWDLJobWorkerThread_SwdlDevCtrl'
080599cc: 0b 41      jsr	@r1  => CALL 0x8075be0
080599ce: 83 64      mov	r8,r4
080599d0: 2f d1      mov.l	0x8059a90,r1  ; =0x8075898
080599d2: 83 64      mov	r8,r4
080599d4: 43 d6      mov.l	0x8059ae4,r6  ; 'SwdlIpcWorkerThread'
080599d6: 0b 41      jsr	@r1  => CALL 0x8075898
080599d8: 17 e5      mov	#23,r5
080599da: 2f d1      mov.l	0x8059a98,r1  ; =0x8075be0
080599dc: 41 d5      mov.l	0x8059ae4,r5  ; 'SwdlIpcWorkerThread'
080599de: 42 d6      mov.l	0x8059ae8,r6  ; 'SwdlIpcWorkerThread_SwdlDevCtrl'
080599e0: 0b 41      jsr	@r1  => CALL 0x8075be0
080599e2: 83 64      mov	r8,r4
080599e4: 2a d1      mov.l	0x8059a90,r1  ; =0x8075898
080599e6: 83 64      mov	r8,r4
080599e8: 40 d6      mov.l	0x8059aec,r6  ; 'SwdlDABListenerWorkerThread_DAB1'
080599ea: 0b 41      jsr	@r1  => CALL 0x8075898
080599ec: 18 e5      mov	#24,r5
080599ee: 2a d1      mov.l	0x8059a98,r1  ; =0x8075be0
080599f0: 3e d5      mov.l	0x8059aec,r5  ; 'SwdlDABListenerWorkerThread_DAB1'
080599f2: 3f d6      mov.l	0x8059af0,r6  ; 'SwdlDABListenerWorkerThread_DAB1_SwdlDevCtrl'
080599f4: 0b 41      jsr	@r1  => CALL 0x8075be0
080599f6: 83 64      mov	r8,r4
080599f8: 25 d1      mov.l	0x8059a90,r1  ; =0x8075898
080599fa: 83 64      mov	r8,r4
080599fc: 3d d6      mov.l	0x8059af4,r6  ; 'SwdlDABListenerWorkerThread_DAB2'
080599fe: 0b 41      jsr	@r1  => CALL 0x8075898
08059a00: 19 e5      mov	#25,r5
08059a02: 25 d1      mov.l	0x8059a98,r1  ; =0x8075be0
08059a04: 3b d5      mov.l	0x8059af4,r5  ; 'SwdlDABListenerWorkerThread_DAB2'
08059a06: 3c d6      mov.l	0x8059af8,r6  ; 'SwdlDABListenerWorkerThread_DAB2_SwdlDevCtrl'
08059a08: 0b 41      jsr	@r1  => CALL 0x8075be0
08059a0a: 83 64      mov	r8,r4
08059a0c: 20 d1      mov.l	0x8059a90,r1  ; =0x8075898
08059a0e: 83 64      mov	r8,r4
08059a10: 3a d6      mov.l	0x8059afc,r6  ; 'SwdlDABListenerWorkerThread_DAB3'
08059a12: 0b 41      jsr	@r1  => CALL 0x8075898
08059a14: 1a e5      mov	#26,r5
08059a16: 20 d1      mov.l	0x8059a98,r1  ; =0x8075be0
08059a18: 38 d5      mov.l	0x8059afc,r5  ; 'SwdlDABListenerWorkerThread_DAB3'
08059a1a: 39 d6      mov.l	0x8059b00,r6  ; 'SwdlDABListenerWorkerThread_DAB3_SwdlDevCtrl'
08059a1c: 0b 41      jsr	@r1  => CALL 0x8075be0
08059a1e: 83 64      mov	r8,r4
08059a20: 1b d1      mov.l	0x8059a90,r1  ; =0x8075898
08059a22: 83 64      mov	r8,r4
08059a24: 37 d6      mov.l	0x8059b04,r6  ; 'SwdlDMBUpdateThread_DMB1'
08059a26: 0b 41      jsr	@r1  => CALL 0x8075898
08059a28: 1b e5      mov	#27,r5
08059a2a: 1b d1      mov.l	0x8059a98,r1  ; =0x8075be0
08059a2c: 35 d5      mov.l	0x8059b04,r5  ; 'SwdlDMBUpdateThread_DMB1'
08059a2e: 36 d6      mov.l	0x8059b08,r6  ; 'SwdlDMBUpdateThread_DMB1_SwdlDevCtrl'
08059a30: 0b 41      jsr	@r1  => CALL 0x8075be0
08059a32: 83 64      mov	r8,r4
08059a34: 16 d1      mov.l	0x8059a90,r1  ; =0x8075898
08059a36: 83 64      mov	r8,r4
08059a38: 34 d6      mov.l	0x8059b0c,r6  ; 'SwdlDMBUpdateThread_DMB2'
08059a3a: 0b 41      jsr	@r1  => CALL 0x8075898
08059a3c: 1c e5      mov	#28,r5
08059a3e: 16 d1      mov.l	0x8059a98,r1  ; =0x8075be0
08059a40: 32 d5      mov.l	0x8059b0c,r5  ; 'SwdlDMBUpdateThread_DMB2'
08059a42: 33 d6      mov.l	0x8059b10,r6  ; 'SwdlDMBUpdateThread_DMB2_SwdlDevCtrl'
08059a44: 0b 41      jsr	@r1  => CALL 0x8075be0
08059a46: 83 64      mov	r8,r4
08059a48: 11 d1      mov.l	0x8059a90,r1  ; =0x8075898
08059a4a: 83 64      mov	r8,r4
08059a4c: 31 d6      mov.l	0x8059b14,r6  ; 'SwdlDMBUpdateThread_DMB3'
08059a4e: 0b 41      jsr	@r1  => CALL 0x8075898
08059a50: 1d e5      mov	#29,r5
08059a52: 11 d1      mov.l	0x8059a98,r1  ; =0x8075be0
08059a54: 2f d5      mov.l	0x8059b14,r5  ; 'SwdlDMBUpdateThread_DMB3'
08059a56: 30 d6      mov.l	0x8059b18,r6  ; 'SwdlDMBUpdateThread_DMB3_SwdlDevCtrl'
08059a58: 0b 41      jsr	@r1  => CALL 0x8075be0
08059a5a: 83 64      mov	r8,r4
08059a5c: 15 95      mov.w	0x8059a8a,r5  ; =328 (0x148)
08059a5e: a3 64      mov	r10,r4
