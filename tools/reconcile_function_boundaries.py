#!/usr/bin/env python3
"""Build the canonical Persona 4 function map from Splat evidence.

Code1 boundaries come from spimdisasm's control-flow scan after the executable
section split is known. Other candidate entries inside a Splat function are
treated as internal labels. Code2 is a shared PS2 SDK/kernel blob whose nine
function boundaries and layout match Persona 3 FES; they are listed in
SHARED_SDK_ENTRIES below.

The reconciliation scans source ``// FUN_...`` markers and writes
``build/function_map.txt``. Every canonical boundary receives an owner: a
matching C translation unit when available, or an exact retail assembly
function inside a grouped generated C unit under ``build/function_sources``.
"""

from __future__ import annotations

import argparse
from bisect import bisect_left
from collections import defaultdict
from functools import lru_cache
import json
import re
from pathlib import Path
import sys

REPO = Path(__file__).resolve().parents[1]
TOOLS = REPO / "tools"
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))
from verify import is_generated, scan_markers


TARGET = REPO / "config" / "target.json"
OUTPUT_MAP = REPO / "tools" / "slus21782_functions.json"
SYMBOLS = REPO / "config" / "symbol_addrs.txt"
CODE1_ASM = REPO / "asm" / "code1.s"
CODE2_ASM = REPO / "asm" / "code2.s"
FUNCTION_MAP = REPO / "build" / "function_map.txt"
FUNCTION_SOURCES = REPO / "build" / "function_sources"

GLABEL = re.compile(
    r"^glabel\s+(\S+)\s*\n\s*/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+",
    re.MULTILINE,
)
LINE_ADDRESS = re.compile(r"/\*\s+(?:[0-9A-Fa-f]+\s+)?([0-9A-Fa-f]{8})(?:\s+|:)")
INSTRUCTION_WORD = re.compile(
    r"/\*\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s+\*/"
)
DATA_WORD = re.compile(r"\.word\s+(?:0x)?([0-9A-Fa-f]{8})\b")


def parse_int(value: int | str) -> int:
    return value if isinstance(value, int) else int(value, 0)


def segment_bounds(target: dict, name: str) -> tuple[int, int]:
    segment = next(segment for segment in target["segments"] if segment["name"] == name)
    return parse_int(segment["start"]), parse_int(segment["end"])


def splat_entries(path: Path) -> set[int]:
    text = path.read_text(encoding="utf-8")
    return {int(match.group(2), 16) for match in GLABEL.finditer(text)}




def source_markers() -> dict[int, list[tuple[Path, dict]]]:
    markers: dict[int, list[tuple[Path, dict]]] = defaultdict(list)
    # Skip dot-prefixed scratch: `probe_variants.py` writes whole translation
    # unit copies as `.<unit>.probe_<tag>.c` beside the source so quoted
    # includes still resolve, and a crashed probe leaves one behind.  Scanning
    # those reports every marker in the file twice and fails the uniqueness
    # test naming a function nobody touched.
    for path in sorted(p for p in (REPO / "src").rglob("*.c")
                       if not is_generated(p) and not p.name.startswith(".")):
        for marker in scan_markers(path):
            markers[marker["addr"]].append((path.relative_to(REPO), marker))
    return markers


def format_locations(entries: list[tuple[Path, dict]]) -> str:
    return ", ".join(f"{path}:{marker['line']} ({marker['name']})" for path, marker in entries)


@lru_cache(maxsize=None)
def assembly_index(path: Path) -> tuple[tuple[int, ...], tuple[str, ...]]:
    addresses: list[int] = []
    lines: list[str] = []
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        match = LINE_ADDRESS.search(line)
        if match:
            addresses.append(int(match.group(1), 16))
            lines.append(line)
    return tuple(addresses), tuple(lines)


def assembly_word(line: str) -> str:
    instruction = INSTRUCTION_WORD.search(line)
    if instruction:
        return instruction.group(1)
    data = DATA_WORD.search(line)
    if data:
        return data.group(1)
    raise RuntimeError(f"assembly line has no encodable word: {line}")


def assembly_words(path: Path, address: int, size: int) -> list[str]:
    end = address + size
    addresses, lines = assembly_index(path)
    first = bisect_left(addresses, address)
    last = bisect_left(addresses, end)
    body = [assembly_word(line) for line in lines[first:last]]
    if not body:
        raise RuntimeError(f"no assembly bytes for function window {address:08x}+{size:x}")
    if len(body) * 4 != size:
        raise RuntimeError(
            f"assembly coverage mismatch for {address:08x}: "
            f"{len(body) * 4:#x} bytes for {size:#x}-byte window"
        )
    return body


def owner_bucket(address: int, code2_start: int) -> str:
    prefix = "code2" if address >= code2_start else "code1"
    return f"{prefix}_{address >> 16:04x}.c"


def assembly_owner_paths(
    windows: dict[int, int],
    markers: dict[int, list[tuple[Path, dict]]],
    code2_start: int,
    write: bool,
) -> dict[int, Path]:
    owners: dict[int, Path] = {}
    grouped: dict[Path, list[tuple[int, int, list[str]]]] = defaultdict(list)
    pending = [(address, size) for address, size in windows.items() if address not in markers]
    for address, size in pending:
        aggregate = CODE2_ASM if address >= code2_start else CODE1_ASM
        path = FUNCTION_SOURCES / owner_bucket(address, code2_start)
        owners[address] = path.relative_to(REPO)
        grouped[path].append((address, size, assembly_words(aggregate, address, size)))
    if not write:
        return owners

    FUNCTION_SOURCES.mkdir(parents=True, exist_ok=True)
    for stale in FUNCTION_SOURCES.iterdir():
        if stale.name.startswith(("func_", "code1_", "code2_")):
            stale.unlink()
    for path, functions in grouped.items():
        generated = [
            "/* Generated by tools/reconcile_function_boundaries.py. */",
            "/* Exact retail assembly ownership units grouped into a C translation unit. */",
            '#include "../../include/type.h"',
            "",
        ]
        for address, size, words in functions:
            label = f"func_{address:08x}"
            generated.extend(
                [
                    f"// FUN_{address:08X} RETAIL_ASM",
                    f"asm void {label}(void)",
                    "{",
                    "    .set noat",
                    "    .set noreorder",
                    *(f"    .word 0x{word}" for word in words),
                    "}",
                    "",
                ]
            )
        path.write_text("\n".join(generated), encoding="utf-8")
    return owners


def function_map_rows(
    windows: dict[int, int],
    markers: dict[int, list[tuple[Path, dict]]],
    assembly_owners: dict[int, Path],
) -> list[str]:
    rows: list[str] = []
    for address, size in windows.items():
        entries = markers.get(address)
        if entries:
            path, _marker = entries[0]
        else:
            path = assembly_owners[address]
        rows.append(f"{address:08x} {size:>6} MAPPED   {path}")
    return rows


def make_windows(boundaries: list[int], start: int, end: int) -> dict[int, int]:
    selected = sorted(address for address in boundaries if start <= address < end)
    if not selected:
        raise RuntimeError(f"no function boundaries in {start:#x}-{end:#x}")
    windows: dict[int, int] = {}
    for index, address in enumerate(selected):
        next_address = selected[index + 1] if index + 1 < len(selected) else end
        size = next_address - address
        if address % 4 or size <= 0 or size % 4:
            raise RuntimeError(f"invalid function window {address:#x}+{size:#x}")
        windows[address] = size
    return windows


# Entries reachable ONLY through a data pointer table. spimdisasm's control-flow
# scan follows jal/branch edges, so a function whose address is merely stored in
# a table is invisible to it and silently folds into the preceding window. Each
# entry below is justified by a retail word that holds the address; the
# ``pointer`` site is re-checked against the retail ELF by tests/test_reconcile.py
# so a wrong or drifting address fails the suite instead of corrupting the map.
DATA_REACHABLE_ENTRIES = {
    # nullsub (jr $ra; nop) between func_004a7da0 (ends 004a7ddc) and
    # func_004a7df0; the only reference in the image is the table word below.
    0x004A7DE0: {"pointer": 0x007139CC},
    # Trailing `jr $ra; nop` nullsubs folded into the preceding window. Each is
    # referenced from a structured data record whose neighbouring field already
    # points at a known function, so the word is a callback slot, not a constant.
    0x001CA580: {"pointer": 0x005F75B4},  # follows a 001CA550 pointer at 005F75B0
    0x0047F840: {"pointer": 0x0071324C},  # 12-byte {fn,0,0} records; prior holds 0047F830
    0x005072D0: {"pointer": 0x0075DDA8},  # {0,2,7FFFFFFF,fn,...} record, appears twice
    0x0046D6A0: {"pointer": 0x00764130},  # trailing jr $ra;nop after func_0046d5f0's epilogue; single pointer word at 0x00764130
    0x001B5DA0: {"pointer": 0x005F7240},  # trailing jr $ra;nop after func_001b5d30's epilogue; single pointer word at 0x005F7240
    # `jr $ra; nop` at the head of a function-pointer table's callback slots:
    # 00635950 holds 00244100, and the next two slots hold 00244110 and 00244540,
    # both already canonical functions. Folding it left func_00243fa0 with a 368B
    # window against a 352B body, so that function could never leave
    # SIZE_MISMATCH; splitting it makes both match.
    0x00244100: {"pointer": 0x00635950},
    # `jr $ra; nop` nullsub at the head of three consecutive callback slots:
    # 005DD2A4/A8/AC hold 0038DD60/0038DD70/0038DD80 and the latter two are
    # already canonical nullsubs, so this word is a callback slot rather than a
    # constant. Folding it gave func_0038dcc0 a 176B window against a body whose
    # every instruction already matches, leaving it permanently unable to fill
    # the window; splitting it lets that function match.
    0x0038DD60: {"pointer": 0x005DD2A4},
    # `jr $ra; nop` nullsub after func_001cc9e0's epilogue. The table at
    # 005F777C/80 holds 001CC9E0 then 001CCA50, so the neighbouring field
    # already points at a known function and this word is a callback slot
    # rather than a constant. Folding it left func_001cc9e0 with a 128B window
    # against a 112B body whose every instruction already matches, so that
    # function could never leave SIZE_MISMATCH; splitting it makes both match.
    0x001CCA50: {"pointer": 0x005F7780},
    # `jr $ra; nop` nullsub after func_001a2c70's epilogue. The record at
    # 005F6E94/98/9C holds 001A2C70, 001A2D60 and 001A2D70; the neighbours on
    # both sides are already canonical functions, so this word is a callback
    # slot rather than a constant. Folding it left func_001a2c70 with a 256B
    # window against a 240B body whose every instruction matches, so that
    # function could never leave SIZE_MISMATCH; splitting it makes both match.
    0x001A2D60: {"pointer": 0x005F6E98},
    # `jr $ra; nop` nullsub after func_001c6b60's epilogue; the record at
    # 005F76F0/F4 holds 001C6B60 then 001C6BA0, so the neighbouring field
    # already points at a known function and this word is a callback slot.
    0x001C6BA0: {"pointer": 0x005F76F4},
    # `jr $ra; nop` nullsub folded into func_001cde50's window; the single
    # reference is the callback slot at 005F74FC, whose record neighbours are
    # a data pointer and the usual {0,1,1} flag triple.
    0x001CE420: {"pointer": 0x005F74FC},
    # `jr $ra; nop` nullsub after func_001ade10's epilogue; the record at
    # 005F6F5C/64/68 holds 001ADE10, 001ADE90 and 001ADEA0, so both
    # neighbouring fields already point at known functions and this word is a
    # callback slot rather than a constant.
    0x001ADE90: {"pointer": 0x005F6F64},
    # Eight further `jr $ra; nop` nullsubs found by the systematic sweep in
    # build/WIAudit_hidden_nullsub_sweep.py: each sits after its containing
    # function's complete epilogue and is named by a callback slot inside a
    # structured record whose neighbouring fields already hold known function
    # pointers.  The five below carry a raw pointer word; the three reached by
    # a lui/addiu pair are in EPILOGUE_SEPARATED_ENTRIES instead.
    0x001ABBA0: {"pointer": 0x005F6F10},
    0x001B1B20: {"pointer": 0x005F71B0},
    0x001C04D0: {"pointer": 0x005F767C},
    0x001FD780: {"pointer": 0x0062529C},
    0x00200A50: {"pointer": 0x0062537C},
}

# Entries that spimdisasm's control-flow scan misses and that NO data pointer
# justifies, so DATA_REACHABLE_ENTRIES cannot carry them. The evidence is
# structural instead: the preceding canonical function's retail body ends in a
# complete `jr $ra` + delay-slot epilogue immediately before the address, so the
# bytes there are unreachable from it and cannot belong to its body. Without the
# split the preceding window is larger than any correct body for it, which is
# unfixable from source.
#
# This set exists because the committed map already contained such an entry:
# regenerating without it silently dropped 0x0027A340, widened func_0027a2d0
# from 112 to 128 bytes and broke a byte-exact match -- which is why the map
# could not be regenerated at all. tests/test_reconcile.py re-checks the
# epilogue against the retail ELF so a wrong address fails the suite instead of
# corrupting the map.
EPILOGUE_SEPARATED_ENTRIES = {
    # func_0027a2d0 ends `addiu $sp,0x30; jr $ra; nop` at 0027A334-0027A33C; the
    # 16 bytes here are a separate fragment reached only by a computed branch.
    0x0027A340,
    # Three more `jr $ra; nop` nullsubs whose only references are lui/addiu
    # %hi/%lo pairs rather than data words, so DATA_REACHABLE_ENTRIES cannot
    # carry them: 00156630 from 001566CC/D0, 00209F90 from 00209928/2C, and
    # 0020A5C0 from 00209930/34.  Each address is materialised exactly by its
    # pair and each sits after the containing function's complete epilogue.
    0x00156630,
    0x00209F90,
    0x0020A5C0,
    # Two further entries found in wave WL. Unlike the nullsubs above these are
    # substantial functions with their own `addiu $sp,-0x20` prologue and full
    # epilogue, sharing a window with a preceding 32-byte tail-jump stub. Both
    # are referenced only by a lui/addiu %hi/%lo pair whose halves are NOT
    # adjacent, which is why the automated nullsub sweep reports them as
    # unreferenced: it only pairs a `lui` with an `addiu` within four
    # instructions.
    #
    # 003E87B0 is materialised by `lui $v1,0x3f` at 003E8CA0 and
    # `addiu $v1,$v1,0x87b0` two words later at 003E8CA8 (0x3F0000 +
    # (signed)0xFFFF87B0). 003C54C0 is materialised by `lui $a3,0x3c` at
    # 003CA460 and `addiu $a3,$a3,0x54c0` six instructions later at 003CA478,
    # straddling an intervening `jal`, and is passed as that call's fourth
    # argument -- a callback handed to a registration routine.
    0x003C54C0,
    0x003E87B0,
    # 001013A0 is materialised by `lui $v1,0x10` at 001024FC and
    # `addiu $v1,$v1,0x13A0` at 00102500, and the game installs it as a
    # callback: src/Main/mainDraw.c already declares `extern u8 D_001013A0[]`
    # and stores `&D_001013A0` into a structure field. Its owner func_00101350
    # ends at 0010139C with an infinite `b .-3` plus a nop delay slot rather
    # than a `jr`, which is why the epilogue check below also accepts a
    # self-branch: a function that loops forever terminates just as
    # definitively as one that returns. Splitting the fused 352-byte window
    # into 80 + 272 closed func_00101350 outright at nd 0.
    0x001013A0,
    # 004671C0 is the stream-close callback that func_004672c0 hands to
    # func_00451fc0: materialised by `lui $a1,0x47` / `addiu $a1,$a1,0x71c0`
    # (src/promoted/sdkWrap.c passed it as `D_004671C0` before it was named).
    # Its owner func_00466e80 is a worker loop that never returns: retail ends
    # at 004671AC with an unconditional `b 0x466e94` plus a nop, then three
    # words of padding, and a fresh `addiu $sp,-0x40` frame opens at 004671C0.
    # Splitting the fused 1040-byte window into 832 + 208 closed both
    # functions at nd 0.
    0x004671C0,
}

# Entries the control-flow scan gets BACKWARDS. Each of these is a real, heavily
# called function whose entry instruction is an unconditional `b` into its own
# condition check (a rotated loop). spimdisasm records the branch LANDING point
# as the entry -- 0x00272B34 and 0x00272BD4, which it does find -- and misses the
# actual entry, so without these declarations the true entries lose their windows
# and nothing defines them.
#
# The evidence is direct and overwhelming: the retail image contains 17 `jal`
# instructions targeting 0x00272B00 and 18 targeting 0x00272BA0, and six
# translation units reference them by name (dropping them produced
# `Undefined: func_00272b00` from the linker). An earlier revision instead
# allow-listed these two as "false splits that are never called", which is
# factually wrong and is what broke the link once the map was regenerated.
# tests/test_reconcile.py re-counts the jal sites against the retail ELF.
JAL_REACHABLE_ENTRIES = {
    0x00272B00: {"jal_sites": 17},
    0x00272BA0: {"jal_sites": 18},
}

# The other half of the same spimdisasm mistake. Having declared the true entries
# above, the LANDING points it mistook for entries must be withdrawn, or each
# rotated loop stays cut in two: 0x00272B00 keeps only a 52-byte window ending in
# the middle of its loop, and the 28 bytes holding the bottom test and epilogue are
# attributed to a function that does not exist.
#
# The evidence is the mirror image of the evidence above. Scanning every
# instruction in the retail image finds ZERO `jal`, ZERO `j` and ZERO data words
# targeting either address, while their declared parents have 17 and 18 `jal`
# sites. Each is reached only by the unconditional `b` its parent opens with
# (0x00272B00 begins `b 0x00272B34`) and by that loop's own back-branch.
#
# Withdrawing an address that something really calls would break the link with
# `Undefined: func_...`, which is exactly what happened when an earlier revision
# withdrew the parents instead. tests/test_reconcile.py re-counts the callers.
BRANCH_LANDING_ENTRIES = {
    0x00272B34: {"parent": 0x00272B00},
    0x00272BD4: {"parent": 0x00272BA0},
    # Found by sweeping every entry that opens with an unconditional `b` into
    # another entry with no callers - the same shape, one instance left. 0x0027A340
    # has 3 jal sites (the EPILOGUE_SEPARATED note above calls it computed-branch
    # only, which is inaccurate but harmless); 0x0027A350 has none.
    0x0027A350: {"parent": 0x0027A340},
}

# Code2 is a shared PS2 SDK/kernel blob. Its nine function boundaries are the
# same nine entries the Persona 3 FES map uses, so they are checked in here.
SHARED_SDK_ENTRIES = {
    0x0070C850,
    0x0070CF00,
    0x0070D0E0,
    0x0070D1B0,
    0x0070D538,
    0x0070D640,
    0x0070D780,
    0x0070D920,
    0x0070D968,
}



CURATED_NAMES = REPO / "config" / "symbol_names.txt"

# A recovered name must be a C identifier that cannot collide with the generated
# placeholder space (func_<hex> / FUN_<hex>), so a stale curated entry can never
# silently shadow a different address's placeholder.
NAME_LINE = re.compile(
    r"^\s*(?P<name>[A-Za-z_]\w*)\s*=\s*0x(?P<addr>[0-9A-Fa-f]{8})\s*;"
    r"\s*//\s*type:func\b(?P<rest>.*)$"
)
PLACEHOLDER = re.compile(r"^(?:FUN|func)_[0-9A-Fa-f]+$")
# A placeholder hidden between non-ASCII word characters would still be
# rewritten by the ASCII-token scanner in apply_symbol_names.py.
EMBEDDED_PLACEHOLDER = re.compile(
    r"(?<![A-Za-z0-9_])(?:FUN|func)_[0-9A-Fa-f]{8}(?![A-Za-z0-9_])"
)


def curated_names(canonical: set[int], *, entry: int | None = None) -> dict[int, str]:
    """Merge the hand-curated names and each recovery tool's own producer file."""
    return load_names(list(CURATED_NAMES.parent.glob("symbol_names*.txt")), canonical, entry=entry)


def load_names(files: list[Path], canonical: set[int], *, entry: int | None = None) -> dict[int, str]:
    """Validate the same curated inputs for reconciliation and C name migration.

    Every entry must name a canonical boundary and carry a nonempty evidence
    note. Duplicate names or addresses are hard errors: two functions sharing
    a symbol would silently break the link, and a duplicated address hides one.
    """
    names: dict[int, str] = {}
    seen: dict[str, int] = {}
    for path in sorted(files):
        for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            stripped = line.strip()
            if not stripped or stripped.startswith("//"):
                continue
            match = NAME_LINE.match(line)
            where = f"{path.name}:{number}"
            if not match:
                raise RuntimeError(f"{where}: expected `name = 0xADDR; // type:func  evidence: ...`")
            name, address = match["name"], int(match["addr"], 16)
            if PLACEHOLDER.match(name) or EMBEDDED_PLACEHOLDER.search(name):
                raise RuntimeError(f"{where}: {name!r} is a placeholder, not a recovered name")
            # An empty field, a bare source tag or another field whose name
            # ends with "evidence" is not a provenance note.
            if not re.search(r"(?:^|\s)evidence:\s*(?![\w-]+:\s*$)\S", match["rest"]):
                raise RuntimeError(f"{where}: {name} has no `evidence:` note")
            if address not in canonical:
                raise RuntimeError(f"{where}: {address:#010x} is not a canonical boundary")
            if name == "_start" and address != entry:
                raise RuntimeError(f"{where}: _start is reserved for the ELF entry point")
            if address in names:
                raise RuntimeError(f"{where}: duplicate address {address:#010x}")
            if name in seen:
                raise RuntimeError(f"{where}: name {name!r} already used for {seen[name]:#010x}")
            names[address] = name
            seen[name] = address
    return names


def symbol_name(address: int, entry: int, curated: dict[int, str]) -> str:
    """The linker spelling for each canonical window, also checked by names-check."""
    return curated.get(address) or ("_start" if address == entry else f"func_{address:08x}")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--check",
        action="store_true",
        help="validate C markers and assembly coverage without rewriting outputs",
    )
    args = parser.parse_args()

    target = json.loads(TARGET.read_text(encoding="utf-8"))
    code1_start, code1_end = segment_bounds(target, "code1")
    code2_start, code2_end = segment_bounds(target, "code2")
    entry = parse_int(target["elf"]["entry"])

    code1 = splat_entries(CODE1_ASM)
    code1.discard(code1_start)  # two padding nops precede the ELF entry point
    code1 = {address for address in code1 if entry <= address < code1_end}
    for address in DATA_REACHABLE_ENTRIES:
        if not entry <= address < code1_end:
            raise RuntimeError(f"data-reachable entry {address:#x} is outside code1")
        code1.add(address)
    for address in EPILOGUE_SEPARATED_ENTRIES:
        if not entry <= address < code1_end:
            raise RuntimeError(
                f"epilogue-separated entry {address:#x} is outside code1"
            )
        code1.add(address)
    for address in JAL_REACHABLE_ENTRIES:
        if not entry <= address < code1_end:
            raise RuntimeError(f"jal-reachable entry {address:#x} is outside code1")
        code1.add(address)
    for address, info in BRANCH_LANDING_ENTRIES.items():
        parent = info["parent"]
        if parent not in code1:
            raise RuntimeError(
                f"branch-landing {address:#x} names parent {parent:#x}, which is "
                "not an entry; withdrawing it would leave the bytes unowned"
            )
        code1.discard(address)
    code2 = {address for address in SHARED_SDK_ENTRIES if code2_start <= address < code2_end}

    # The shared blob has nine functions in both Persona 4 and the established
    # Persona 3 FES map. Treat a count change as a hard failure.
    if len(code2) != 9:
        raise RuntimeError(f"expected 9 shared code2 functions, found {len(code2)}")

    windows = make_windows(sorted(code1), entry, code1_end)
    windows.update(make_windows(sorted(code2), code2_start, code2_end))
    windows = dict(sorted(windows.items()))

    markers = source_markers()
    canonical = set(windows)
    duplicates = {address: entries for address, entries in markers.items() if len(entries) > 1}
    nameless = {
        address: entries
        for address, entries in markers.items()
        if any(marker["name"] is None for _path, marker in entries)
    }
    source_only = set(markers) - canonical

    print(f"canonical boundaries: {len(canonical)}")
    print(f"unique C source markers: {len(markers)}")
    print(f"canonical without C source: {len(canonical - set(markers))}")
    print(f"source-only boundaries: {len(source_only)}")
    print(f"duplicate source addresses: {len(duplicates)}")
    print(f"markers without definitions: {len(nameless)}")
    for label, problems in (("duplicate", duplicates), ("nameless", nameless)):
        for address, entries in sorted(problems.items()):
            print(f"{label} {address:08x}: {format_locations(entries)}")
    if source_only:
        for address in sorted(source_only):
            print(f"source-only {address:08x}: {format_locations(markers[address])}")
    if duplicates or nameless or source_only:
        return 1

    curated = curated_names(canonical, entry=entry)
    assembly_owners = assembly_owner_paths(
        windows,
        markers,
        code2_start,
        write=not args.check,
    )
    print(f"generated C owner functions: {len(assembly_owners)}")
    if args.check:
        return 0

    metadata = {
        "program": target["serial"],
        "sha1": target["elf"]["sha1"],
        "generated_from": "Splat code1 control-flow scan plus shared-SDK code2 boundaries",
        "function_count": len(windows),
        "evidence": {
            "code1_splat": len(code1),
            "code2_shared_sdk": len(code2),
        },
        "windows": {f"{address:08x}": size for address, size in windows.items()},
    }
    OUTPUT_MAP.write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")

    lines = [
        "// Canonical Persona 4 USA function symbols.",
        "// Generated: placeholder func_<address> names, overridden by the",
        f"// evidence-backed names curated in {CURATED_NAMES.relative_to(REPO).as_posix()}.",
        f"// {len(curated)} of {len(windows)} symbols carry a recovered name.",
    ]
    for address in windows:
        name = symbol_name(address, entry, curated)
        lines.append(f"{name} = 0x{address:08X}; // type:func")
    SYMBOLS.write_text("\n".join(lines) + "\n", encoding="utf-8")

    FUNCTION_MAP.parent.mkdir(parents=True, exist_ok=True)
    FUNCTION_MAP.write_text(
        "\n".join(function_map_rows(windows, markers, assembly_owners)) + "\n",
        encoding="utf-8",
    )

    print(f"code1 boundaries: {len(code1)}")
    print(f"code2 boundaries: {len(code2)}")
    print(f"canonical functions: {len(windows)}")
    print(f"wrote {OUTPUT_MAP.relative_to(REPO)}")
    print(f"wrote {SYMBOLS.relative_to(REPO)}")
    print(f"wrote {FUNCTION_MAP.relative_to(REPO)} with {len(windows)} boundaries")
    print(f"wrote {FUNCTION_SOURCES.relative_to(REPO)} with {len(set(assembly_owners.values()))} C files")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
