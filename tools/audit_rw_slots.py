#!/usr/bin/env python3
"""Census of five evidenced P4 RenderWare device slots; no retail build needed.

This is a report, not an ABI check, a decompilation coverage measure, or a
rename plan. It distinguishes named member calls, scalar references, and
address captures from exact raw [0] calls and other raw aliases. It does not
expand macros, trace locals, or infer which slot a nonzero table index calls.
A named member does not prove correct argument types or byte-identical code.

    python tools/audit_rw_slots.py
    python tools/audit_rw_slots.py --details src/Graphics/primitive.c
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter
from copy import copy
from dataclasses import dataclass
from pathlib import Path
import re
import sys

from decomp_lint import Source, gather, is_third_party, iter_functions
from pragma_scope_audit import _branch_activity
import verify


# P4 USA only. The base is confirmed in config/symbol_data_addrs.txt and the
# five *observed* offsets are documented in include/rw_game_device_internal.h.
# Do not infer the rest of rwGlobals from P3FES or from the SDK headers.
RW_GLOBALS = 0x008872D8


@dataclass(frozen=True)
class Slot:
    name: str
    offset: int
    callback: bool

    @property
    def address(self) -> int:
        return RW_GLOBALS + self.offset


SLOTS = (
    Slot("zBufferFar", 0x20, False),
    Slot("zBufferNear", 0x24, False),
    Slot("setRenderState", 0x28, True),
    Slot("getRenderState", 0x2C, True),
    Slot("fpIm2DRenderPrimitive", 0x38, True),
)
BY_NAME = {slot.name: slot for slot in SLOTS}
BY_ADDRESS = {f"{slot.address:08X}": slot for slot in SLOTS}
NAMED = re.compile(r"\brwGlobals\s*\.\s*device\s*\.\s*(?P<member>"
                   + "|".join(BY_NAME) + r")\b")
RAW = re.compile(r"\bD(?:AT)?_(?P<slot>" + "|".join(BY_ADDRESS) + r")(?:_abs)?\b", re.I)
EXTERN = re.compile(r"\s*extern\b")
MARKER_NAME = re.compile(r"\s*//\s*FUN_[0-9A-Fa-f]{8}\b")
ZERO = r"\[\s*0\s*\]"
INDEX_ZERO = re.compile(ZERO)
CALL_ZERO = re.compile(ZERO + r"\s*\(")
ADDRESS_CAPTURE = re.compile(r"(?<![=!<>+*/%&|^\-])=\s*&\s*$")
SORTED_KINDS = (
    "named-direct-call", "named-address-capture", "named-depth-reference",
    "named-other-reference", "raw-direct-call-[0]", "raw-depth-reference-[0]",
    "raw-other-reference", "raw-file-extern", "raw-block-extern",
)
CALL_KINDS = ("named-direct-call", "raw-direct-call-[0]")


@dataclass(frozen=True)
class Site:
    path: str
    line: int
    slot: Slot
    kind: str
    owner: int | None = None
    function: str | None = None


def validate_base(root: Path) -> None:
    """Check the image-specific assumption instead of following a drifting map."""
    path = root / "config" / "symbol_data_addrs.txt"
    text = path.read_text(encoding="utf-8")
    choices = re.findall(r"^\s*rwGlobals\s*=\s*(0[xX][0-9A-Fa-f]+)\s*;", text, re.M)
    if len(choices) != 1 or int(choices[0], 16) != RW_GLOBALS:
        raise ValueError(f"{path.name}: expected one rwGlobals at 0x{RW_GLOBALS:08X}; "
                         "review the P4 slot evidence before reporting")


def marked_bodies(source: Source, activity, relative: str):
    """Associate active body positions with conservative first-party C claims.

    Keep all bounded brace spans for separating file-scope declarations.
    An unsupported, ambiguous, nonmatching, or vendor-owned body's slots
    must not be counted as first-party calls or as file-scope declarations.
    """
    text = copy(source)
    text.code = [line if active is True else "" for line, active in zip(source.code, activity)]
    markers = [
        marker for marker in verify.scan_markers(source.path)
        if MARKER_NAME.match(source.line_comments[marker["line"] - 1])
    ]
    marker_lines = [marker["line"] - 1 for marker in markers]
    owners, in_braces = {}, set()
    for start, end in iter_functions(text):
        in_braces.update(range(start, end + 1))
        index = bisect_right(marker_lines, start) - 1
        if index < 0:
            continue
        marker = markers[index]
        name = marker["name"]
        if (not name or marker.get("asm") or marker.get("stub") or marker.get("nonmatching")
                or activity[marker_lines[index]] is not True
                or verify.code_origin(relative, marker["addr"]) != "main"):
            continue
        if index + 1 < len(markers) and end >= marker_lines[index + 1]:
            continue
        prefix = "\n".join(text.code[marker["line"]:start + 1]).partition("{")[0]
        # A preceding marked function cannot also claim a later unmarked
        # body or initializer. Its first body opener must be this span's.
        if (marker["line"] + prefix.count("\n") != start
                or not re.search(r"\b" + re.escape(name) + r"\s*\(", prefix)):
            continue
        for line_index in range(start, end + 1):
            owners[line_index] = marker
    return owners, in_braces


def findings(path: Path, relative: str):
    """Yield same-line spellings in known-active, marked C and src externs."""
    source = Source(path, path.read_bytes())
    activity = list(_branch_activity(source))
    owners, in_braces = marked_bodies(source, activity, relative)
    for index, line in enumerate(source.code):
        if activity[index] is not True or line.lstrip().startswith("#"):
            continue
        owner = owners.get(index)
        extern = EXTERN.match(line)
        if owner is None and (not extern or index in in_braces):
            continue
        hits = []
        if owner is not None and not extern:
            for match in NAMED.finditer(line):
                before = line[:match.start()]
                if before.rstrip().endswith((".", "->")):
                    continue  # a member of some other object's similarly named field
                slot = BY_NAME[match["member"]]
                suffix = line[match.end():].lstrip()
                if ADDRESS_CAPTURE.search(before):
                    kind = "named-address-capture"
                elif slot.callback and suffix.startswith("("):
                    kind = "named-direct-call"
                elif not slot.callback:
                    kind = "named-depth-reference"
                else:
                    kind = "named-other-reference"
                hits.append((match.start(), slot, kind))
        for match in RAW.finditer(line):
            if line[:match.start()].rstrip().endswith((".", "->")):
                continue
            slot = BY_ADDRESS[match["slot"].upper()]
            suffix = line[match.end():].lstrip()
            if extern:
                kind = "raw-block-extern" if owner else "raw-file-extern"
            elif slot.callback and CALL_ZERO.match(suffix):
                kind = "raw-direct-call-[0]"
            elif not slot.callback and INDEX_ZERO.match(suffix):
                kind = "raw-depth-reference-[0]"
            else:
                kind = "raw-other-reference"
            hits.append((match.start(), slot, kind))
        for _, slot, kind in sorted(hits, key=lambda hit: hit[0]):
            yield Site(relative, index + 1, slot, kind,
                       owner["addr"] if owner is not None else None,
                       owner["name"] if owner is not None else None)


def census(root: Path, paths: list[Path]):
    validate_base(root)
    for path in paths:
        if not path.resolve().is_relative_to(root / "src") or path.suffix != ".c":
            raise ValueError(f"not a C source file under src/: {path}")
    errors = []
    files = gather(paths or [root / "src"], [], errors)
    if errors:
        raise ValueError("could not enumerate all requested files")
    searched, sites = [], []
    for path in files:
        if not path.is_relative_to(root / "src"):
            raise ValueError(f"source path is outside src/: {path}")
        if path.suffix != ".c":
            continue
        relative = path.relative_to(root).as_posix()
        if verify.is_generated(path) or is_third_party(relative):
            continue
        searched.append(relative)
        sites.extend(findings(path, relative))
    if not searched:
        raise ValueError("no first-party C files scanned")
    return searched, sites


def print_report(searched, sites, *, details=False):
    counts = Counter((site.kind, site.slot.name) for site in sites)
    if details:
        for site in sites:
            owner = "file scope" if site.owner is None else f"{site.function} (0x{site.owner:08X})"
            print(f"{site.path}:{site.line}: {site.kind} rwGlobals.device.{site.slot.name} "
                  f"at 0x{site.slot.address:08X} [{owner}]")
    print(f"P4 device-slot census (advisory): {len(searched)} first-party C files, "
          f"{len(SLOTS)} evidenced slots")
    for kind in SORTED_KINDS:
        per_slot = ", ".join(f"{slot.name}={counts[kind, slot.name]}" for slot in SLOTS
                             if counts[kind, slot.name])
        print(f"  {kind}: {sum(counts[kind, slot.name] for slot in SLOTS)}"
              + (f" ({per_slot})" if per_slot else ""))
    for kind in CALL_KINDS:
        callers = {(site.path, site.owner) for site in sites if site.kind == kind}
        print(f"  {kind} callers: {len(callers)} functions across "
              f"{len({path for path, _ in callers})} files")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="*", type=Path, help="specific C source files under src/")
    parser.add_argument("--details", action="store_true", help="also list each file and line")
    args = parser.parse_args(argv)
    try:
        searched, sites = census(verify.REPO, args.files)
    except (OSError, ValueError) as exc:
        print(f"audit_rw_slots: {exc}", file=sys.stderr)
        return 2
    print_report(searched, sites, details=args.details)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
