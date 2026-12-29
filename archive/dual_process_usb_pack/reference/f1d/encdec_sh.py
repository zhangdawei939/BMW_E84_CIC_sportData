#!/usr/bin/env python3
"""BMW CIC copie_scr.sh byte-compatible PRNG XOR encoder/decoder.

Matches the stock CIC EncDecSH algorithm (initial seed 0x001BE3AC, discard
first PRNG output, then XOR each byte with prng_rand() & 0xFF).
Encoding and decoding are the exact same operation.
"""
import argparse
from pathlib import Path

INITIAL_SEED = 0x001BE3AC
MASK32 = 0xFFFFFFFF


def transform(data: bytes) -> bytes:
    seed = INITIAL_SEED

    def prng_rand() -> int:
        nonlocal seed
        previous = seed
        r1 = ((seed >> 1) | (seed << 31)) & MASK32
        r3 = (((r1 >> 16) & 0xFF) + r1) & MASK32
        r1 = ((r3 >> 8) & 0xFF) << 16
        seed = (r3 - r1) & MASK32
        return previous

    prng_rand()  # Discard first output to match stock C++ EncDecSH
    return bytes(b ^ (prng_rand() & 0xFF) for b in data)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("input", type=Path, help="Input plaintext or encoded file")
    ap.add_argument("output", type=Path, help="Output file (must differ from input)")
    args = ap.parse_args()
    if args.input.resolve() == args.output.resolve():
        ap.error("Input and output paths must be different.")
    args.output.write_bytes(transform(args.input.read_bytes()))


if __name__ == "__main__":
    main()
