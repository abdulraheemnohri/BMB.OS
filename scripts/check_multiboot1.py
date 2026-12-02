#!/usr/bin/env python3
"""Validate a Multiboot 1 header without depending on grub-file/grub-common."""

from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

MAGIC = 0x1BADB002
HEADER_WINDOW = 8192
HEADER_SIZE = 12
SUPPORTED_FLAGS = 0x00010007  # bits 0..2 plus the optional a.out kludge bit


def find_header(image: bytes) -> tuple[int, int] | None:
    """Return (file offset, flags) for the first valid aligned header."""
    limit = min(len(image), HEADER_WINDOW)
    for offset in range(0, limit - HEADER_SIZE + 1, 4):
        magic, flags, checksum = struct.unpack_from("<III", image, offset)
        if magic != MAGIC:
            continue
        if (magic + flags + checksum) & 0xFFFFFFFF:
            continue
        if flags & ~SUPPORTED_FLAGS:
            continue
        if flags & (1 << 16):
            # The optional a.out kludge adds four address words after the
            # three-word header; require the complete fixed-size structure.
            if offset + 32 > limit:
                continue
        return offset, flags
    return None


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("images", nargs="+", type=Path)
    args = parser.parse_args(argv)

    failed = False
    for path in args.images:
        try:
            image = path.read_bytes()
        except OSError as exc:
            print(f"FAIL {path}: {exc}", file=sys.stderr)
            failed = True
            continue
        found = find_header(image)
        if found is None:
            print(
                f"FAIL {path}: no valid 4-byte-aligned Multiboot 1 header "
                f"within the first {HEADER_WINDOW} bytes",
                file=sys.stderr,
            )
            failed = True
            continue
        offset, flags = found
        print(f"OK   {path}: header at file offset 0x{offset:x}, flags=0x{flags:08x}")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
