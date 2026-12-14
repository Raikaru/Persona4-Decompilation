#!/usr/bin/env python3
"""Find literal-offset cast-and-dereference patterns in first-party marked C.

This is a narrow review aid, not a correctness test. Packed records and
runtime buffers can require byte arithmetic. Neither a finding nor the
absence of findings proves that a function should be rewritten.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter
from pathlib import Path
import re

from decomp_lint import Source, iter_functions
import verify

# One named base and a nonzero literal, with an optional byte-pointer
# cast. The type of the base is not inferred. Not a general C parser.
OFFSET = re.compile(
    r"\*\s*(?P<wrapped>\(\s*)?\(\s*(?:\w+\s+)*\w+\s*\*+\s*\)\s*\("
    r"\s*(?:\(\s*(?:const\s+)?(?:u8|s8|(?:un)?signed\s+char|char)\s*\*\s*\))?"
    r"\s*&?\s*[A-Za-z_]\w*\s*[+-]\s*(?P<offset>0[xX][\da-fA-F]+|\d+)\s*\)(?(wrapped)\s*\))"
)


def findings(path: Path, relative: str):
    source = Source(path, path.read_bytes())
    markers = verify.scan_markers(path)
    bounds = list(iter_functions(source))
    starts = [start for start, _ in bounds]
    for i, marker in enumerate(markers):
        if (not marker["name"] or marker.get("asm") or marker["stub"]
                or marker["nonmatching"]
                or verify.code_origin(relative, marker["addr"]) != "main"):
            continue
        slot = bisect_right(starts, marker["line"] - 1)
        if slot == len(bounds):
            continue
        start, end = bounds[slot]
        if i + 1 < len(markers) and end >= markers[i + 1]["line"] - 1:
            continue
        for line in range(start, end + 1):
            if source.code[line].lstrip().startswith("#"):
                continue
            for site in OFFSET.finditer(source.code[line]):
                offset = site["offset"].lower()
                if int(offset, 16 if offset.startswith("0x") else 10):
                    yield line + 1, marker["addr"], marker["name"], site[0]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="*", type=Path, help="specific source files")
    parser.add_argument("--summary", action="store_true", help="only print counts")
    args = parser.parse_args()
    root = verify.REPO
    paths = args.files or sorted((root / "src").rglob("*.c"))
    counts = Counter()
    owners = set()
    for path in paths:
        path = path.resolve()
        if not path.is_relative_to(root / "src") or path.suffix != ".c" or not path.is_file():
            parser.error(f"not a C source file under src/: {path}")
        if verify.is_generated(path):
            continue
        relative = path.relative_to(root).as_posix()
        for line, address, name, expression in findings(path, relative):
            counts[relative] += 1
            owners.add(address)
            if not args.summary:
                print(f"{relative}:{line}  {name} (0x{address:08X}): {expression}")
    print(f"{sum(counts.values())} review sites in {len(owners)} marked functions "
          f"across {len(counts)} files (advisory)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
