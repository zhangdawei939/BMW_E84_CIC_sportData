=== REAL GOT refs (mov.l @(r0,r12),rX) ===
  _ZTV3TPCILi30E26CCdsPropertyEngineRPMSpeedE: ['0x8df1d72', '0x8df1dba', '0x8dfa89a']
  _ZTV3TPCILi28E28CCdsPropertyAcceleratorPedalE: ['0x8df1b32', '0x8df1b7a', '0x8dfa802']
  _ZTV3TPCILi4E30CCdsPropertySteeringWheelAngleE: ['0x8df7bf2', '0x8df7c3a', '0x8dfc18a']
  _ZTV3TPCILi5E16CCdsPropertyGearE: ['0x8df0152', '0x8df019a', '0x8dfa12e']
  _ZTV3TPCILi29E25CCdsPropertyBrakePressureE: ['0x8df1c52', '0x8df1c9a', '0x8dfa84e']
  _ZTV3TPCILi7E29CCdsPropertyEngineTemperatureE: ['0x8df0392', '0x8df03da', '0x8dfa1c6']
  _ZTV3TPCILi39E24CCdsPropertyEngineTorqueE: ['0x8df2792', '0x8df27da', '0x8dfab46']
  _ZTV3TPCILi3E24CCdsPropertyAccelerationE: ['0x8deff12', '0x8deff5a', '0x8dfa096']
  _ZTV3TPCILi1E20CCdsPropertyCarSpeedE: ['0x8df7ad2', '0x8df7b1a', '0x8dfc13e']
  _ZTV3TPCILi67E24CCdsPropertyBrakeContactE: ['0x8df4712', '0x8df475a', '0x8dfb396']
  _ZTVN11CPxyVehicle11CWheelSpeedE: ['0x8ccffe2', '0x8ce77da', '0x8ce7826']
  _ZTVN11CPxyVehicle12CEngineSpeedE: ['0x8cceaaa', '0x8cea47a', '0x8cea4c6']
  _ZTVN11CPxyVehicle19CSteeringWheelAngleE: ['0x8cd0356', '0x8ce708a', '0x8ce70d6']
  _ZTVN11CPxyVehicle14CBrakePressureE: ['0x8cce6f2', '0x8ceac5a', '0x8ceaca6']
  _ZTVN11CPxyVehicle8CGearBoxE: ['0x8cd0966', '0x8ce63ba', '0x8ce6406']
  _ZTVN11CPxyVehicle22CAngleAcceleratorPedalE: ['0x8ccebfe', '0x8cea1aa', '0x8cea1f6']
  _ZTVN11CPxyVehicle18CEngineTemperatureE: ['0x8ccec42', '0x8cea11a', '0x8cea166']
  _ZTVN11CPxyVehicle18CActualValueTorqueE: ['0x8cce7be', '0x8ceaaaa', '0x8ceaaf6']
  _ZTVN11CPxyVehicle15CVehicleDynamicE: ['0x8ccf3fe', '0x8ce90da', '0x8ce9126']
  _ZTVN11CPxyVehicle21CVehicleDynamicEngineE: ['0x8ccf2aa', '0x8ce93aa', '0x8ce93f6']

=== CCdsProperty vtable slots & key converter disassembly ===
--- CarSpeed (vt=0x9247a58) slots=['0x8e309ec', '0x8e30a4c', '0x8e1cb70', '0x8e1cbd4', '0x8e1cc50', '0x8e1ccc4', '0x8e1cd38', '0x8de6c34', '0x8e276b8'] ---
  [slot2 @ 0x8e1cb70]
    08e1cb70: 86 2f      mov.l	r8,@-r15
    08e1cb72: 96 2f      mov.l	r9,@-r15
    08e1cb74: a6 2f      mov.l	r10,@-r15
    08e1cb76: c6 2f      mov.l	r12,@-r15
    08e1cb78: e6 2f      mov.l	r14,@-r15
    08e1cb7a: 22 4f      sts.l	pr,@-r15
    08e1cb7c: 10 c7      mova	0x8e1cbc0,r0
    08e1cb7e: 10 dc      mov.l	0x8e1cbc0,r12	! 4565a4  ; =0x4565a4
    08e1cb80: 0c 3c      add	r0,r12
    08e1cb82: f3 6e      mov	r15,r14
    08e1cb84: 0f d1      mov.l	0x8e1cbc4,r1	! fffca0f2  ; =0xfffca0f2
    08e1cb86: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e1cb88: 43 6a      mov	r4,r10
    08e1cb8a: 08 20      tst	r0,r0
    08e1cb8c: 10 8d      bt.s	0x8e1cbb0
    08e1cb8e: 00 e0      mov	#0,r0
    08e1cb90: a7 51      mov.l	@(28,r10),r1
    08e1cb92: 18 21      tst	r1,r1
    08e1cb94: 0c 89      bt	0x8e1cbb0
    08e1cb96: 00 e9      mov	#0,r9
    08e1cb98: 0b d0      mov.l	0x8e1cbc8,r0	! 1248  ; =0x1248
    08e1cb9a: ce 08      mov.l	@(r0,r12),r8
    08e1cb9c: 0b d1      mov.l	0x8e1cbcc,r1	! ffff2cfe  ; =0xffff2cfe
    08e1cb9e: 03 01      bsrf	r1  => CALL 0x8e0f8a0
    08e1cba0: a3 64      mov	r10,r4
    08e1cba2: 03 64      mov	r0,r4
    08e1cba4: 70 74      add	#112,r4
    08e1cba6: a3 65      mov	r10,r5
    08e1cba8: 83 66      mov	r8,r6
    08e1cbaa: 09 d1      mov.l	0x8e1cbd0,r1	! 8550  ; =0x8550
    08e1cbac: 03 01      bsrf	r1  => CALL 0x8e25100
    08e1cbae: 93 67      mov	r9,r7
    08e1cbb0: e3 6f      mov	r14,r15
    08e1cbb2: 26 4f      lds.l	@r15+,pr
    08e1cbb4: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e1cbd4]
    08e1cbd4: 86 2f      mov.l	r8,@-r15
    08e1cbd6: 96 2f      mov.l	r9,@-r15
    08e1cbd8: c6 2f      mov.l	r12,@-r15
    08e1cbda: e6 2f      mov.l	r14,@-r15
    08e1cbdc: 22 4f      sts.l	pr,@-r15
    08e1cbde: 15 c7      mova	0x8e1cc34,r0
    08e1cbe0: 14 dc      mov.l	0x8e1cc34,r12	! 456530  ; =0x456530
    08e1cbe2: 0c 3c      add	r0,r12
    08e1cbe4: f3 6e      mov	r15,r14
    08e1cbe6: 47 51      mov.l	@(28,r4),r1
    08e1cbe8: 18 21      tst	r1,r1
    08e1cbea: 18 8d      bt.s	0x8e1cc1e
    08e1cbec: 43 69      mov	r4,r9
    08e1cbee: 12 d1      mov.l	0x8e1cc38,r1	! ffff2cac  ; =0xffff2cac
    08e1cbf0: 03 01      bsrf	r1  => CALL 0x8e0f8a0
    08e1cbf2: 09 00      nop
    08e1cbf4: 03 62      mov	r0,r2
    08e1cbf6: 11 d1      mov.l	0x8e1cc3c,r1	! 1248  ; =0x1248
    08e1cbf8: c3 60      mov	r12,r0
    08e1cbfa: 1e 08      mov.l	@(r0,r1),r8
    08e1cbfc: 83 66      mov	r8,r6
    08e1cbfe: 00 e7      mov	#0,r7
    08e1cc00: 23 64      mov	r2,r4
    08e1cc02: 70 74      add	#112,r4
    08e1cc04: 0e d1      mov.l	0x8e1cc40,r1	! fff5ddb2  ; =0xfff5ddb2
    08e1cc06: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e1cc08: 93 65      mov	r9,r5
    08e1cc0a: 0e d1      mov.l	0x8e1cc44,r1	! ffff2c90  ; =0xffff2c90
    08e1cc0c: 03 01      bsrf	r1  => CALL 0x8e0f8a0
    08e1cc0e: 93 64      mov	r9,r4
    08e1cc10: 83 66      mov	r8,r6
    08e1cc12: 00 e7      mov	#0,r7
    08e1cc14: 03 64      mov	r0,r4
    08e1cc16: 50 74      add	#80,r4
    08e1cc18: 0b d1      mov.l	0x8e1cc48,r1	! fff09db6  ; =0xfff09db6
  [slot6 @ 0x8e1cd38]
    08e1cd38: c6 2f      mov.l	r12,@-r15
    08e1cd3a: e6 2f      mov.l	r14,@-r15
    08e1cd3c: 22 4f      sts.l	pr,@-r15
    08e1cd3e: 09 c7      mova	0x8e1cd64,r0
    08e1cd40: 08 dc      mov.l	0x8e1cd64,r12	! 456400  ; =0x456400
    08e1cd42: 0c 3c      add	r0,r12
    08e1cd44: 47 51      mov.l	@(28,r4),r1
    08e1cd46: 18 21      tst	r1,r1
    08e1cd48: 06 8d      bt.s	0x8e1cd58
    08e1cd4a: f3 6e      mov	r15,r14
    08e1cd4c: 06 d1      mov.l	0x8e1cd68,r1	! ffff2b4e  ; =0xffff2b4e
    08e1cd4e: 03 01      bsrf	r1  => CALL 0x8e0f8a0
    08e1cd50: 09 00      nop
    08e1cd52: 06 d1      mov.l	0x8e1cd6c,r1	! ffeb9e4c  ; =0xffeb9e4c
    08e1cd54: 03 01      bsrf	r1  => CALL 0x8cd6ba4
    08e1cd56: 03 64      mov	r0,r4
    08e1cd58: e3 6f      mov	r14,r15
    08e1cd5a: 26 4f      lds.l	@r15+,pr
    08e1cd5c: f6 6e      mov.l	@r15+,r14
    08e1cd5e: 0b 00      rts
    08e1cd60: f6 6c      mov.l	@r15+,r12
    08e1cd62: 09 00      nop
    08e1cd64: 00 64      mov.b	@r0,r4
    08e1cd66: 45 00      mov.w	r4,@(r0,r0)
    08e1cd68: 4e 2b      mulu.w	r4,r11
    08e1cd6a: ff ff      .word 0xffff
    08e1cd6c: 4c 9e      mov.w	0x8e1ce08,r14  ; =24771 (0x60c3)
    08e1cd6e: eb ff      fmov	fr14,@-r15
    08e1cd70: e6 2f      mov.l	r14,@-r15
    08e1cd72: 22 4f      sts.l	pr,@-r15
    08e1cd74: f3 6e      mov	r15,r14
    08e1cd76: e3 6f      mov	r14,r15
    08e1cd78: 26 4f      lds.l	@r15+,pr
    08e1cd7a: 0b 00      rts
    08e1cd7c: f6 6e      mov.l	@r15+,r14
--- Acceleration (vt=0x9247b60) slots=['0x8e2e58c', '0x8e2e5ec', '0x8e23e10', '0x8e23e74', '0x8e23ef0', '0x8e23f64', '0x8e23fd8', '0x8de6c34', '0x8e2705c'] ---
  [slot2 @ 0x8e23e10]
    08e23e10: 86 2f      mov.l	r8,@-r15
    08e23e12: 96 2f      mov.l	r9,@-r15
    08e23e14: a6 2f      mov.l	r10,@-r15
    08e23e16: c6 2f      mov.l	r12,@-r15
    08e23e18: e6 2f      mov.l	r14,@-r15
    08e23e1a: 22 4f      sts.l	pr,@-r15
    08e23e1c: 10 c7      mova	0x8e23e60,r0
    08e23e1e: 10 dc      mov.l	0x8e23e60,r12	! 44f304  ; =0x44f304
    08e23e20: 0c 3c      add	r0,r12
    08e23e22: f3 6e      mov	r15,r14
    08e23e24: 0f d1      mov.l	0x8e23e64,r1	! fffc2e52  ; =0xfffc2e52
    08e23e26: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e23e28: 43 6a      mov	r4,r10
    08e23e2a: 08 20      tst	r0,r0
    08e23e2c: 10 8d      bt.s	0x8e23e50
    08e23e2e: 00 e0      mov	#0,r0
    08e23e30: a7 51      mov.l	@(28,r10),r1
    08e23e32: 18 21      tst	r1,r1
    08e23e34: 0c 89      bt	0x8e23e50
    08e23e36: 00 e9      mov	#0,r9
    08e23e38: 0b d0      mov.l	0x8e23e68,r0	! 5a2c  ; =0x5a2c
    08e23e3a: ce 08      mov.l	@(r0,r12),r8
    08e23e3c: 0b d1      mov.l	0x8e23e6c,r1	! fffe2b3e  ; =0xfffe2b3e
    08e23e3e: 03 01      bsrf	r1  => CALL 0x8e06980
    08e23e40: a3 64      mov	r10,r4
    08e23e42: 03 64      mov	r0,r4
    08e23e44: 70 74      add	#112,r4
    08e23e46: a3 65      mov	r10,r5
    08e23e48: 83 66      mov	r8,r6
    08e23e4a: 09 d1      mov.l	0x8e23e70,r1	! 27b0  ; =0x27b0
    08e23e4c: 03 01      bsrf	r1  => CALL 0x8e26600
    08e23e4e: 93 67      mov	r9,r7
    08e23e50: e3 6f      mov	r14,r15
    08e23e52: 26 4f      lds.l	@r15+,pr
    08e23e54: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e23e74]
    08e23e74: 86 2f      mov.l	r8,@-r15
    08e23e76: 96 2f      mov.l	r9,@-r15
    08e23e78: c6 2f      mov.l	r12,@-r15
    08e23e7a: e6 2f      mov.l	r14,@-r15
    08e23e7c: 22 4f      sts.l	pr,@-r15
    08e23e7e: 15 c7      mova	0x8e23ed4,r0
    08e23e80: 14 dc      mov.l	0x8e23ed4,r12	! 44f290  ; =0x44f290
    08e23e82: 0c 3c      add	r0,r12
    08e23e84: f3 6e      mov	r15,r14
    08e23e86: 47 51      mov.l	@(28,r4),r1
    08e23e88: 18 21      tst	r1,r1
    08e23e8a: 18 8d      bt.s	0x8e23ebe
    08e23e8c: 43 69      mov	r4,r9
    08e23e8e: 12 d1      mov.l	0x8e23ed8,r1	! fffe2aec  ; =0xfffe2aec
    08e23e90: 03 01      bsrf	r1  => CALL 0x8e06980
    08e23e92: 09 00      nop
    08e23e94: 03 62      mov	r0,r2
    08e23e96: 11 d1      mov.l	0x8e23edc,r1	! 5a2c  ; =0x5a2c
    08e23e98: c3 60      mov	r12,r0
    08e23e9a: 1e 08      mov.l	@(r0,r1),r8
    08e23e9c: 83 66      mov	r8,r6
    08e23e9e: 00 e7      mov	#0,r7
    08e23ea0: 23 64      mov	r2,r4
    08e23ea2: 70 74      add	#112,r4
    08e23ea4: 0e d1      mov.l	0x8e23ee0,r1	! fff56b12  ; =0xfff56b12
    08e23ea6: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e23ea8: 93 65      mov	r9,r5
    08e23eaa: 0e d1      mov.l	0x8e23ee4,r1	! fffe2ad0  ; =0xfffe2ad0
    08e23eac: 03 01      bsrf	r1  => CALL 0x8e06980
    08e23eae: 93 64      mov	r9,r4
    08e23eb0: 83 66      mov	r8,r6
    08e23eb2: 00 e7      mov	#0,r7
    08e23eb4: 03 64      mov	r0,r4
    08e23eb6: 50 74      add	#80,r4
    08e23eb8: 0b d1      mov.l	0x8e23ee8,r1	! fff02b16  ; =0xfff02b16
  [slot6 @ 0x8e23fd8]
    08e23fd8: c6 2f      mov.l	r12,@-r15
    08e23fda: e6 2f      mov.l	r14,@-r15
    08e23fdc: 22 4f      sts.l	pr,@-r15
    08e23fde: 09 c7      mova	0x8e24004,r0
    08e23fe0: 08 dc      mov.l	0x8e24004,r12	! 44f160  ; =0x44f160
    08e23fe2: 0c 3c      add	r0,r12
    08e23fe4: 47 51      mov.l	@(28,r4),r1
    08e23fe6: 18 21      tst	r1,r1
    08e23fe8: 07 8d      bt.s	0x8e23ffa
    08e23fea: f3 6e      mov	r15,r14
    08e23fec: 06 d1      mov.l	0x8e24008,r1	! fffe298e  ; =0xfffe298e
    08e23fee: 03 01      bsrf	r1  => CALL 0x8e06980
    08e23ff0: 09 00      nop
    08e23ff2: 03 64      mov	r0,r4
    08e23ff4: 05 d1      mov.l	0x8e2400c,r1	! ffeb2026  ; =0xffeb2026
    08e23ff6: 03 01      bsrf	r1  => CALL 0x8cd6020
    08e23ff8: 00 e5      mov	#0,r5
    08e23ffa: e3 6f      mov	r14,r15
    08e23ffc: 26 4f      lds.l	@r15+,pr
    08e23ffe: f6 6e      mov.l	@r15+,r14
    08e24000: 0b 00      rts
    08e24002: f6 6c      mov.l	@r15+,r12
    08e24004: 60 f1      fadd	fr6,fr1
    08e24006: 44 00      mov.b	r4,@(r0,r0)
    08e24008: 8e 29      mulu.w	r8,r9
    08e2400a: fe ff      fmac	fr0,fr15,fr15
    08e2400c: 26 20      mov.l	r2,@-r0
    08e2400e: eb ff      fmov	fr14,@-r15
    08e24010: e6 2f      mov.l	r14,@-r15
    08e24012: 22 4f      sts.l	pr,@-r15
    08e24014: f3 6e      mov	r15,r14
    08e24016: e3 6f      mov	r14,r15
    08e24018: 26 4f      lds.l	@r15+,pr
    08e2401a: 0b 00      rts
    08e2401c: f6 6e      mov.l	@r15+,r14
--- SteeringWheel (vt=0x9247320) slots=['0x8e30b2c', '0x8e30b8c', '0x8e1c750', '0x8e1c7b4', '0x8e1c830', '0x8e1c8a4', '0x8e1c918', '0x8de6c34', '0x8e2986c'] ---
  [slot2 @ 0x8e1c750]
    08e1c750: 86 2f      mov.l	r8,@-r15
    08e1c752: 96 2f      mov.l	r9,@-r15
    08e1c754: a6 2f      mov.l	r10,@-r15
    08e1c756: c6 2f      mov.l	r12,@-r15
    08e1c758: e6 2f      mov.l	r14,@-r15
    08e1c75a: 22 4f      sts.l	pr,@-r15
    08e1c75c: 10 c7      mova	0x8e1c7a0,r0
    08e1c75e: 10 dc      mov.l	0x8e1c7a0,r12	! 4569c4  ; =0x4569c4
    08e1c760: 0c 3c      add	r0,r12
    08e1c762: f3 6e      mov	r15,r14
    08e1c764: 0f d1      mov.l	0x8e1c7a4,r1	! fffca512  ; =0xfffca512
    08e1c766: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e1c768: 43 6a      mov	r4,r10
    08e1c76a: 08 20      tst	r0,r0
    08e1c76c: 10 8d      bt.s	0x8e1c790
    08e1c76e: 00 e0      mov	#0,r0
    08e1c770: a7 51      mov.l	@(28,r10),r1
    08e1c772: 18 21      tst	r1,r1
    08e1c774: 0c 89      bt	0x8e1c790
    08e1c776: 00 e9      mov	#0,r9
    08e1c778: 0b d0      mov.l	0x8e1c7a8,r0	! 14f0  ; =0x14f0
    08e1c77a: ce 08      mov.l	@(r0,r12),r8
    08e1c77c: 0b d1      mov.l	0x8e1c7ac,r1	! ffff365e  ; =0xffff365e
    08e1c77e: 03 01      bsrf	r1  => CALL 0x8e0fde0
    08e1c780: a3 64      mov	r10,r4
    08e1c782: 03 64      mov	r0,r4
    08e1c784: 70 74      add	#112,r4
    08e1c786: a3 65      mov	r10,r5
    08e1c788: 83 66      mov	r8,r6
    08e1c78a: 09 d1      mov.l	0x8e1c7b0,r1	! 88b0  ; =0x88b0
    08e1c78c: 03 01      bsrf	r1  => CALL 0x8e25040
    08e1c78e: 93 67      mov	r9,r7
    08e1c790: e3 6f      mov	r14,r15
    08e1c792: 26 4f      lds.l	@r15+,pr
    08e1c794: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e1c7b4]
    08e1c7b4: 86 2f      mov.l	r8,@-r15
    08e1c7b6: 96 2f      mov.l	r9,@-r15
    08e1c7b8: c6 2f      mov.l	r12,@-r15
    08e1c7ba: e6 2f      mov.l	r14,@-r15
    08e1c7bc: 22 4f      sts.l	pr,@-r15
    08e1c7be: 15 c7      mova	0x8e1c814,r0
    08e1c7c0: 14 dc      mov.l	0x8e1c814,r12	! 456950  ; =0x456950
    08e1c7c2: 0c 3c      add	r0,r12
    08e1c7c4: f3 6e      mov	r15,r14
    08e1c7c6: 47 51      mov.l	@(28,r4),r1
    08e1c7c8: 18 21      tst	r1,r1
    08e1c7ca: 18 8d      bt.s	0x8e1c7fe
    08e1c7cc: 43 69      mov	r4,r9
    08e1c7ce: 12 d1      mov.l	0x8e1c818,r1	! ffff360c  ; =0xffff360c
    08e1c7d0: 03 01      bsrf	r1  => CALL 0x8e0fde0
    08e1c7d2: 09 00      nop
    08e1c7d4: 03 62      mov	r0,r2
    08e1c7d6: 11 d1      mov.l	0x8e1c81c,r1	! 14f0  ; =0x14f0
    08e1c7d8: c3 60      mov	r12,r0
    08e1c7da: 1e 08      mov.l	@(r0,r1),r8
    08e1c7dc: 83 66      mov	r8,r6
    08e1c7de: 00 e7      mov	#0,r7
    08e1c7e0: 23 64      mov	r2,r4
    08e1c7e2: 70 74      add	#112,r4
    08e1c7e4: 0e d1      mov.l	0x8e1c820,r1	! fff5e1d2  ; =0xfff5e1d2
    08e1c7e6: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e1c7e8: 93 65      mov	r9,r5
    08e1c7ea: 0e d1      mov.l	0x8e1c824,r1	! ffff35f0  ; =0xffff35f0
    08e1c7ec: 03 01      bsrf	r1  => CALL 0x8e0fde0
    08e1c7ee: 93 64      mov	r9,r4
    08e1c7f0: 83 66      mov	r8,r6
    08e1c7f2: 00 e7      mov	#0,r7
    08e1c7f4: 03 64      mov	r0,r4
    08e1c7f6: 50 74      add	#80,r4
    08e1c7f8: 0b d1      mov.l	0x8e1c828,r1	! fff0a1d6  ; =0xfff0a1d6
  [slot6 @ 0x8e1c918]
    08e1c918: c6 2f      mov.l	r12,@-r15
    08e1c91a: e6 2f      mov.l	r14,@-r15
    08e1c91c: 22 4f      sts.l	pr,@-r15
    08e1c91e: 09 c7      mova	0x8e1c944,r0
    08e1c920: 08 dc      mov.l	0x8e1c944,r12	! 456820  ; =0x456820
    08e1c922: 0c 3c      add	r0,r12
    08e1c924: 47 51      mov.l	@(28,r4),r1
    08e1c926: 18 21      tst	r1,r1
    08e1c928: 06 8d      bt.s	0x8e1c938
    08e1c92a: f3 6e      mov	r15,r14
    08e1c92c: 06 d1      mov.l	0x8e1c948,r1	! ffff34ae  ; =0xffff34ae
    08e1c92e: 03 01      bsrf	r1  => CALL 0x8e0fde0
    08e1c930: 09 00      nop
    08e1c932: 06 d1      mov.l	0x8e1c94c,r1	! ffeba0b8  ; =0xffeba0b8
    08e1c934: 03 01      bsrf	r1  => CALL 0x8cd69f0
    08e1c936: 03 64      mov	r0,r4
    08e1c938: e3 6f      mov	r14,r15
    08e1c93a: 26 4f      lds.l	@r15+,pr
    08e1c93c: f6 6e      mov.l	@r15+,r14
    08e1c93e: 0b 00      rts
    08e1c940: f6 6c      mov.l	@r15+,r12
    08e1c942: 09 00      nop
    08e1c944: 20 68      mov.b	@r2,r8
    08e1c946: 45 00      mov.w	r4,@(r0,r0)
    08e1c948: ae 34      addc	r10,r4
    08e1c94a: ff ff      .word 0xffff
    08e1c94c: b8 a0      bra	0x8e1cac0
    08e1c94e: eb ff      fmov	fr14,@-r15
    08e1c950: e6 2f      mov.l	r14,@-r15
    08e1c952: 22 4f      sts.l	pr,@-r15
    08e1c954: f3 6e      mov	r15,r14
    08e1c956: e3 6f      mov	r14,r15
    08e1c958: 26 4f      lds.l	@r15+,pr
    08e1c95a: 0b 00      rts
    08e1c95c: f6 6e      mov.l	@r15+,r14
--- Gear (vt=0x9247664) slots=['0x8e2f304', '0x8e2f364', '0x8e212f8', '0x8e2135c', '0x8e213d8', '0x8e2144c', '0x8e214c0', '0x8de6c34', '0x8e28a64'] ---
  [slot2 @ 0x8e212f8]
    08e212f8: 86 2f      mov.l	r8,@-r15
    08e212fa: 96 2f      mov.l	r9,@-r15
    08e212fc: a6 2f      mov.l	r10,@-r15
    08e212fe: c6 2f      mov.l	r12,@-r15
    08e21300: e6 2f      mov.l	r14,@-r15
    08e21302: 22 4f      sts.l	pr,@-r15
    08e21304: 10 c7      mova	0x8e21348,r0
    08e21306: 10 dc      mov.l	0x8e21348,r12	! 451e1c  ; =0x451e1c
    08e21308: 0c 3c      add	r0,r12
    08e2130a: f3 6e      mov	r15,r14
    08e2130c: 0f d1      mov.l	0x8e2134c,r1	! fffc596a  ; =0xfffc596a
    08e2130e: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e21310: 43 6a      mov	r4,r10
    08e21312: 08 20      tst	r0,r0
    08e21314: 10 8d      bt.s	0x8e21338
    08e21316: 00 e0      mov	#0,r0
    08e21318: a7 51      mov.l	@(28,r10),r1
    08e2131a: 18 21      tst	r1,r1
    08e2131c: 0c 89      bt	0x8e21338
    08e2131e: 00 e9      mov	#0,r9
    08e21320: 0b d0      mov.l	0x8e21350,r0	! c190  ; =0xc190
    08e21322: ce 08      mov.l	@(r0,r12),r8
    08e21324: 0b d1      mov.l	0x8e21354,r1	! fffe8c7e  ; =0xfffe8c7e
    08e21326: 03 01      bsrf	r1  => CALL 0x8e09fa8
    08e21328: a3 64      mov	r10,r4
    08e2132a: 03 64      mov	r0,r4
    08e2132c: 70 74      add	#112,r4
    08e2132e: a3 65      mov	r10,r5
    08e21330: 83 66      mov	r8,r6
    08e21332: 09 d1      mov.l	0x8e21358,r1	! 4ae8  ; =0x4ae8
    08e21334: 03 01      bsrf	r1  => CALL 0x8e25e20
    08e21336: 93 67      mov	r9,r7
    08e21338: e3 6f      mov	r14,r15
    08e2133a: 26 4f      lds.l	@r15+,pr
    08e2133c: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e2135c]
    08e2135c: 86 2f      mov.l	r8,@-r15
    08e2135e: 96 2f      mov.l	r9,@-r15
    08e21360: c6 2f      mov.l	r12,@-r15
    08e21362: e6 2f      mov.l	r14,@-r15
    08e21364: 22 4f      sts.l	pr,@-r15
    08e21366: 15 c7      mova	0x8e213bc,r0
    08e21368: 14 dc      mov.l	0x8e213bc,r12	! 451da8  ; =0x451da8
    08e2136a: 0c 3c      add	r0,r12
    08e2136c: f3 6e      mov	r15,r14
    08e2136e: 47 51      mov.l	@(28,r4),r1
    08e21370: 18 21      tst	r1,r1
    08e21372: 18 8d      bt.s	0x8e213a6
    08e21374: 43 69      mov	r4,r9
    08e21376: 12 d1      mov.l	0x8e213c0,r1	! fffe8c2c  ; =0xfffe8c2c
    08e21378: 03 01      bsrf	r1  => CALL 0x8e09fa8
    08e2137a: 09 00      nop
    08e2137c: 03 62      mov	r0,r2
    08e2137e: 11 d1      mov.l	0x8e213c4,r1	! c190  ; =0xc190
    08e21380: c3 60      mov	r12,r0
    08e21382: 1e 08      mov.l	@(r0,r1),r8
    08e21384: 83 66      mov	r8,r6
    08e21386: 00 e7      mov	#0,r7
    08e21388: 23 64      mov	r2,r4
    08e2138a: 70 74      add	#112,r4
    08e2138c: 0e d1      mov.l	0x8e213c8,r1	! fff5962a  ; =0xfff5962a
    08e2138e: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e21390: 93 65      mov	r9,r5
    08e21392: 0e d1      mov.l	0x8e213cc,r1	! fffe8c10  ; =0xfffe8c10
    08e21394: 03 01      bsrf	r1  => CALL 0x8e09fa8
    08e21396: 93 64      mov	r9,r4
    08e21398: 83 66      mov	r8,r6
    08e2139a: 00 e7      mov	#0,r7
    08e2139c: 03 64      mov	r0,r4
    08e2139e: 50 74      add	#80,r4
    08e213a0: 0b d1      mov.l	0x8e213d0,r1	! fff0562e  ; =0xfff0562e
  [slot6 @ 0x8e214c0]
    08e214c0: c6 2f      mov.l	r12,@-r15
    08e214c2: e6 2f      mov.l	r14,@-r15
    08e214c4: 22 4f      sts.l	pr,@-r15
    08e214c6: 09 c7      mova	0x8e214ec,r0
    08e214c8: 08 dc      mov.l	0x8e214ec,r12	! 451c78  ; =0x451c78
    08e214ca: 0c 3c      add	r0,r12
    08e214cc: 47 51      mov.l	@(28,r4),r1
    08e214ce: 18 21      tst	r1,r1
    08e214d0: 06 8d      bt.s	0x8e214e0
    08e214d2: f3 6e      mov	r15,r14
    08e214d4: 06 d1      mov.l	0x8e214f0,r1	! fffe8ace  ; =0xfffe8ace
    08e214d6: 03 01      bsrf	r1  => CALL 0x8e09fa8
    08e214d8: 09 00      nop
    08e214da: 06 d1      mov.l	0x8e214f4,r1	! ffeb2c34  ; =0xffeb2c34
    08e214dc: 03 01      bsrf	r1  => CALL 0x8cd4114
    08e214de: 03 64      mov	r0,r4
    08e214e0: e3 6f      mov	r14,r15
    08e214e2: 26 4f      lds.l	@r15+,pr
    08e214e4: f6 6e      mov.l	@r15+,r14
    08e214e6: 0b 00      rts
    08e214e8: f6 6c      mov.l	@r15+,r12
    08e214ea: 09 00      nop
    08e214ec: 78 1c      mov.l	r7,@(32,r12)
    08e214ee: 45 00      mov.w	r4,@(r0,r0)
    08e214f0: ce 8a      .word 0x8ace
    08e214f2: fe ff      fmac	fr0,fr15,fr15
    08e214f4: 34 2c      mov.b	r3,@-r12
    08e214f6: eb ff      fmov	fr14,@-r15
    08e214f8: e6 2f      mov.l	r14,@-r15
    08e214fa: 22 4f      sts.l	pr,@-r15
    08e214fc: f3 6e      mov	r15,r14
    08e214fe: e3 6f      mov	r14,r15
    08e21500: 26 4f      lds.l	@r15+,pr
    08e21502: 0b 00      rts
    08e21504: f6 6e      mov.l	@r15+,r14
--- EngineTemp (vt=0x92476e8) slots=['0x8e2f124', '0x8e2f184', '0x8e21928', '0x8e2198c', '0x8e21a08', '0x8e21a7c', '0x8e21af0', '0x8e28868', '0x8e2873c'] ---
  [slot2 @ 0x8e21928]
    08e21928: 86 2f      mov.l	r8,@-r15
    08e2192a: 96 2f      mov.l	r9,@-r15
    08e2192c: a6 2f      mov.l	r10,@-r15
    08e2192e: c6 2f      mov.l	r12,@-r15
    08e21930: e6 2f      mov.l	r14,@-r15
    08e21932: 22 4f      sts.l	pr,@-r15
    08e21934: 10 c7      mova	0x8e21978,r0
    08e21936: 10 dc      mov.l	0x8e21978,r12	! 4517ec  ; =0x4517ec
    08e21938: 0c 3c      add	r0,r12
    08e2193a: f3 6e      mov	r15,r14
    08e2193c: 0f d1      mov.l	0x8e2197c,r1	! fffc533a  ; =0xfffc533a
    08e2193e: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e21940: 43 6a      mov	r4,r10
    08e21942: 08 20      tst	r0,r0
    08e21944: 10 8d      bt.s	0x8e21968
    08e21946: 00 e0      mov	#0,r0
    08e21948: a7 51      mov.l	@(28,r10),r1
    08e2194a: 18 21      tst	r1,r1
    08e2194c: 0c 89      bt	0x8e21968
    08e2194e: 00 e9      mov	#0,r9
    08e21950: 0b d0      mov.l	0x8e21980,r0	! d3b4  ; =0xd3b4
    08e21952: ce 08      mov.l	@(r0,r12),r8
    08e21954: 0b d1      mov.l	0x8e21984,r1	! fffe7e6e  ; =0xfffe7e6e
    08e21956: 03 01      bsrf	r1  => CALL 0x8e097c8
    08e21958: a3 64      mov	r10,r4
    08e2195a: 03 64      mov	r0,r4
    08e2195c: 70 74      add	#112,r4
    08e2195e: a3 65      mov	r10,r5
    08e21960: 83 66      mov	r8,r6
    08e21962: 09 d1      mov.l	0x8e21988,r1	! 45d8  ; =0x45d8
    08e21964: 03 01      bsrf	r1  => CALL 0x8e25f40
    08e21966: 93 67      mov	r9,r7
    08e21968: e3 6f      mov	r14,r15
    08e2196a: 26 4f      lds.l	@r15+,pr
    08e2196c: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e2198c]
    08e2198c: 86 2f      mov.l	r8,@-r15
    08e2198e: 96 2f      mov.l	r9,@-r15
    08e21990: c6 2f      mov.l	r12,@-r15
    08e21992: e6 2f      mov.l	r14,@-r15
    08e21994: 22 4f      sts.l	pr,@-r15
    08e21996: 15 c7      mova	0x8e219ec,r0
    08e21998: 14 dc      mov.l	0x8e219ec,r12	! 451778  ; =0x451778
    08e2199a: 0c 3c      add	r0,r12
    08e2199c: f3 6e      mov	r15,r14
    08e2199e: 47 51      mov.l	@(28,r4),r1
    08e219a0: 18 21      tst	r1,r1
    08e219a2: 18 8d      bt.s	0x8e219d6
    08e219a4: 43 69      mov	r4,r9
    08e219a6: 12 d1      mov.l	0x8e219f0,r1	! fffe7e1c  ; =0xfffe7e1c
    08e219a8: 03 01      bsrf	r1  => CALL 0x8e097c8
    08e219aa: 09 00      nop
    08e219ac: 03 62      mov	r0,r2
    08e219ae: 11 d1      mov.l	0x8e219f4,r1	! d3b4  ; =0xd3b4
    08e219b0: c3 60      mov	r12,r0
    08e219b2: 1e 08      mov.l	@(r0,r1),r8
    08e219b4: 83 66      mov	r8,r6
    08e219b6: 00 e7      mov	#0,r7
    08e219b8: 23 64      mov	r2,r4
    08e219ba: 70 74      add	#112,r4
    08e219bc: 0e d1      mov.l	0x8e219f8,r1	! fff58ffa  ; =0xfff58ffa
    08e219be: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e219c0: 93 65      mov	r9,r5
    08e219c2: 0e d1      mov.l	0x8e219fc,r1	! fffe7e00  ; =0xfffe7e00
    08e219c4: 03 01      bsrf	r1  => CALL 0x8e097c8
    08e219c6: 93 64      mov	r9,r4
    08e219c8: 83 66      mov	r8,r6
    08e219ca: 00 e7      mov	#0,r7
    08e219cc: 03 64      mov	r0,r4
    08e219ce: 50 74      add	#80,r4
    08e219d0: 0b d1      mov.l	0x8e21a00,r1	! fff04ffe  ; =0xfff04ffe
  [slot6 @ 0x8e21af0]
    08e21af0: c6 2f      mov.l	r12,@-r15
    08e21af2: e6 2f      mov.l	r14,@-r15
    08e21af4: 22 4f      sts.l	pr,@-r15
    08e21af6: 09 c7      mova	0x8e21b1c,r0
    08e21af8: 08 dc      mov.l	0x8e21b1c,r12	! 451648  ; =0x451648
    08e21afa: 0c 3c      add	r0,r12
    08e21afc: 47 51      mov.l	@(28,r4),r1
    08e21afe: 18 21      tst	r1,r1
    08e21b00: 06 8d      bt.s	0x8e21b10
    08e21b02: f3 6e      mov	r15,r14
    08e21b04: 06 d1      mov.l	0x8e21b20,r1	! fffe7cbe  ; =0xfffe7cbe
    08e21b06: 03 01      bsrf	r1  => CALL 0x8e097c8
    08e21b08: 09 00      nop
    08e21b0a: 06 d1      mov.l	0x8e21b24,r1	! ffebe7a4  ; =0xffebe7a4
    08e21b0c: 03 01      bsrf	r1  => CALL 0x8ce02b4
    08e21b0e: 03 64      mov	r0,r4
    08e21b10: e3 6f      mov	r14,r15
    08e21b12: 26 4f      lds.l	@r15+,pr
    08e21b14: f6 6e      mov.l	@r15+,r14
    08e21b16: 0b 00      rts
    08e21b18: f6 6c      mov.l	@r15+,r12
    08e21b1a: 09 00      nop
    08e21b1c: 48 16      mov.l	r4,@(32,r6)
    08e21b1e: 45 00      mov.w	r4,@(r0,r0)
    08e21b20: be 7c      add	#-66,r12
    08e21b22: fe ff      fmac	fr0,fr15,fr15
    08e21b24: a4 e7      mov	#-92,r7
    08e21b26: eb ff      fmov	fr14,@-r15
    08e21b28: e6 2f      mov.l	r14,@-r15
    08e21b2a: 22 4f      sts.l	pr,@-r15
    08e21b2c: f3 6e      mov	r15,r14
    08e21b2e: e3 6f      mov	r14,r15
    08e21b30: 26 4f      lds.l	@r15+,pr
    08e21b32: 0b 00      rts
    08e21b34: f6 6e      mov.l	@r15+,r14
--- EngineTorque (vt=0x92476bc) slots=['0x8e2f1c4', '0x8e2f224', '0x8e21718', '0x8e2177c', '0x8e217f8', '0x8e2186c', '0x8e218e0', '0x8de6c34', '0x8e288c0'] ---
  [slot2 @ 0x8e21718]
    08e21718: 86 2f      mov.l	r8,@-r15
    08e2171a: 96 2f      mov.l	r9,@-r15
    08e2171c: a6 2f      mov.l	r10,@-r15
    08e2171e: c6 2f      mov.l	r12,@-r15
    08e21720: e6 2f      mov.l	r14,@-r15
    08e21722: 22 4f      sts.l	pr,@-r15
    08e21724: 10 c7      mova	0x8e21768,r0
    08e21726: 10 dc      mov.l	0x8e21768,r12	! 4519fc  ; =0x4519fc
    08e21728: 0c 3c      add	r0,r12
    08e2172a: f3 6e      mov	r15,r14
    08e2172c: 0f d1      mov.l	0x8e2176c,r1	! fffc554a  ; =0xfffc554a
    08e2172e: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e21730: 43 6a      mov	r4,r10
    08e21732: 08 20      tst	r0,r0
    08e21734: 10 8d      bt.s	0x8e21758
    08e21736: 00 e0      mov	#0,r0
    08e21738: a7 51      mov.l	@(28,r10),r1
    08e2173a: 18 21      tst	r1,r1
    08e2173c: 0c 89      bt	0x8e21758
    08e2173e: 00 e9      mov	#0,r9
    08e21740: 0b d0      mov.l	0x8e21770,r0	! 8aa0  ; =0x8aa0
    08e21742: ce 08      mov.l	@(r0,r12),r8
    08e21744: 0b d1      mov.l	0x8e21774,r1	! fffe831e  ; =0xfffe831e
    08e21746: 03 01      bsrf	r1  => CALL 0x8e09a68
    08e21748: a3 64      mov	r10,r4
    08e2174a: 03 64      mov	r0,r4
    08e2174c: 70 74      add	#112,r4
    08e2174e: a3 65      mov	r10,r5
    08e21750: 83 66      mov	r8,r6
    08e21752: 09 d1      mov.l	0x8e21778,r1	! 4788  ; =0x4788
    08e21754: 03 01      bsrf	r1  => CALL 0x8e25ee0
    08e21756: 93 67      mov	r9,r7
    08e21758: e3 6f      mov	r14,r15
    08e2175a: 26 4f      lds.l	@r15+,pr
    08e2175c: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e2177c]
    08e2177c: 86 2f      mov.l	r8,@-r15
    08e2177e: 96 2f      mov.l	r9,@-r15
    08e21780: c6 2f      mov.l	r12,@-r15
    08e21782: e6 2f      mov.l	r14,@-r15
    08e21784: 22 4f      sts.l	pr,@-r15
    08e21786: 15 c7      mova	0x8e217dc,r0
    08e21788: 14 dc      mov.l	0x8e217dc,r12	! 451988  ; =0x451988
    08e2178a: 0c 3c      add	r0,r12
    08e2178c: f3 6e      mov	r15,r14
    08e2178e: 47 51      mov.l	@(28,r4),r1
    08e21790: 18 21      tst	r1,r1
    08e21792: 18 8d      bt.s	0x8e217c6
    08e21794: 43 69      mov	r4,r9
    08e21796: 12 d1      mov.l	0x8e217e0,r1	! fffe82cc  ; =0xfffe82cc
    08e21798: 03 01      bsrf	r1  => CALL 0x8e09a68
    08e2179a: 09 00      nop
    08e2179c: 03 62      mov	r0,r2
    08e2179e: 11 d1      mov.l	0x8e217e4,r1	! 8aa0  ; =0x8aa0
    08e217a0: c3 60      mov	r12,r0
    08e217a2: 1e 08      mov.l	@(r0,r1),r8
    08e217a4: 83 66      mov	r8,r6
    08e217a6: 00 e7      mov	#0,r7
    08e217a8: 23 64      mov	r2,r4
    08e217aa: 70 74      add	#112,r4
    08e217ac: 0e d1      mov.l	0x8e217e8,r1	! fff5920a  ; =0xfff5920a
    08e217ae: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e217b0: 93 65      mov	r9,r5
    08e217b2: 0e d1      mov.l	0x8e217ec,r1	! fffe82b0  ; =0xfffe82b0
    08e217b4: 03 01      bsrf	r1  => CALL 0x8e09a68
    08e217b6: 93 64      mov	r9,r4
    08e217b8: 83 66      mov	r8,r6
    08e217ba: 00 e7      mov	#0,r7
    08e217bc: 03 64      mov	r0,r4
    08e217be: 50 74      add	#80,r4
    08e217c0: 0b d1      mov.l	0x8e217f0,r1	! fff0520e  ; =0xfff0520e
  [slot6 @ 0x8e218e0]
    08e218e0: c6 2f      mov.l	r12,@-r15
    08e218e2: e6 2f      mov.l	r14,@-r15
    08e218e4: 22 4f      sts.l	pr,@-r15
    08e218e6: 09 c7      mova	0x8e2190c,r0
    08e218e8: 08 dc      mov.l	0x8e2190c,r12	! 451858  ; =0x451858
    08e218ea: 0c 3c      add	r0,r12
    08e218ec: 47 51      mov.l	@(28,r4),r1
    08e218ee: 18 21      tst	r1,r1
    08e218f0: 06 8d      bt.s	0x8e21900
    08e218f2: f3 6e      mov	r15,r14
    08e218f4: 06 d1      mov.l	0x8e21910,r1	! fffe816e  ; =0xfffe816e
    08e218f6: 03 01      bsrf	r1  => CALL 0x8e09a68
    08e218f8: 09 00      nop
    08e218fa: 06 d1      mov.l	0x8e21914,r1	! ffec0350  ; =0xffec0350
    08e218fc: 03 01      bsrf	r1  => CALL 0x8ce1c50
    08e218fe: 03 64      mov	r0,r4
    08e21900: e3 6f      mov	r14,r15
    08e21902: 26 4f      lds.l	@r15+,pr
    08e21904: f6 6e      mov.l	@r15+,r14
    08e21906: 0b 00      rts
    08e21908: f6 6c      mov.l	@r15+,r12
    08e2190a: 09 00      nop
    08e2190c: 58 18      mov.l	r5,@(32,r8)
    08e2190e: 45 00      mov.w	r4,@(r0,r0)
    08e21910: 6e 81      mov.w	r0,@(28,r6)
    08e21912: fe ff      fmac	fr0,fr15,fr15
    08e21914: 50 03      .word 0x0350
    08e21916: ec ff      fmov	fr14,fr15
    08e21918: e6 2f      mov.l	r14,@-r15
    08e2191a: 22 4f      sts.l	pr,@-r15
    08e2191c: f3 6e      mov	r15,r14
    08e2191e: e3 6f      mov	r14,r15
    08e21920: 26 4f      lds.l	@r15+,pr
    08e21922: 0b 00      rts
    08e21924: f6 6e      mov.l	@r15+,r14
--- EngineMaxTorque (vt=0x9247798) slots=['0x8e2eea4', '0x8e2ef04', '0x8e22168', '0x8e221cc', '0x8e22248', '0x8e222bc', '0x8e22330', '0x8e2844c', '0x8e283a4'] ---
  [slot2 @ 0x8e22168]
    08e22168: 86 2f      mov.l	r8,@-r15
    08e2216a: 96 2f      mov.l	r9,@-r15
    08e2216c: a6 2f      mov.l	r10,@-r15
    08e2216e: c6 2f      mov.l	r12,@-r15
    08e22170: e6 2f      mov.l	r14,@-r15
    08e22172: 22 4f      sts.l	pr,@-r15
    08e22174: 10 c7      mova	0x8e221b8,r0
    08e22176: 10 dc      mov.l	0x8e221b8,r12	! 450fac  ; =0x450fac
    08e22178: 0c 3c      add	r0,r12
    08e2217a: f3 6e      mov	r15,r14
    08e2217c: 0f d1      mov.l	0x8e221bc,r1	! fffc4afa  ; =0xfffc4afa
    08e2217e: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e22180: 43 6a      mov	r4,r10
    08e22182: 08 20      tst	r0,r0
    08e22184: 10 8d      bt.s	0x8e221a8
    08e22186: 00 e0      mov	#0,r0
    08e22188: a7 51      mov.l	@(28,r10),r1
    08e2218a: 18 21      tst	r1,r1
    08e2218c: 0c 89      bt	0x8e221a8
    08e2218e: 00 e9      mov	#0,r9
    08e22190: 0b d0      mov.l	0x8e221c0,r0	! 581c  ; =0x581c
    08e22192: ce 08      mov.l	@(r0,r12),r8
    08e22194: 0b d1      mov.l	0x8e221c4,r1	! fffe6bae  ; =0xfffe6bae
    08e22196: 03 01      bsrf	r1  => CALL 0x8e08d48
    08e22198: a3 64      mov	r10,r4
    08e2219a: 03 64      mov	r0,r4
    08e2219c: 70 74      add	#112,r4
    08e2219e: a3 65      mov	r10,r5
    08e221a0: 83 66      mov	r8,r6
    08e221a2: 09 d1      mov.l	0x8e221c8,r1	! 3f18  ; =0x3f18
    08e221a4: 03 01      bsrf	r1  => CALL 0x8e260c0
    08e221a6: 93 67      mov	r9,r7
    08e221a8: e3 6f      mov	r14,r15
    08e221aa: 26 4f      lds.l	@r15+,pr
    08e221ac: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e221cc]
    08e221cc: 86 2f      mov.l	r8,@-r15
    08e221ce: 96 2f      mov.l	r9,@-r15
    08e221d0: c6 2f      mov.l	r12,@-r15
    08e221d2: e6 2f      mov.l	r14,@-r15
    08e221d4: 22 4f      sts.l	pr,@-r15
    08e221d6: 15 c7      mova	0x8e2222c,r0
    08e221d8: 14 dc      mov.l	0x8e2222c,r12	! 450f38  ; =0x450f38
    08e221da: 0c 3c      add	r0,r12
    08e221dc: f3 6e      mov	r15,r14
    08e221de: 47 51      mov.l	@(28,r4),r1
    08e221e0: 18 21      tst	r1,r1
    08e221e2: 18 8d      bt.s	0x8e22216
    08e221e4: 43 69      mov	r4,r9
    08e221e6: 12 d1      mov.l	0x8e22230,r1	! fffe6b5c  ; =0xfffe6b5c
    08e221e8: 03 01      bsrf	r1  => CALL 0x8e08d48
    08e221ea: 09 00      nop
    08e221ec: 03 62      mov	r0,r2
    08e221ee: 11 d1      mov.l	0x8e22234,r1	! 581c  ; =0x581c
    08e221f0: c3 60      mov	r12,r0
    08e221f2: 1e 08      mov.l	@(r0,r1),r8
    08e221f4: 83 66      mov	r8,r6
    08e221f6: 00 e7      mov	#0,r7
    08e221f8: 23 64      mov	r2,r4
    08e221fa: 70 74      add	#112,r4
    08e221fc: 0e d1      mov.l	0x8e22238,r1	! fff587ba  ; =0xfff587ba
    08e221fe: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e22200: 93 65      mov	r9,r5
    08e22202: 0e d1      mov.l	0x8e2223c,r1	! fffe6b40  ; =0xfffe6b40
    08e22204: 03 01      bsrf	r1  => CALL 0x8e08d48
    08e22206: 93 64      mov	r9,r4
    08e22208: 83 66      mov	r8,r6
    08e2220a: 00 e7      mov	#0,r7
    08e2220c: 03 64      mov	r0,r4
    08e2220e: 50 74      add	#80,r4
    08e22210: 0b d1      mov.l	0x8e22240,r1	! fff047be  ; =0xfff047be
  [slot6 @ 0x8e22330]
    08e22330: c6 2f      mov.l	r12,@-r15
    08e22332: e6 2f      mov.l	r14,@-r15
    08e22334: 22 4f      sts.l	pr,@-r15
    08e22336: 09 c7      mova	0x8e2235c,r0
    08e22338: 08 dc      mov.l	0x8e2235c,r12	! 450e08  ; =0x450e08
    08e2233a: 0c 3c      add	r0,r12
    08e2233c: 47 51      mov.l	@(28,r4),r1
    08e2233e: 18 21      tst	r1,r1
    08e22340: 06 8d      bt.s	0x8e22350
    08e22342: f3 6e      mov	r15,r14
    08e22344: 06 d1      mov.l	0x8e22360,r1	! fffe69fe  ; =0xfffe69fe
    08e22346: 03 01      bsrf	r1  => CALL 0x8e08d48
    08e22348: 09 00      nop
    08e2234a: 06 d1      mov.l	0x8e22364,r1	! ffebfa6c  ; =0xffebfa6c
    08e2234c: 03 01      bsrf	r1  => CALL 0x8ce1dbc
    08e2234e: 03 64      mov	r0,r4
    08e22350: e3 6f      mov	r14,r15
    08e22352: 26 4f      lds.l	@r15+,pr
    08e22354: f6 6e      mov.l	@r15+,r14
    08e22356: 0b 00      rts
    08e22358: f6 6c      mov.l	@r15+,r12
    08e2235a: 09 00      nop
    08e2235c: 08 0e      .word 0x0e08
    08e2235e: 45 00      mov.w	r4,@(r0,r0)
    08e22360: fe 69      exts.b	r15,r9
    08e22362: fe ff      fmac	fr0,fr15,fr15
    08e22364: 6c fa      fmov	fr6,fr10
    08e22366: eb ff      fmov	fr14,@-r15
    08e22368: e6 2f      mov.l	r14,@-r15
    08e2236a: 22 4f      sts.l	pr,@-r15
    08e2236c: f3 6e      mov	r15,r14
    08e2236e: e3 6f      mov	r14,r15
    08e22370: 26 4f      lds.l	@r15+,pr
    08e22372: 0b 00      rts
    08e22374: f6 6e      mov.l	@r15+,r14
--- AccelPedal (vt=0x9247b34) slots=['0x8e2e62c', '0x8e2e68c', '0x8e23c00', '0x8e23c64', '0x8e23ce0', '0x8e23d54', '0x8e23dc8', '0x8e27298', '0x8e271d4'] ---
  [slot2 @ 0x8e23c00]
    08e23c00: 86 2f      mov.l	r8,@-r15
    08e23c02: 96 2f      mov.l	r9,@-r15
    08e23c04: a6 2f      mov.l	r10,@-r15
    08e23c06: c6 2f      mov.l	r12,@-r15
    08e23c08: e6 2f      mov.l	r14,@-r15
    08e23c0a: 22 4f      sts.l	pr,@-r15
    08e23c0c: 10 c7      mova	0x8e23c50,r0
    08e23c0e: 10 dc      mov.l	0x8e23c50,r12	! 44f514  ; =0x44f514
    08e23c10: 0c 3c      add	r0,r12
    08e23c12: f3 6e      mov	r15,r14
    08e23c14: 0f d1      mov.l	0x8e23c54,r1	! fffc3062  ; =0xfffc3062
    08e23c16: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e23c18: 43 6a      mov	r4,r10
    08e23c1a: 08 20      tst	r0,r0
    08e23c1c: 10 8d      bt.s	0x8e23c40
    08e23c1e: 00 e0      mov	#0,r0
    08e23c20: a7 51      mov.l	@(28,r10),r1
    08e23c22: 18 21      tst	r1,r1
    08e23c24: 0c 89      bt	0x8e23c40
    08e23c26: 00 e9      mov	#0,r9
    08e23c28: 0b d0      mov.l	0x8e23c58,r0	! 6e1c  ; =0x6e1c
    08e23c2a: ce 08      mov.l	@(r0,r12),r8
    08e23c2c: 0b d1      mov.l	0x8e23c5c,r1	! fffe2fee  ; =0xfffe2fee
    08e23c2e: 03 01      bsrf	r1  => CALL 0x8e06c20
    08e23c30: a3 64      mov	r10,r4
    08e23c32: 03 64      mov	r0,r4
    08e23c34: 70 74      add	#112,r4
    08e23c36: a3 65      mov	r10,r5
    08e23c38: 83 66      mov	r8,r6
    08e23c3a: 09 d1      mov.l	0x8e23c60,r1	! 2960  ; =0x2960
    08e23c3c: 03 01      bsrf	r1  => CALL 0x8e265a0
    08e23c3e: 93 67      mov	r9,r7
    08e23c40: e3 6f      mov	r14,r15
    08e23c42: 26 4f      lds.l	@r15+,pr
    08e23c44: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e23c64]
    08e23c64: 86 2f      mov.l	r8,@-r15
    08e23c66: 96 2f      mov.l	r9,@-r15
    08e23c68: c6 2f      mov.l	r12,@-r15
    08e23c6a: e6 2f      mov.l	r14,@-r15
    08e23c6c: 22 4f      sts.l	pr,@-r15
    08e23c6e: 15 c7      mova	0x8e23cc4,r0
    08e23c70: 14 dc      mov.l	0x8e23cc4,r12	! 44f4a0  ; =0x44f4a0
    08e23c72: 0c 3c      add	r0,r12
    08e23c74: f3 6e      mov	r15,r14
    08e23c76: 47 51      mov.l	@(28,r4),r1
    08e23c78: 18 21      tst	r1,r1
    08e23c7a: 18 8d      bt.s	0x8e23cae
    08e23c7c: 43 69      mov	r4,r9
    08e23c7e: 12 d1      mov.l	0x8e23cc8,r1	! fffe2f9c  ; =0xfffe2f9c
    08e23c80: 03 01      bsrf	r1  => CALL 0x8e06c20
    08e23c82: 09 00      nop
    08e23c84: 03 62      mov	r0,r2
    08e23c86: 11 d1      mov.l	0x8e23ccc,r1	! 6e1c  ; =0x6e1c
    08e23c88: c3 60      mov	r12,r0
    08e23c8a: 1e 08      mov.l	@(r0,r1),r8
    08e23c8c: 83 66      mov	r8,r6
    08e23c8e: 00 e7      mov	#0,r7
    08e23c90: 23 64      mov	r2,r4
    08e23c92: 70 74      add	#112,r4
    08e23c94: 0e d1      mov.l	0x8e23cd0,r1	! fff56d22  ; =0xfff56d22
    08e23c96: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e23c98: 93 65      mov	r9,r5
    08e23c9a: 0e d1      mov.l	0x8e23cd4,r1	! fffe2f80  ; =0xfffe2f80
    08e23c9c: 03 01      bsrf	r1  => CALL 0x8e06c20
    08e23c9e: 93 64      mov	r9,r4
    08e23ca0: 83 66      mov	r8,r6
    08e23ca2: 00 e7      mov	#0,r7
    08e23ca4: 03 64      mov	r0,r4
    08e23ca6: 50 74      add	#80,r4
    08e23ca8: 0b d1      mov.l	0x8e23cd8,r1	! fff02d26  ; =0xfff02d26
  [slot6 @ 0x8e23dc8]
    08e23dc8: c6 2f      mov.l	r12,@-r15
    08e23dca: e6 2f      mov.l	r14,@-r15
    08e23dcc: 22 4f      sts.l	pr,@-r15
    08e23dce: 09 c7      mova	0x8e23df4,r0
    08e23dd0: 08 dc      mov.l	0x8e23df4,r12	! 44f370  ; =0x44f370
    08e23dd2: 0c 3c      add	r0,r12
    08e23dd4: 47 51      mov.l	@(28,r4),r1
    08e23dd6: 18 21      tst	r1,r1
    08e23dd8: 06 8d      bt.s	0x8e23de8
    08e23dda: f3 6e      mov	r15,r14
    08e23ddc: 06 d1      mov.l	0x8e23df8,r1	! fffe2e3e  ; =0xfffe2e3e
    08e23dde: 03 01      bsrf	r1  => CALL 0x8e06c20
    08e23de0: 09 00      nop
    08e23de2: 06 d1      mov.l	0x8e23dfc,r1	! ffebc644  ; =0xffebc644
    08e23de4: 03 01      bsrf	r1  => CALL 0x8ce042c
    08e23de6: 03 64      mov	r0,r4
    08e23de8: e3 6f      mov	r14,r15
    08e23dea: 26 4f      lds.l	@r15+,pr
    08e23dec: f6 6e      mov.l	@r15+,r14
    08e23dee: 0b 00      rts
    08e23df0: f6 6c      mov.l	@r15+,r12
    08e23df2: 09 00      nop
    08e23df4: 70 f3      fadd	fr7,fr3
    08e23df6: 44 00      mov.b	r4,@(r0,r0)
    08e23df8: 3e 2e      mulu.w	r3,r14
    08e23dfa: fe ff      fmac	fr0,fr15,fr15
    08e23dfc: 44 c6      mov.l	@(272,gbr),r0
    08e23dfe: eb ff      fmov	fr14,@-r15
    08e23e00: e6 2f      mov.l	r14,@-r15
    08e23e02: 22 4f      sts.l	pr,@-r15
    08e23e04: f3 6e      mov	r15,r14
    08e23e06: e3 6f      mov	r14,r15
    08e23e08: 26 4f      lds.l	@r15+,pr
    08e23e0a: 0b 00      rts
    08e23e0c: f6 6e      mov.l	@r15+,r14
--- BrakePressure (vt=0x9247ab0) slots=['0x8e2e80c', '0x8e2e86c', '0x8e235d0', '0x8e23634', '0x8e236b0', '0x8e23724', '0x8e23798', '0x8de6c34', '0x8e274e0'] ---
  [slot2 @ 0x8e235d0]
    08e235d0: 86 2f      mov.l	r8,@-r15
    08e235d2: 96 2f      mov.l	r9,@-r15
    08e235d4: a6 2f      mov.l	r10,@-r15
    08e235d6: c6 2f      mov.l	r12,@-r15
    08e235d8: e6 2f      mov.l	r14,@-r15
    08e235da: 22 4f      sts.l	pr,@-r15
    08e235dc: 10 c7      mova	0x8e23620,r0
    08e235de: 10 dc      mov.l	0x8e23620,r12	! 44fb44  ; =0x44fb44
    08e235e0: 0c 3c      add	r0,r12
    08e235e2: f3 6e      mov	r15,r14
    08e235e4: 0f d1      mov.l	0x8e23624,r1	! fffc3692  ; =0xfffc3692
    08e235e6: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e235e8: 43 6a      mov	r4,r10
    08e235ea: 08 20      tst	r0,r0
    08e235ec: 10 8d      bt.s	0x8e23610
    08e235ee: 00 e0      mov	#0,r0
    08e235f0: a7 51      mov.l	@(28,r10),r1
    08e235f2: 18 21      tst	r1,r1
    08e235f4: 0c 89      bt	0x8e23610
    08e235f6: 00 e9      mov	#0,r9
    08e235f8: 0b d0      mov.l	0x8e23628,r0	! be2c  ; =0xbe2c
    08e235fa: ce 08      mov.l	@(r0,r12),r8
    08e235fc: 0b d1      mov.l	0x8e2362c,r1	! fffe3dfe  ; =0xfffe3dfe
    08e235fe: 03 01      bsrf	r1  => CALL 0x8e07400
    08e23600: a3 64      mov	r10,r4
    08e23602: 03 64      mov	r0,r4
    08e23604: 70 74      add	#112,r4
    08e23606: a3 65      mov	r10,r5
    08e23608: 83 66      mov	r8,r6
    08e2360a: 09 d1      mov.l	0x8e23630,r1	! 2e70  ; =0x2e70
    08e2360c: 03 01      bsrf	r1  => CALL 0x8e26480
    08e2360e: 93 67      mov	r9,r7
    08e23610: e3 6f      mov	r14,r15
    08e23612: 26 4f      lds.l	@r15+,pr
    08e23614: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e23634]
    08e23634: 86 2f      mov.l	r8,@-r15
    08e23636: 96 2f      mov.l	r9,@-r15
    08e23638: c6 2f      mov.l	r12,@-r15
    08e2363a: e6 2f      mov.l	r14,@-r15
    08e2363c: 22 4f      sts.l	pr,@-r15
    08e2363e: 15 c7      mova	0x8e23694,r0
    08e23640: 14 dc      mov.l	0x8e23694,r12	! 44fad0  ; =0x44fad0
    08e23642: 0c 3c      add	r0,r12
    08e23644: f3 6e      mov	r15,r14
    08e23646: 47 51      mov.l	@(28,r4),r1
    08e23648: 18 21      tst	r1,r1
    08e2364a: 18 8d      bt.s	0x8e2367e
    08e2364c: 43 69      mov	r4,r9
    08e2364e: 12 d1      mov.l	0x8e23698,r1	! fffe3dac  ; =0xfffe3dac
    08e23650: 03 01      bsrf	r1  => CALL 0x8e07400
    08e23652: 09 00      nop
    08e23654: 03 62      mov	r0,r2
    08e23656: 11 d1      mov.l	0x8e2369c,r1	! be2c  ; =0xbe2c
    08e23658: c3 60      mov	r12,r0
    08e2365a: 1e 08      mov.l	@(r0,r1),r8
    08e2365c: 83 66      mov	r8,r6
    08e2365e: 00 e7      mov	#0,r7
    08e23660: 23 64      mov	r2,r4
    08e23662: 70 74      add	#112,r4
    08e23664: 0e d1      mov.l	0x8e236a0,r1	! fff57352  ; =0xfff57352
    08e23666: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e23668: 93 65      mov	r9,r5
    08e2366a: 0e d1      mov.l	0x8e236a4,r1	! fffe3d90  ; =0xfffe3d90
    08e2366c: 03 01      bsrf	r1  => CALL 0x8e07400
    08e2366e: 93 64      mov	r9,r4
    08e23670: 83 66      mov	r8,r6
    08e23672: 00 e7      mov	#0,r7
    08e23674: 03 64      mov	r0,r4
    08e23676: 50 74      add	#80,r4
    08e23678: 0b d1      mov.l	0x8e236a8,r1	! fff03356  ; =0xfff03356
  [slot6 @ 0x8e23798]
    08e23798: c6 2f      mov.l	r12,@-r15
    08e2379a: e6 2f      mov.l	r14,@-r15
    08e2379c: 22 4f      sts.l	pr,@-r15
    08e2379e: 09 c7      mova	0x8e237c4,r0
    08e237a0: 08 dc      mov.l	0x8e237c4,r12	! 44f9a0  ; =0x44f9a0
    08e237a2: 0c 3c      add	r0,r12
    08e237a4: 47 51      mov.l	@(28,r4),r1
    08e237a6: 18 21      tst	r1,r1
    08e237a8: 06 8d      bt.s	0x8e237b8
    08e237aa: f3 6e      mov	r15,r14
    08e237ac: 06 d1      mov.l	0x8e237c8,r1	! fffe3c4e  ; =0xfffe3c4e
    08e237ae: 03 01      bsrf	r1  => CALL 0x8e07400
    08e237b0: 09 00      nop
    08e237b2: 06 d1      mov.l	0x8e237cc,r1	! ffebe9c8  ; =0xffebe9c8
    08e237b4: 03 01      bsrf	r1  => CALL 0x8ce2180
    08e237b6: 03 64      mov	r0,r4
    08e237b8: e3 6f      mov	r14,r15
    08e237ba: 26 4f      lds.l	@r15+,pr
    08e237bc: f6 6e      mov.l	@r15+,r14
    08e237be: 0b 00      rts
    08e237c0: f6 6c      mov.l	@r15+,r12
    08e237c2: 09 00      nop
    08e237c4: a0 f9      fadd	fr10,fr9
    08e237c6: 44 00      mov.b	r4,@(r0,r0)
    08e237c8: 4e 3c      addc	r4,r12
    08e237ca: fe ff      fmac	fr0,fr15,fr15
    08e237cc: c8 e9      mov	#-56,r9
    08e237ce: eb ff      fmov	fr14,@-r15
    08e237d0: e6 2f      mov.l	r14,@-r15
    08e237d2: 22 4f      sts.l	pr,@-r15
    08e237d4: f3 6e      mov	r15,r14
    08e237d6: e3 6f      mov	r14,r15
    08e237d8: 26 4f      lds.l	@r15+,pr
    08e237da: 0b 00      rts
    08e237dc: f6 6e      mov.l	@r15+,r14
--- EngineRPM (vt=0x9247740) slots=['0x8e2efe4', '0x8e2f044', '0x8e21d48', '0x8e21dac', '0x8e21e28', '0x8e21e9c', '0x8e21f10', '0x8e28648', '0x8e2859c'] ---
  [slot2 @ 0x8e21d48]
    08e21d48: 86 2f      mov.l	r8,@-r15
    08e21d4a: 96 2f      mov.l	r9,@-r15
    08e21d4c: a6 2f      mov.l	r10,@-r15
    08e21d4e: c6 2f      mov.l	r12,@-r15
    08e21d50: e6 2f      mov.l	r14,@-r15
    08e21d52: 22 4f      sts.l	pr,@-r15
    08e21d54: 10 c7      mova	0x8e21d98,r0
    08e21d56: 10 dc      mov.l	0x8e21d98,r12	! 4513cc  ; =0x4513cc
    08e21d58: 0c 3c      add	r0,r12
    08e21d5a: f3 6e      mov	r15,r14
    08e21d5c: 0f d1      mov.l	0x8e21d9c,r1	! fffc4f1a  ; =0xfffc4f1a
    08e21d5e: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e21d60: 43 6a      mov	r4,r10
    08e21d62: 08 20      tst	r0,r0
    08e21d64: 10 8d      bt.s	0x8e21d88
    08e21d66: 00 e0      mov	#0,r0
    08e21d68: a7 51      mov.l	@(28,r10),r1
    08e21d6a: 18 21      tst	r1,r1
    08e21d6c: 0c 89      bt	0x8e21d88
    08e21d6e: 00 e9      mov	#0,r9
    08e21d70: 0b d0      mov.l	0x8e21da0,r0	! 9d58  ; =0x9d58
    08e21d72: ce 08      mov.l	@(r0,r12),r8
    08e21d74: 0b d1      mov.l	0x8e21da4,r1	! fffe750e  ; =0xfffe750e
    08e21d76: 03 01      bsrf	r1  => CALL 0x8e09288
    08e21d78: a3 64      mov	r10,r4
    08e21d7a: 03 64      mov	r0,r4
    08e21d7c: 70 74      add	#112,r4
    08e21d7e: a3 65      mov	r10,r5
    08e21d80: 83 66      mov	r8,r6
    08e21d82: 09 d1      mov.l	0x8e21da8,r1	! 4278  ; =0x4278
    08e21d84: 03 01      bsrf	r1  => CALL 0x8e26000
    08e21d86: 93 67      mov	r9,r7
    08e21d88: e3 6f      mov	r14,r15
    08e21d8a: 26 4f      lds.l	@r15+,pr
    08e21d8c: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e21dac]
    08e21dac: 86 2f      mov.l	r8,@-r15
    08e21dae: 96 2f      mov.l	r9,@-r15
    08e21db0: c6 2f      mov.l	r12,@-r15
    08e21db2: e6 2f      mov.l	r14,@-r15
    08e21db4: 22 4f      sts.l	pr,@-r15
    08e21db6: 15 c7      mova	0x8e21e0c,r0
    08e21db8: 14 dc      mov.l	0x8e21e0c,r12	! 451358  ; =0x451358
    08e21dba: 0c 3c      add	r0,r12
    08e21dbc: f3 6e      mov	r15,r14
    08e21dbe: 47 51      mov.l	@(28,r4),r1
    08e21dc0: 18 21      tst	r1,r1
    08e21dc2: 18 8d      bt.s	0x8e21df6
    08e21dc4: 43 69      mov	r4,r9
    08e21dc6: 12 d1      mov.l	0x8e21e10,r1	! fffe74bc  ; =0xfffe74bc
    08e21dc8: 03 01      bsrf	r1  => CALL 0x8e09288
    08e21dca: 09 00      nop
    08e21dcc: 03 62      mov	r0,r2
    08e21dce: 11 d1      mov.l	0x8e21e14,r1	! 9d58  ; =0x9d58
    08e21dd0: c3 60      mov	r12,r0
    08e21dd2: 1e 08      mov.l	@(r0,r1),r8
    08e21dd4: 83 66      mov	r8,r6
    08e21dd6: 00 e7      mov	#0,r7
    08e21dd8: 23 64      mov	r2,r4
    08e21dda: 70 74      add	#112,r4
    08e21ddc: 0e d1      mov.l	0x8e21e18,r1	! fff58bda  ; =0xfff58bda
    08e21dde: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e21de0: 93 65      mov	r9,r5
    08e21de2: 0e d1      mov.l	0x8e21e1c,r1	! fffe74a0  ; =0xfffe74a0
    08e21de4: 03 01      bsrf	r1  => CALL 0x8e09288
    08e21de6: 93 64      mov	r9,r4
    08e21de8: 83 66      mov	r8,r6
    08e21dea: 00 e7      mov	#0,r7
    08e21dec: 03 64      mov	r0,r4
    08e21dee: 50 74      add	#80,r4
    08e21df0: 0b d1      mov.l	0x8e21e20,r1	! fff04bde  ; =0xfff04bde
  [slot6 @ 0x8e21f10]
    08e21f10: c6 2f      mov.l	r12,@-r15
    08e21f12: e6 2f      mov.l	r14,@-r15
    08e21f14: 22 4f      sts.l	pr,@-r15
    08e21f16: 09 c7      mova	0x8e21f3c,r0
    08e21f18: 08 dc      mov.l	0x8e21f3c,r12	! 451228  ; =0x451228
    08e21f1a: 0c 3c      add	r0,r12
    08e21f1c: 47 51      mov.l	@(28,r4),r1
    08e21f1e: 18 21      tst	r1,r1
    08e21f20: 06 8d      bt.s	0x8e21f30
    08e21f22: f3 6e      mov	r15,r14
    08e21f24: 06 d1      mov.l	0x8e21f40,r1	! fffe735e  ; =0xfffe735e
    08e21f26: 03 01      bsrf	r1  => CALL 0x8e09288
    08e21f28: 09 00      nop
    08e21f2a: 06 d1      mov.l	0x8e21f44,r1	! ffebed9c  ; =0xffebed9c
    08e21f2c: 03 01      bsrf	r1  => CALL 0x8ce0ccc
    08e21f2e: 03 64      mov	r0,r4
    08e21f30: e3 6f      mov	r14,r15
    08e21f32: 26 4f      lds.l	@r15+,pr
    08e21f34: f6 6e      mov.l	@r15+,r14
    08e21f36: 0b 00      rts
    08e21f38: f6 6c      mov.l	@r15+,r12
    08e21f3a: 09 00      nop
    08e21f3c: 28 12      mov.l	r2,@(32,r2)
    08e21f3e: 45 00      mov.w	r4,@(r0,r0)
    08e21f40: 5e 73      add	#94,r3
    08e21f42: fe ff      fmac	fr0,fr15,fr15
    08e21f44: 9c ed      mov	#-100,r13
    08e21f46: eb ff      fmov	fr14,@-r15
    08e21f48: e6 2f      mov.l	r14,@-r15
    08e21f4a: 22 4f      sts.l	pr,@-r15
    08e21f4c: f3 6e      mov	r15,r14
    08e21f4e: e3 6f      mov	r14,r15
    08e21f50: 26 4f      lds.l	@r15+,pr
    08e21f52: 0b 00      rts
    08e21f54: f6 6e      mov.l	@r15+,r14
--- TirePressure (vt=0x9247270) slots=['0x8e3007c', '0x8e300dc', '0x8e1e7e0', '0x8e1e844', '0x8e1e8c0', '0x8e1e934', '0x8e1e9a8', '0x8de6c34', '0x8e29d14'] ---
  [slot2 @ 0x8e1e7e0]
    08e1e7e0: 86 2f      mov.l	r8,@-r15
    08e1e7e2: 96 2f      mov.l	r9,@-r15
    08e1e7e4: a6 2f      mov.l	r10,@-r15
    08e1e7e6: c6 2f      mov.l	r12,@-r15
    08e1e7e8: e6 2f      mov.l	r14,@-r15
    08e1e7ea: 22 4f      sts.l	pr,@-r15
    08e1e7ec: 10 c7      mova	0x8e1e830,r0
    08e1e7ee: 10 dc      mov.l	0x8e1e830,r12	! 454934  ; =0x454934
    08e1e7f0: 0c 3c      add	r0,r12
    08e1e7f2: f3 6e      mov	r15,r14
    08e1e7f4: 0f d1      mov.l	0x8e1e834,r1	! fffc8482  ; =0xfffc8482
    08e1e7f6: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e1e7f8: 43 6a      mov	r4,r10
    08e1e7fa: 08 20      tst	r0,r0
    08e1e7fc: 10 8d      bt.s	0x8e1e820
    08e1e7fe: 00 e0      mov	#0,r0
    08e1e800: a7 51      mov.l	@(28,r10),r1
    08e1e802: 18 21      tst	r1,r1
    08e1e804: 0c 89      bt	0x8e1e820
    08e1e806: 00 e9      mov	#0,r9
    08e1e808: 0b d0      mov.l	0x8e1e838,r0	! 6b84  ; =0x6b84
    08e1e80a: ce 08      mov.l	@(r0,r12),r8
    08e1e80c: 0b d1      mov.l	0x8e1e83c,r1	! fffeedbe  ; =0xfffeedbe
    08e1e80e: 03 01      bsrf	r1  => CALL 0x8e0d5d0
    08e1e810: a3 64      mov	r10,r4
    08e1e812: 03 64      mov	r0,r4
    08e1e814: 70 74      add	#112,r4
    08e1e816: a3 65      mov	r10,r5
    08e1e818: 83 66      mov	r8,r6
    08e1e81a: 09 d1      mov.l	0x8e1e840,r1	! 6e20  ; =0x6e20
    08e1e81c: 03 01      bsrf	r1  => CALL 0x8e25640
    08e1e81e: 93 67      mov	r9,r7
    08e1e820: e3 6f      mov	r14,r15
    08e1e822: 26 4f      lds.l	@r15+,pr
    08e1e824: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e1e844]
    08e1e844: 86 2f      mov.l	r8,@-r15
    08e1e846: 96 2f      mov.l	r9,@-r15
    08e1e848: c6 2f      mov.l	r12,@-r15
    08e1e84a: e6 2f      mov.l	r14,@-r15
    08e1e84c: 22 4f      sts.l	pr,@-r15
    08e1e84e: 15 c7      mova	0x8e1e8a4,r0
    08e1e850: 14 dc      mov.l	0x8e1e8a4,r12	! 4548c0  ; =0x4548c0
    08e1e852: 0c 3c      add	r0,r12
    08e1e854: f3 6e      mov	r15,r14
    08e1e856: 47 51      mov.l	@(28,r4),r1
    08e1e858: 18 21      tst	r1,r1
    08e1e85a: 18 8d      bt.s	0x8e1e88e
    08e1e85c: 43 69      mov	r4,r9
    08e1e85e: 12 d1      mov.l	0x8e1e8a8,r1	! fffeed6c  ; =0xfffeed6c
    08e1e860: 03 01      bsrf	r1  => CALL 0x8e0d5d0
    08e1e862: 09 00      nop
    08e1e864: 03 62      mov	r0,r2
    08e1e866: 11 d1      mov.l	0x8e1e8ac,r1	! 6b84  ; =0x6b84
    08e1e868: c3 60      mov	r12,r0
    08e1e86a: 1e 08      mov.l	@(r0,r1),r8
    08e1e86c: 83 66      mov	r8,r6
    08e1e86e: 00 e7      mov	#0,r7
    08e1e870: 23 64      mov	r2,r4
    08e1e872: 70 74      add	#112,r4
    08e1e874: 0e d1      mov.l	0x8e1e8b0,r1	! fff5c142  ; =0xfff5c142
    08e1e876: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e1e878: 93 65      mov	r9,r5
    08e1e87a: 0e d1      mov.l	0x8e1e8b4,r1	! fffeed50  ; =0xfffeed50
    08e1e87c: 03 01      bsrf	r1  => CALL 0x8e0d5d0
    08e1e87e: 93 64      mov	r9,r4
    08e1e880: 83 66      mov	r8,r6
    08e1e882: 00 e7      mov	#0,r7
    08e1e884: 03 64      mov	r0,r4
    08e1e886: 50 74      add	#80,r4
    08e1e888: 0b d1      mov.l	0x8e1e8b8,r1	! fff08146  ; =0xfff08146
  [slot6 @ 0x8e1e9a8]
    08e1e9a8: c6 2f      mov.l	r12,@-r15
    08e1e9aa: e6 2f      mov.l	r14,@-r15
    08e1e9ac: 22 4f      sts.l	pr,@-r15
    08e1e9ae: 09 c7      mova	0x8e1e9d4,r0
    08e1e9b0: 08 dc      mov.l	0x8e1e9d4,r12	! 454790  ; =0x454790
    08e1e9b2: 0c 3c      add	r0,r12
    08e1e9b4: 47 51      mov.l	@(28,r4),r1
    08e1e9b6: 18 21      tst	r1,r1
    08e1e9b8: 06 8d      bt.s	0x8e1e9c8
    08e1e9ba: f3 6e      mov	r15,r14
    08e1e9bc: 06 d1      mov.l	0x8e1e9d8,r1	! fffeec0e  ; =0xfffeec0e
    08e1e9be: 03 01      bsrf	r1  => CALL 0x8e0d5d0
    08e1e9c0: 09 00      nop
    08e1e9c2: 06 d1      mov.l	0x8e1e9dc,r1	! ffeb9ab8  ; =0xffeb9ab8
    08e1e9c4: 03 01      bsrf	r1  => CALL 0x8cd8480
    08e1e9c6: 03 64      mov	r0,r4
    08e1e9c8: e3 6f      mov	r14,r15
    08e1e9ca: 26 4f      lds.l	@r15+,pr
    08e1e9cc: f6 6e      mov.l	@r15+,r14
    08e1e9ce: 0b 00      rts
    08e1e9d0: f6 6c      mov.l	@r15+,r12
    08e1e9d2: 09 00      nop
    08e1e9d4: 90 47      .word 0x4790
    08e1e9d6: 45 00      mov.w	r4,@(r0,r0)
    08e1e9d8: 0e ec      mov	#14,r12
    08e1e9da: fe ff      fmac	fr0,fr15,fr15
    08e1e9dc: b8 9a      mov.w	0x8e1eb50,r10  ; =20258 (0x4f22)
    08e1e9de: eb ff      fmov	fr14,@-r15
    08e1e9e0: e6 2f      mov.l	r14,@-r15
    08e1e9e2: 22 4f      sts.l	pr,@-r15
    08e1e9e4: f3 6e      mov	r15,r14
    08e1e9e6: e3 6f      mov	r14,r15
    08e1e9e8: 26 4f      lds.l	@r15+,pr
    08e1e9ea: 0b 00      rts
    08e1e9ec: f6 6e      mov.l	@r15+,r14
--- BrakeContact (vt=0x9247adc) slots=['0x8e2e76c', '0x8e2e7cc', '0x8e237e0', '0x8e23844', '0x8e238c0', '0x8e23934', '0x8e239a8', '0x8e27488', '0x8e273ec'] ---
  [slot2 @ 0x8e237e0]
    08e237e0: 86 2f      mov.l	r8,@-r15
    08e237e2: 96 2f      mov.l	r9,@-r15
    08e237e4: a6 2f      mov.l	r10,@-r15
    08e237e6: c6 2f      mov.l	r12,@-r15
    08e237e8: e6 2f      mov.l	r14,@-r15
    08e237ea: 22 4f      sts.l	pr,@-r15
    08e237ec: 10 c7      mova	0x8e23830,r0
    08e237ee: 10 dc      mov.l	0x8e23830,r12	! 44f934  ; =0x44f934
    08e237f0: 0c 3c      add	r0,r12
    08e237f2: f3 6e      mov	r15,r14
    08e237f4: 0f d1      mov.l	0x8e23834,r1	! fffc3482  ; =0xfffc3482
    08e237f6: 03 01      bsrf	r1  => CALL 0x8de6c7c
    08e237f8: 43 6a      mov	r4,r10
    08e237fa: 08 20      tst	r0,r0
    08e237fc: 10 8d      bt.s	0x8e23820
    08e237fe: 00 e0      mov	#0,r0
    08e23800: a7 51      mov.l	@(28,r10),r1
    08e23802: 18 21      tst	r1,r1
    08e23804: 0c 89      bt	0x8e23820
    08e23806: 00 e9      mov	#0,r9
    08e23808: 0b d0      mov.l	0x8e23838,r0	! 103d8  ; =0x103d8
    08e2380a: ce 08      mov.l	@(r0,r12),r8
    08e2380c: 0b d1      mov.l	0x8e2383c,r1	! fffe394e  ; =0xfffe394e
    08e2380e: 03 01      bsrf	r1  => CALL 0x8e07160
    08e23810: a3 64      mov	r10,r4
    08e23812: 03 64      mov	r0,r4
    08e23814: 70 74      add	#112,r4
    08e23816: a3 65      mov	r10,r5
    08e23818: 83 66      mov	r8,r6
    08e2381a: 09 d1      mov.l	0x8e23840,r1	! 2cc0  ; =0x2cc0
    08e2381c: 03 01      bsrf	r1  => CALL 0x8e264e0
    08e2381e: 93 67      mov	r9,r7
    08e23820: e3 6f      mov	r14,r15
    08e23822: 26 4f      lds.l	@r15+,pr
    08e23824: f6 6e      mov.l	@r15+,r14
  [slot3 @ 0x8e23844]
    08e23844: 86 2f      mov.l	r8,@-r15
    08e23846: 96 2f      mov.l	r9,@-r15
    08e23848: c6 2f      mov.l	r12,@-r15
    08e2384a: e6 2f      mov.l	r14,@-r15
    08e2384c: 22 4f      sts.l	pr,@-r15
    08e2384e: 15 c7      mova	0x8e238a4,r0
    08e23850: 14 dc      mov.l	0x8e238a4,r12	! 44f8c0  ; =0x44f8c0
    08e23852: 0c 3c      add	r0,r12
    08e23854: f3 6e      mov	r15,r14
    08e23856: 47 51      mov.l	@(28,r4),r1
    08e23858: 18 21      tst	r1,r1
    08e2385a: 18 8d      bt.s	0x8e2388e
    08e2385c: 43 69      mov	r4,r9
    08e2385e: 12 d1      mov.l	0x8e238a8,r1	! fffe38fc  ; =0xfffe38fc
    08e23860: 03 01      bsrf	r1  => CALL 0x8e07160
    08e23862: 09 00      nop
    08e23864: 03 62      mov	r0,r2
    08e23866: 11 d1      mov.l	0x8e238ac,r1	! 103d8  ; =0x103d8
    08e23868: c3 60      mov	r12,r0
    08e2386a: 1e 08      mov.l	@(r0,r1),r8
    08e2386c: 83 66      mov	r8,r6
    08e2386e: 00 e7      mov	#0,r7
    08e23870: 23 64      mov	r2,r4
    08e23872: 70 74      add	#112,r4
    08e23874: 0e d1      mov.l	0x8e238b0,r1	! fff57142  ; =0xfff57142
    08e23876: 03 01      bsrf	r1  => CALL 0x8d7a9bc
    08e23878: 93 65      mov	r9,r5
    08e2387a: 0e d1      mov.l	0x8e238b4,r1	! fffe38e0  ; =0xfffe38e0
    08e2387c: 03 01      bsrf	r1  => CALL 0x8e07160
    08e2387e: 93 64      mov	r9,r4
    08e23880: 83 66      mov	r8,r6
    08e23882: 00 e7      mov	#0,r7
    08e23884: 03 64      mov	r0,r4
    08e23886: 50 74      add	#80,r4
    08e23888: 0b d1      mov.l	0x8e238b8,r1	! fff03146  ; =0xfff03146
  [slot6 @ 0x8e239a8]
    08e239a8: c6 2f      mov.l	r12,@-r15
    08e239aa: e6 2f      mov.l	r14,@-r15
    08e239ac: 22 4f      sts.l	pr,@-r15
    08e239ae: 09 c7      mova	0x8e239d4,r0
    08e239b0: 08 dc      mov.l	0x8e239d4,r12	! 44f790  ; =0x44f790
    08e239b2: 0c 3c      add	r0,r12
    08e239b4: 47 51      mov.l	@(28,r4),r1
    08e239b6: 18 21      tst	r1,r1
    08e239b8: 06 8d      bt.s	0x8e239c8
    08e239ba: f3 6e      mov	r15,r14
    08e239bc: 06 d1      mov.l	0x8e239d8,r1	! fffe379e  ; =0xfffe379e
    08e239be: 03 01      bsrf	r1  => CALL 0x8e07160
    08e239c0: 09 00      nop
    08e239c2: 06 d1      mov.l	0x8e239dc,r1	! ffebe958  ; =0xffebe958
    08e239c4: 03 01      bsrf	r1  => CALL 0x8ce2320
    08e239c6: 03 64      mov	r0,r4
    08e239c8: e3 6f      mov	r14,r15
    08e239ca: 26 4f      lds.l	@r15+,pr
    08e239cc: f6 6e      mov.l	@r15+,r14
    08e239ce: 0b 00      rts
    08e239d0: f6 6c      mov.l	@r15+,r12
    08e239d2: 09 00      nop
    08e239d4: 90 f7      fadd	fr9,fr7
    08e239d6: 44 00      mov.b	r4,@(r0,r0)
    08e239d8: 9e 37      addc	r9,r7
    08e239da: fe ff      fmac	fr0,fr15,fr15
    08e239dc: 58 e9      mov	#88,r9
    08e239de: eb ff      fmov	fr14,@-r15
    08e239e0: e6 2f      mov.l	r14,@-r15
    08e239e2: 22 4f      sts.l	pr,@-r15
    08e239e4: f3 6e      mov	r15,r14
    08e239e6: e3 6f      mov	r14,r15
    08e239e8: 26 4f      lds.l	@r15+,pr
    08e239ea: 0b 00      rts
    08e239ec: f6 6e      mov.l	@r15+,r14

=== svc_8d225e0 ===
08d225e0: 86 2f      mov.l	r8,@-r15
08d225e2: 96 2f      mov.l	r9,@-r15
08d225e4: c6 2f      mov.l	r12,@-r15
08d225e6: e6 2f      mov.l	r14,@-r15
08d225e8: 22 4f      sts.l	pr,@-r15
08d225ea: 1c c7      mova	0x8d2265c,r0
08d225ec: 1b dc      mov.l	0x8d2265c,r12	! 550b08  ; =0x550b08
08d225ee: 0c 3c      add	r0,r12
08d225f0: fc 7f      add	#-4,r15
08d225f2: f3 6e      mov	r15,r14
08d225f4: 43 68      mov	r4,r8
08d225f6: 51 2e      mov.w	r5,@r14
08d225f8: 19 d1      mov.l	0x8d22660,r1  ; =0xfffffe42
08d225fa: 03 01      bsrf	r1  => CALL 0x8d22440
08d225fc: 63 69      mov	r6,r9
08d225fe: 08 20      tst	r0,r0
08d22600: 0b 8d      bt.s	0x8d2261a
08d22602: 83 64      mov	r8,r4
08d22604: 17 d1      mov.l	0x8d22664,r1  ; =0xffeb7928
08d22606: c3 64      mov	r12,r4
08d22608: 1c 34      add	r1,r4
08d2260a: 17 d1      mov.l	0x8d22668,r1  ; =0xffeb7918
08d2260c: c3 65      mov	r12,r5
08d2260e: 1c 35      add	r1,r5
08d22610: 21 96      mov.w	0x8d22656,r6	! dd  ; =221 (0xdd)
08d22612: 16 d1      mov.l	0x8d2266c,r1  ; =0x5f33c
08d22614: 03 01      bsrf	r1  => CALL 0x8d81954
08d22616: 00 e7      mov	#0,r7
08d22618: 83 64      mov	r8,r4
08d2261a: 3c 74      add	#60,r4
08d2261c: 14 d1      mov.l	0x8d22670,r1  ; =0x7a2
08d2261e: 03 01      bsrf	r1  => CALL 0x8d22dc4
08d22620: e3 65      mov	r14,r5
08d22622: 92 20      mov.l	r9,@r0
08d22624: 83 64      mov	r8,r4
08d22626: e1 65      mov.w	@r14,r5
08d22628: 12 d1      mov.l	0x8d22674,r1  ; =0xfffffe12
08d2262a: 03 01      bsrf	r1  => CALL 0x8d22440
08d2262c: 5d 65      extu.w	r5,r5
08d2262e: 08 20      tst	r0,r0
08d22630: 09 8f      bf.s	0x8d22646
08d22632: c3 64      mov	r12,r4
08d22634: 10 d1      mov.l	0x8d22678,r1  ; =0xffeb7948
08d22636: 1c 34      add	r1,r4
08d22638: 0b d1      mov.l	0x8d22668,r1  ; =0xffeb7918
08d2263a: c3 65      mov	r12,r5
08d2263c: 1c 35      add	r1,r5
08d2263e: 0b 96      mov.w	0x8d22658,r6	! df  ; =223 (0xdf)
08d22640: 0e d1      mov.l	0x8d2267c,r1  ; =0x5f30e
08d22642: 03 01      bsrf	r1  => CALL 0x8d81954
08d22644: 00 e7      mov	#0,r7
08d22646: 04 7e      add	#4,r14
08d22648: e3 6f      mov	r14,r15
08d2264a: 26 4f      lds.l	@r15+,pr
08d2264c: f6 6e      mov.l	@r15+,r14
08d2264e: f6 6c      mov.l	@r15+,r12
08d22650: f6 69      mov.l	@r15+,r9
08d22652: 0b 00      rts
08d22654: f6 68      mov.l	@r15+,r8
08d22656: dd 00      mov.w	@(r0,r13),r0
08d22658: df 00      mac.l	@r13+,@r0+
08d2265a: 09 00      nop
08d2265c: 08 0b      .word 0x0b08
08d2265e: 55 00      mov.w	r5,@(r0,r0)

=== svc_8d262fc ===
08d262fc: c6 2f      mov.l	r12,@-r15
08d262fe: e6 2f      mov.l	r14,@-r15
08d26300: 22 4f      sts.l	pr,@-r15
08d26302: 08 c7      mova	0x8d26324,r0
08d26304: 07 dc      mov.l	0x8d26324,r12	! 54ce40  ; =0x54ce40
08d26306: 0c 3c      add	r0,r12
08d26308: f3 6e      mov	r15,r14
08d2630a: 53 61      mov	r5,r1
08d2630c: f8 7f      add	#-8,r15
08d2630e: 62 2f      mov.l	r6,@r15
08d26310: 13 66      mov	r1,r6
08d26312: 05 d1      mov.l	0x8d26328,r1	! 5463c  ; =0x5463c
08d26314: 03 01      bsrf	r1  => CALL 0x8d7a954
08d26316: 71 1f      mov.l	r7,@(4,r15)
08d26318: e3 6f      mov	r14,r15
08d2631a: 26 4f      lds.l	@r15+,pr
08d2631c: f6 6e      mov.l	@r15+,r14
08d2631e: 0b 00      rts
08d26320: f6 6c      mov.l	@r15+,r12
08d26322: 09 00      nop
08d26324: 40 ce      xor.b	#64,@(r0,gbr)
08d26326: 54 00      mov.b	r5,@(r0,r0)
08d26328: 3c 46      shad	r3,r6
08d2632a: 05 00      mov.w	r0,@(r0,r0)
08d2632c: 86 2f      mov.l	r8,@-r15
08d2632e: c6 2f      mov.l	r12,@-r15
08d26330: e6 2f      mov.l	r14,@-r15
08d26332: 22 4f      sts.l	pr,@-r15
08d26334: 16 c7      mova	0x8d26390,r0
08d26336: 16 dc      mov.l	0x8d26390,r12  ; =0x54cdd4
08d26338: 0c 3c      add	r0,r12
08d2633a: f3 6e      mov	r15,r14
08d2633c: 15 d1      mov.l	0x8d26394,r1  ; =0xfffff51a
08d2633e: 03 01      bsrf	r1  => CALL 0x8d2585c
08d26340: 43 68      mov	r4,r8
08d26342: 15 d0      mov.l	0x8d26398,r0  ; =0x11364
08d26344: ce 01      mov.l	@(r0,r12),r1
08d26346: 08 71      add	#8,r1
08d26348: 12 28      mov.l	r1,@r8
08d2634a: 83 64      mov	r8,r4
08d2634c: 13 d1      mov.l	0x8d2639c,r1  ; =0x5e
08d2634e: 03 01      bsrf	r1  => CALL 0x8d263b0
08d26350: 20 74      add	#32,r4
08d26352: 83 64      mov	r8,r4
08d26354: 12 d1      mov.l	0x8d263a0,r1  ; =0xffc59e6e
08d26356: 03 01      bsrf	r1  => CALL 0x89801c8
08d26358: 2c 74      add	#44,r4
08d2635a: 83 64      mov	r8,r4
08d2635c: 11 d1      mov.l	0x8d263a4,r1  ; =0xff4e72fe
08d2635e: 03 01      bsrf	r1  => CALL 0x820d660
08d26360: 38 74      add	#56,r4
08d26362: 83 64      mov	r8,r4
08d26364: 10 d1      mov.l	0x8d263a8,r1  ; =0xff5c221e
08d26366: 03 01      bsrf	r1  => CALL 0x82e8588
08d26368: 44 74      add	#68,r4
08d2636a: 83 64      mov	r8,r4
08d2636c: 0f d1      mov.l	0x8d263ac,r1  ; =0x4d6
08d2636e: 03 01      bsrf	r1  => CALL 0x8d26848
08d26370: 50 74      add	#80,r4
08d26372: 40 78      add	#64,r8
08d26374: 00 e1      mov	#0,r1
08d26376: 19 18      mov.l	r1,@(36,r8)
08d26378: ff e1      mov	#-1,r1
08d2637a: 1a 18      mov.l	r1,@(40,r8)
08d2637c: 06 91      mov.w	0x8d2638c,r1  ; =16000 (0x3e80)
08d2637e: 1b 18      mov.l	r1,@(44,r8)

=== svc_8d27288 ===
08d27288: c6 2f      mov.l	r12,@-r15
08d2728a: e6 2f      mov.l	r14,@-r15
08d2728c: 22 4f      sts.l	pr,@-r15
08d2728e: 08 c7      mova	0x8d272b0,r0
08d27290: 07 dc      mov.l	0x8d272b0,r12	! 54beb4  ; =0x54beb4
08d27292: 0c 3c      add	r0,r12
08d27294: f3 6e      mov	r15,r14
08d27296: f8 7f      add	#-8,r15
08d27298: e3 51      mov.l	@(12,r14),r1
08d2729a: 12 2f      mov.l	r1,@r15
08d2729c: e4 51      mov.l	@(16,r14),r1
08d2729e: 11 1f      mov.l	r1,@(4,r15)
08d272a0: 04 d1      mov.l	0x8d272b4,r1	! 4235a  ; =0x4235a
08d272a2: 03 01      bsrf	r1  => CALL 0x8d69600
08d272a4: 09 00      nop
08d272a6: e3 6f      mov	r14,r15
08d272a8: 26 4f      lds.l	@r15+,pr
08d272aa: f6 6e      mov.l	@r15+,r14
08d272ac: 0b 00      rts
08d272ae: f6 6c      mov.l	@r15+,r12
08d272b0: b4 be      bsr	0x8d2701c
08d272b2: 54 00      mov.b	r5,@(r0,r0)
08d272b4: 5a 23      xor	r5,r3
08d272b6: 04 00      mov.b	r0,@(r0,r0)
08d272b8: 86 2f      mov.l	r8,@-r15
08d272ba: 96 2f      mov.l	r9,@-r15
08d272bc: a6 2f      mov.l	r10,@-r15
08d272be: b6 2f      mov.l	r11,@-r15
08d272c0: c6 2f      mov.l	r12,@-r15
08d272c2: d6 2f      mov.l	r13,@-r15
08d272c4: e6 2f      mov.l	r14,@-r15
08d272c6: 22 4f      sts.l	pr,@-r15
08d272c8: 13 c7      mova	0x8d27318,r0
08d272ca: 13 dc      mov.l	0x8d27318,r12	! 54be4c  ; =0x54be4c
08d272cc: 0c 3c      add	r0,r12
08d272ce: f3 6e      mov	r15,r14
08d272d0: 43 6b      mov	r4,r11
08d272d2: 53 6d      mov	r5,r13
08d272d4: 63 69      mov	r6,r9
08d272d6: 73 6a      mov	r7,r10
08d272d8: e3 61      mov	r14,r1
08d272da: 28 71      add	#40,r1
08d272dc: 11 68      mov.w	@r1,r8
08d272de: 8d 68      extu.w	r8,r8
08d272e0: 0e d1      mov.l	0x8d2731c,r1	! 5a4c6  ; =0x5a4c6
08d272e2: 03 01      bsrf	r1  => CALL 0x8d817ac
08d272e4: ec 7f      add	#-20,r15
08d272e6: 02 2f      mov.l	r0,@r15
08d272e8: e8 51      mov.l	@(32,r14),r1
08d272ea: 11 1f      mov.l	r1,@(4,r15)
08d272ec: e9 51      mov.l	@(36,r14),r1
08d272ee: 12 1f      mov.l	r1,@(8,r15)
08d272f0: 83 1f      mov.l	r8,@(12,r15)
08d272f2: eb 51      mov.l	@(44,r14),r1
08d272f4: 14 1f      mov.l	r1,@(16,r15)
08d272f6: b3 64      mov	r11,r4
08d272f8: d3 65      mov	r13,r5
08d272fa: 93 66      mov	r9,r6
08d272fc: 08 d1      mov.l	0x8d27320,r1  ; =0x42122
08d272fe: 03 01      bsrf	r1  => CALL 0x8d69424
08d27300: a3 67      mov	r10,r7
08d27302: e3 6f      mov	r14,r15
08d27304: 26 4f      lds.l	@r15+,pr
08d27306: f6 6e      mov.l	@r15+,r14
08d27308: f6 6d      mov.l	@r15+,r13
08d2730a: f6 6c      mov.l	@r15+,r12
08d2730c: f6 6b      mov.l	@r15+,r11
08d2730e: f6 6a      mov.l	@r15+,r10
08d27310: f6 69      mov.l	@r15+,r9
08d27312: 0b 00      rts
08d27314: f6 68      mov.l	@r15+,r8
08d27316: 09 00      nop
08d27318: 4c be      bsr	0x8d26fb4
08d2731a: 54 00      mov.b	r5,@(r0,r0)
08d2731c: c6 a4      bra	0x8d27cac
08d2731e: 05 00      mov.w	r0,@(r0,r0)
