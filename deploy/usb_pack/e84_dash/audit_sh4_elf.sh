#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

# BMW E84 CIC HIGH (QNX 6.3.2 / SH7785 shle) Fail-Closed ELF & NOR Quota Auditor (D04 / R2-19)
ALLOW_HOST_SIM=0
REQUIRE_FPCHG=0
NOR_DIR=""
BIN=""

while [[ $# -gt 0 ]]; do
  case "$1" in
    --allow-host-sim) ALLOW_HOST_SIM=1; shift ;;
    --require-fpchg)  REQUIRE_FPCHG=1; shift ;;
    --nor-dir)        NOR_DIR="${2:-}"; shift 2 ;;
    -*)               echo "[FAIL] Unknown option: $1" >&2; exit 2 ;;
    *)
      if [[ -n "$BIN" ]]; then
        echo '[FAIL] Audit takes exactly one ELF file per invocation' >&2
        exit 2
      fi
      BIN="$1"; shift ;;
  esac
done

if [[ -z "$BIN" || ! -f "$BIN" || -L "$BIN" ]]; then
  echo "[FAIL] Target binary missing, symlink, or not a regular file: ${BIN:-<empty>}" >&2
  exit 1
fi

if ! command -v readelf >/dev/null 2>&1; then
  echo '[FAIL] Required audit tool not found in PATH: readelf' >&2
  exit 1
fi

# 1. Must be a valid ELF executable/shared binary (rejects plain text, ET_REL .o, truncated ELFs)
HDR="$(readelf -h "$BIN" 2>&1)" || {
  echo "[FAIL] Not a valid ELF binary: $BIN" >&2
  exit 1
}
if echo "$HDR" | grep -qiE "Error:|Warning:.*truncated|not an ELF"; then
  echo "[FAIL] Malformed or truncated ELF header: $BIN" >&2
  exit 1
fi

# R2-19: Reject ET_REL (.o) and non-executable ELF types even in --allow-host-sim mode
echo "$HDR" | grep -qE "Type:[[:space:]]*(EXEC|DYN)" || {
  echo "[FAIL] ELF type is not EXEC or DYN (found: $(echo "$HDR" | grep -i 'Type:'))" >&2
  exit 1
}

# R2-19: Program headers & LOAD segment + Section headers MUST parse cleanly without truncation
PHDR="$(readelf -lW "$BIN" 2>&1)" || {
  echo "[FAIL] Truncated or invalid ELF program headers: $BIN" >&2
  exit 1
}
if echo "$PHDR" | grep -qiE "Error:|Warning:.*truncated|corrupt" || ! echo "$PHDR" | grep -qE "^[[:space:]]*LOAD[[:space:]]"; then
  echo "[FAIL] ELF missing valid LOAD segment or truncated program headers: $BIN" >&2
  exit 1
fi

SHDR="$(readelf -SW "$BIN" 2>&1)" || {
  echo "[FAIL] Truncated or invalid ELF section headers: $BIN" >&2
  exit 1
}
if echo "$SHDR" | grep -qiE "Error:|Warning:.*truncated|corrupt"; then
  echo "[FAIL] Truncated or corrupt ELF section headers: $BIN" >&2
  exit 1
fi

if [[ "$ALLOW_HOST_SIM" -eq 0 ]]; then
  # Strict QNX 6.3.2 SH-4 target checks
  echo "$HDR" | grep -q "Class:[[:space:]]*ELF32" || {
    echo "[FAIL] ELF class is not ELF32 (SH-4 target required)" >&2
    exit 1
  }
  echo "$HDR" | grep -qi "little endian" || {
    echo "[FAIL] ELF endianness is not little-endian (shle required)" >&2
    exit 1
  }
  echo "$HDR" | grep -qiE "Machine:[[:space:]]*(Renesas / SuperH SH|Hitachi SH)" || {
    echo "[FAIL] ELF machine is not SuperH SH-4 (found: $(echo "$HDR" | grep -i 'Machine:'))" >&2
    exit 1
  }
  # QNX 6.3.2 ldqnx.so.2 requires SysV .hash (cannot load GNU-only hash)
  echo "$SHDR" | grep -qE '[[:space:]]\.hash[[:space:]]' || {
    echo "[FAIL] Missing SysV .hash section (required by QNX 6.3.2 ldqnx.so.2)" >&2
    exit 1
  }
fi

# 2. Reject TEXTREL relocations
if readelf -d "$BIN" 2>/dev/null | grep -q "TEXTREL"; then
  echo "[FAIL] TEXTREL detected in $BIN" >&2
  exit 1
fi

# 3. Reject forbidden libgcc software division symbols on SH-4
DYN_SYMS="$(readelf --dyn-syms -W "$BIN")"
if grep -qE 'UND[[:space:]]+(__udivsi3|__sdivsi3)(@|[[:space:]]|$)' <<< "$DYN_SYMS"; then
  echo "[FAIL] Forbidden libgcc division symbol (__udivsi3/__sdivsi3) detected" >&2
  exit 1
fi

# 4. Reject executable stack (RWE)
if echo "$PHDR" | grep "GNU_STACK" | grep -q "RWE"; then
  echo "[FAIL] Executable GNU_STACK (RWE) detected" >&2
  exit 1
fi

# 4b. SH-4A QNX 6.3.2 fpchg prohibition (SIGILL rc=132 on single-precision float ABI transitions)
if [[ "$ALLOW_HOST_SIM" -eq 0 ]]; then
  SH4_OBJDUMP="${OBJDUMP:-$(command -v qnx6-sh4-objdump || true)}"
  if [[ -n "$SH4_OBJDUMP" ]]; then
    if ! DISASSEMBLY="$("$SH4_OBJDUMP" -d "$BIN")" || ! grep -q 'Disassembly of section' <<< "$DISASSEMBLY"; then
      echo "[FAIL] SH-4 disassembly failed for $BIN" >&2
      exit 1
    fi
    if grep -qE '[[:space:]]fpchg([[:space:]]|$)' <<< "$DISASSEMBLY"; then
      echo "[FAIL] Forbidden SH-4 fpchg instruction detected in $BIN" >&2
      exit 1
    fi
  elif [[ "$REQUIRE_FPCHG" -eq 1 ]]; then
    echo "[FAIL] qnx6-sh4-objdump not found in PATH (--require-fpchg enabled)" >&2
    exit 1
  else
    echo "[WARN] qnx6-sh4-objdump not found in PATH; fpchg instruction audit skipped (set OBJDUMP or pass --require-fpchg inside SH-4 toolchain)" >&2
  fi
fi

# 5. Optional recursive NOR quota check (<= 24576 bytes, ONLY regular files & dirs; reject symlinks/FIFOs/devices)
if [[ -n "$NOR_DIR" ]]; then
  if [[ ! -d "$NOR_DIR" || -L "$NOR_DIR" ]]; then
    echo "[FAIL] NOR directory missing or is a symlink: $NOR_DIR" >&2
    exit 1
  fi
  # R2-19: Reject symlinks, FIFOs, sockets, block/char devices inside NOR
  BAD_ENTRY="$(find "$NOR_DIR" ! -type f ! -type d -print -quit)"
  if [[ -n "$BAD_ENTRY" ]]; then
    echo "[FAIL] Non-regular/special file (symlink/FIFO/device) detected in NOR: $BAD_ENTRY" >&2
    exit 1
  fi
  TOTAL_BYTES="$(find "$NOR_DIR" -type f -printf '%s\n' | awk '{s+=$1} END {print s+0}')"
  if [[ "$TOTAL_BYTES" -gt 24576 ]]; then
    echo "[FAIL] NOR quota exceeded: ${TOTAL_BYTES} bytes > 24576 bytes" >&2
    exit 1
  fi
fi

echo "[PASS] ELF audit passed for $BIN (allow_host_sim=$ALLOW_HOST_SIM)"
