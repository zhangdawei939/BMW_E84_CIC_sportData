# BMW E84 X1 (CIC HIGH) F1 Telemetry Dashboard — v2.1 (QA Round 1 All-Defects-Closed)

Native C99 F1-style 1280×480 telemetry dashboard for Chinese-market BMW E84 X1 sDrive18i (N20B20 / MEVD17.2.4 / ZF 8HP / CIC HIGH, QNX 6.3.2 / SH7785 `shle`), with aftermarket large-screen Safe-Area adaptation, Wait-Free SPSC Triple-Buffer Memory Pool, fail-closed anti-brick Watchdog, and virtual CIC host simulator.

## Reconciled Baseline Specification (D22)
- **Physical Canvas**: `1280 × 480` (CIC HIGH LVDS 8.8" / aftermarket large-screen compatible).
- **Safe-Area Presets**:
  - Default (Aftermarket Standard): `L=56 / R=56 / T=32 / B=32` → Active `1168 × 416`
  - Aftermarket Aggressive: `L=72 / R=72 / T=48 / B=36` → Active `1136 × 396`
  - OEM 8.8": `L=24 / R=24 / T=16 / B=16` → Active `1232 × 448`
- **Dynamic Zones (`DZONE_COUNT = 12`)**: `D01` RPM Bar (36 segments, delta updates), `D02` Speed, `D03` G-Force, `D04` Throttle, `D05` Brake Lamp, `D06` Steer, `D07` Gear (`D/S/M 1..8`, `P/R/N`), `D08` Torque (bar + real-time numeric `N.m`), `D09` Coolant, `D10` Oil, `D11` IAT, `D12` RPM Numeric.
- **Default Bus Mode (Fail-Closed)**: `passive_kcan` (0% active UDS load out-of-the-box). Set `bus_mode = hybrid_uds` in `config/dash.conf` (or toggle via iDrive on `IAT/COOLANT/OIL`) to opt in to 1.0 Hz read-only UDS (`22 F4 0F` IAT + automatic `22 58 05` Oil fallback when passive `0x1D0` oil byte is invalid).
- **Watchdog Floors**: `watchdog_arm_ms >= 65000 ms`, `watchdog_max_ticks >= 130`, fail-closed on write/remove errors or corrupt lock files.

## Verification Commands
```bash
make smoke        # Tier 1: Fast 6-gate E2E Smoke Test (< 100 ms)
make ut           # Tier 2: Modular 7-module Unit Test Suite (UT-01..UT-07, 504 checks)
make ut-cov       # Tier 2b: UT + Exhaustive gcov line/branch coverage
make qa-fixes     # Tier 3: QA Round 1 24-defect + 1M-frame fuzz regression
make asan         # Tier 4: AddressSanitizer + UBSan across UT/Exhaustive/Stress/QA
make tsan         # Tier 5: ThreadSanitizer across Stress + Interactive UI/Collector concurrency
make verify-all   # Full staged release pipeline (smoke -> ut -> ut-cov -> test -> qa-fixes -> asan -> tsan -> rollback-test -> vm)
```

## Phase 2 Real-Target Scope Notice
All host-side C99 logic, Wait-Free concurrency, 1M-frame fuzzing, fail-closed Watchdog, ELF/NOR audit scripts, and virtual CIC host behaviors are verified in the Linux sandbox. Real QNX 6.3.2 / SH7785 (`shle`) cross-compilation (`qcc`), Carmine hardware layer binding, and in-vehicle K-CAN / NEC V850 `dev-ipc` bench validation remain Phase 2 hardware tasks.
