#!/usr/bin/env python3
"""Repo-wide match verifier for the Persona 4 USA decompilation.

For every ``// FUN_xxxxxxxx`` marker in ``src/**/*.c`` this tool compiles the
containing translation unit (one C file == one unit) with the configured MWCC
compiler, extracts the marked function and its MIPS relocations from the
relocatable object, masks relocated fields, and compares the remaining bytes
with retail ``SLUS_217.82``.

Configuration precedence (highest first): ``P4_MWCC`` / ``P4_RETAIL_ELF``
environment variables, ``tools/verify_config.local.json`` (gitignored), then
``tools/verify_config.json`` (committed).  The committed file deliberately
contains no machine-specific absolute paths.
"""
from __future__ import annotations

import argparse
import bisect
from concurrent.futures import ThreadPoolExecutor
import hashlib
from functools import lru_cache
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

REPO = Path(__file__).resolve().parents[1]
TOOLS = REPO / "tools"
FUNCTION_WINDOWS = TOOLS / "slus21782_functions.json"
TARGET = REPO / "config" / "target.json"

R_MIPS_NAMES = {
    1: "R_MIPS_16", 2: "R_MIPS_32", 3: "R_MIPS_REL32", 4: "R_MIPS_26",
    5: "R_MIPS_HI16", 6: "R_MIPS_LO16", 7: "R_MIPS_GPREL16",
    8: "R_MIPS_LITERAL", 9: "R_MIPS_GOT16", 10: "R_MIPS_PC16",
    11: "R_MIPS_CALL16", 12: "R_MIPS_GPREL32",
}
# Relocated fields are linker-owned and therefore not a compiler-match signal.
RELOC_MASK_SIZE = {2: 4, 4: 4, 5: 2, 6: 2, 7: 2, 8: 2}
MARKER_RE = re.compile(r"^\s*//\s*(FUN_([0-9a-fA-F]{8}))", re.MULTILINE)
NAME_RE = re.compile(r"([A-Za-z_][A-Za-z0-9_]*)\s*\(")
ADDRESS_NAME_RE = re.compile(r"\b(?:func|FUN)_([0-9a-f]{8})\s*\(", re.IGNORECASE)
INCLUDE_MARKER_RE = re.compile(
    r'^\s*INCLUDE_(?:ASM|RODATA)\s*\(\s*"[^"]*"\s*,\s*'
    r"([A-Za-z_][A-Za-z0-9_]*)\s*\)\s*;?\s*$"
)

def is_generated(path: Path) -> bool:
    """True for files that are tool output, not tracked source.

    `tools/probe_variants.py` stages its candidate in the owner's own
    directory so relative `#include`s still resolve, and names it
    `.<owner>.probe_<token>.c`.  While a probe is in flight that file is a
    second owner for every marker in the unit, which makes verify.py report
    COMPILE_ERROR or MISMATCH rows against a path that is about to vanish and
    makes tests/test_reconcile.py fail on duplicate canonical owners.  It is
    tool output, so it belongs here with the permuter's scratch.
    """
    try:
        relative = path.relative_to(REPO / "src")
    except ValueError:
        relative = path
    return (
        path.name.endswith(".match.c")
        # Any dot-prefixed file under src/ is scratch: the probe and permuter
        # copies this predicate was written for, and also the ad-hoc staging
        # files agents leave behind - `.tmp_manual_fndiff.c` and
        # `.keepobj_tmp.c` both surfaced as first-party MISMATCH rows against
        # paths that do not exist in the tree.  A tracked source file never
        # starts with a dot, so the broad rule costs nothing.
        or path.name.startswith(".")
    )


# Middleware and platform code we did not write: RenderWare, CRI, the Sony SDK,
# and the C runtime. Track their recovery separately from Atlus code even when
# a promoted translation unit mixes vendor and game functions.
# "middleware/" holds unnamed ee-gcc wrappers; identified SRD routines now
# live under "cri/".
# renderware/ is RenderWare Graphics 3.7 recovered from its source; it is the
# same middleware as rw/, not Atlus's code, and leaves the first-party count as
# it is ported out of the promoted code1_003x units.
THIRD_PARTY_PREFIXES = ("rw/", "renderware/", "cri/", "sce/", "middleware/")
THIRD_PARTY_FILES = {"crt0.c", "libc_core.c", "libcdvd.c"}


def is_third_party(rel_file: str) -> bool:
    norm = str(rel_file).replace("\\", "/")
    if norm.startswith("include/rw/"):
        # The vendored RenderWare 3.7 headers the b119 units are built against.
        return True
    if norm.startswith("src/"):
        norm = norm[len("src/"):]
    return norm in THIRD_PARTY_FILES or norm.startswith(THIRD_PARTY_PREFIXES)


# The same judgement applied by ADDRESS rather than by path. Three contiguous
# spans of the retail image are prebuilt vendor libraries -- CRI Sofdec/ADX/ROFS,
# the Sony PS2 SDK, and the C runtime -- linked in as objects. They are filed
# here rather than under cri/ or sce/ because the promotion step named their
# translation units generically (code1_0041.c .. code1_0052.c, code2_0070.c),
# and those units cannot simply be MOVED: four of them are mixed, holding game
# code as well, and relocating a .c file would change object boundaries and
# break the byte-exact link.
#
# Three independent lines of evidence, all reproducible from the retail image:
#
#  1. Stack prologue. MWCCPS2 saves and restores registers across the stack
#     with `sq`/`lq`; GCC (Cygnus) uses `sd`/`ld`. Retail uses `sd` of an $s
#     register here, which no MWCCPS2 build or option emits. Note the test is
#     specifically the PROLOGUE/EPILOGUE: `sd` also appears in ordinary MWCCPS2
#     code for 64-bit data, so a bare "contains sd" scan false-positives on
#     about thirty scattered game functions.
#
#  2. Function alignment, which is the cleanest discriminator. GCC aligns
#     functions to 8 bytes and MWCCPS2 to 16, so any function whose address is
#     8 mod 16 cannot be MWCCPS2 output. Inside these spans 42-50% of functions
#     are 8-aligned; outside them 0.23% are (19 of 8250, and those 19 sit
#     against these very boundaries). That two-hundred-fold separation is what
#     fixed the boundaries below -- an earlier hand-written set was too tight at
#     the bottom of each span and ran 1.9 MB too far past the top of the third.
#
#  3. Strings. Decoding the %hi/%lo string references that originate inside
#     these spans yields "(c)CRI", "CRI-MW", "../../rofs_mai.c", "rofs_if.c",
#     "rofs_hn.c", "rofs_pfs.c", "MWSST_Create", "MWSFSVR_*", "MWSTM_ReqStart",
#     "mwPlyStartXX", "SceStdioIoctlSema", "Sony PS2 Memory Card Format",
#     "bug in vfprintf", and MPEG macroblock decoder errors.
#
# Worked example: func_0050b6b8 scores 899 under mwcps2-3.0.1b210-060308 and is
# instruction-identical under ee-gcc2.96 -O2 -G0, the only differing row being
# the `jal` label name. Four different C spellings gave the same score, so the
# compiler was the variable, not the source. Reproduce with
# `tools/decompme.py --try 0050b6b8 --against ee-gcc2.96,mwcps2-3.0.1b210-060308`.
#
# Note the CONVERSE does not hold: a function in these spans that is neither
# 8-aligned nor uses `sd` is not thereby game code. Most such functions are
# 16-40 byte leaf accessors where GCC and MWCCPS2 happen to emit identical
# bytes, which is also why some already report MATCH. Membership is decided by
# the span, not by the instruction mix of an individual function.
# The fourth span is RenderWare Graphics 3.7 (core, world, the rp*/rt* plugins
# and the sky2 driver), prebuilt by Criterion with MWCCPS2 3.0.1 b119 and
# linked after Atlus's last unit (ed_res.c ends at 0x0038F950) and before the
# CRI span. Evidence: the module registration table and every rwID/memory-hint
# constant sit inside it; 291 functions between 0x003BDD00 and 0x00412520 are
# byte-exact from the RenderWare 3.7.0.2 source (src/renderware); the first
# function of the span, 0x0038F990, calls _rwerror/RwErrorSet; and the sky2
# DMA/VU code of code1_003a.c is driver code with no game counterpart.
# The fifth span is the hardware entry `_start` (0x00100008..0x00100218), Sony's
# crt0.s: it zeroes the GPRs, HI/LO, SA and FPRs, clears BSS, issues
# SetupThread/SetupHeap (syscalls 60/61), calls _InitSys and FlushCache, enables
# interrupts and enters main. It is hand-written assembler with no C form and
# no game code; no SDK archive member is available here to prove it byte for
# byte, so it is filed as unproven vendor code rather than as sony_sdk.
VENDOR_CODE_RANGES = (
    (0x00100008, 0x00100218),
    (0x0038F990, 0x00417510),
    (0x00417510, 0x0044E830),
    (0x004BD628, 0x0052D8C0),
    (0x0070C850, 0x0070E140),
)


def is_vendor_address(address) -> bool:
    """True when a retail address falls inside a prebuilt vendor library."""
    if address is None:
        return False
    if isinstance(address, str):
        try:
            address = int(address, 16)
        except ValueError:
            return False
    return any(low <= address < high for low, high in VENDOR_CODE_RANGES)


SDK_PROVENANCE = REPO / "config" / "sdk_symbol_provenance.txt"
SDK_RECORD_RE = re.compile(
    r"(?P<name>[A-Za-z_]\w*) = 0x(?P<address>[0-9A-Fa-f]{8}); // "
    r"archive:(?P<archive>[^:;]+):(?P<member>[^;]+); "
    r"size:(?P<size>\d+); canonical_sha256:(?P<sha256>[0-9a-f]{64})"
)


@lru_cache(maxsize=1)
def sony_sdk_provenance() -> dict[int, dict]:
    """Archive-proven Sony symbols; names or sdk-prefixed game files are not proof."""
    records = {}
    for number, line in enumerate(SDK_PROVENANCE.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        match = SDK_RECORD_RE.fullmatch(line)
        if match is None:
            raise ValueError(f"{SDK_PROVENANCE}:{number}: invalid SDK provenance")
        record = match.groupdict()
        address = int(record.pop("address"), 16)
        record["size"] = int(record["size"])
        if address in records or record["size"] <= 0:
            raise ValueError(f"{SDK_PROVENANCE}:{number}: duplicate address or invalid size")
        records[address] = record
    return records


def code_origin(rel_file: str | None, address: int | str | None = None) -> str:
    """Function-level attribution shared by recovery, linking and published reports.

    Exact archive evidence wins over generic mixed-owner paths. Unproven vendor
    functions remain third_party; neither compiler family nor sdk*.c naming
    establishes Sony authorship. A source-less non-vendor stays unclassified.
    """
    if isinstance(address, str):
        try:
            address = int(address, 16)
        except ValueError:
            address = None
    if address in sony_sdk_provenance():
        return "sony_sdk"
    if is_vendor_address(address) or (rel_file is not None and is_third_party(rel_file)):
        return "third_party"
    return "main" if rel_file is not None else "unclassified"


def _die(message: str) -> None:
    raise SystemExit(f"verify: {message}")


def _read_json(path: Path) -> dict:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as error:
        _die(f"cannot read {path.relative_to(REPO)}: {error}")


def _parse_int(value: int | str) -> int:
    return value if isinstance(value, int) else int(value, 0)


def load_config() -> dict:
    """Load committed defaults, then local overrides, then P4 environment."""
    cfg: dict = {}
    for name in ("verify_config.json", "verify_config.local.json"):
        path = TOOLS / name
        if path.is_file():
            loaded = _read_json(path)
            if not isinstance(loaded, dict):
                _die(f"{name} must contain a JSON object")
            cfg.update(loaded)
    for key, env_name in (("mwcc", "P4_MWCC"), ("retail_elf", "P4_RETAIL_ELF")):
        if os.environ.get(env_name):
            cfg[key] = os.environ[env_name]
    cfg["mwcc_versions"] = compiler_versions(cfg)
    missing = [key for key in ("mwcc", "retail_elf") if not cfg.get(key)]
    if missing:
        _die("missing config value(s): %s\n"
             "Set P4_MWCC / P4_RETAIL_ELF or create tools/verify_config.local.json, e.g.\n"
             '  {"mwcc": "D:/mwcc/mwccps2.exe",\n'
             '   "retail_elf": "D:/p4/SLUS_217.82"}' % ", ".join(missing))
    if not isinstance(cfg.get("compile_flags"), list) or not all(
            isinstance(flag, str) and flag for flag in cfg["compile_flags"]):
        _die("compile_flags must be a non-empty JSON string array")
    for key in ("mwcc", "retail_elf"):
        if not isinstance(cfg[key], str) or not Path(cfg[key]).is_file():
            _die(f"{key} does not exist: {cfg[key]}")
    return cfg


def _cstr(blob: bytes, offset: int) -> str:
    end = blob.find(b"\0", offset)
    return blob[offset:end if end >= 0 else len(blob)].decode("ascii", "replace")


def elf_sections(data: bytes) -> tuple[str, list[dict]]:
    if len(data) < 52 or data[:4] != b"\x7fELF":
        raise ValueError("not an ELF32 file")
    if data[4] != 1 or data[5] not in (1, 2):
        raise ValueError("unsupported ELF class or byte order")
    endian = "<" if data[5] == 1 else ">"
    header = struct.unpack_from(endian + "HHIIIIIHHHHHH", data, 16)
    shoff, shentsize, shnum, shstrndx = header[5], header[10], header[11], header[12]
    if not shnum:
        return endian, []
    if shentsize < 40 or shoff + shentsize * shnum > len(data) or shstrndx >= shnum:
        raise ValueError("invalid ELF section-header table")
    sections = []
    for index in range(shnum):
        fields = struct.unpack_from(endian + "IIIIIIIIII", data, shoff + index * shentsize)
        sections.append(dict(idx=index, name_off=fields[0], type=fields[1], flags=fields[2],
                             addr=fields[3], offset=fields[4], size=fields[5],
                             link=fields[6], info=fields[7], addralign=fields[8],
                             entsize=fields[9]))
    strings = sections[shstrndx]
    if strings["offset"] + strings["size"] > len(data):
        raise ValueError("invalid ELF section-name table")
    names = data[strings["offset"]:strings["offset"] + strings["size"]]
    for section in sections:
        section["name"] = _cstr(names, section["name_off"]) if section["name_off"] < len(names) else ""
    return endian, sections


class ObjectFile:
    """A relocatable ELF object with function-relative relocation records."""
    def __init__(self, path: Path):
        self.data = path.read_bytes()
        self.endian, self.sections = elf_sections(self.data)
        self.sh = self.sections  # Compatibility with the shared build/link planner.
        self.symtabs: dict[int, list[dict]] = {}
        self.symbols: list[dict] = []
        for section in self.sections:
            if section["type"] not in (2, 11):
                continue
            if section["link"] >= len(self.sections) or section["offset"] + section["size"] > len(self.data):
                raise ValueError("invalid ELF symbol table")
            strings = self.sections[section["link"]]
            blob = self.data[strings["offset"]:strings["offset"] + strings["size"]]
            entsize = section["entsize"] or 16
            if entsize < 16:
                raise ValueError("invalid ELF symbol size")
            symbols = []
            for index in range(section["size"] // entsize):
                offset = section["offset"] + index * entsize
                name, value, size, info, _other, shndx = struct.unpack_from(
                    self.endian + "IIIBBH", self.data, offset)
                symbols.append(dict(name=_cstr(blob, name) if name < len(blob) else "",
                                    value=value, size=size, shndx=shndx, info=info))
            self.symtabs[section["idx"]] = symbols
            self.symbols.extend(symbols)

    def function(self, name: str) -> tuple[bytes, list[dict]]:
        candidates = [symbol for symbol in self.symbols if symbol["name"] == name
                      and symbol["size"] and symbol["shndx"] not in (0, 0xFFF1)]
        if not candidates:
            raise KeyError(name)
        symbol = candidates[0]
        if symbol["shndx"] >= len(self.sections):
            raise ValueError(f"symbol {name} has invalid section index")
        section = self.sections[symbol["shndx"]]
        start, end = section["offset"] + symbol["value"], section["offset"] + symbol["value"] + symbol["size"]
        if end > len(self.data):
            raise ValueError(f"symbol {name} extends beyond object")
        relocations = []
        for relsec in self.sections:
            if relsec["type"] != 9 or relsec["info"] != section["idx"]:
                continue
            if relsec["link"] not in self.symtabs:
                raise ValueError("relocation section has no usable symbol table")
            entries = relsec["entsize"] or 8
            if entries < 8 or relsec["offset"] + relsec["size"] > len(self.data):
                raise ValueError("invalid ELF relocation table")
            symtab = self.symtabs[relsec["link"]]
            for index in range(relsec["size"] // entries):
                offset, info = struct.unpack_from(self.endian + "II", self.data, relsec["offset"] + index * entries)
                if symbol["value"] <= offset < symbol["value"] + symbol["size"]:
                    rtype, symidx = info & 0xff, info >> 8
                    target = symtab[symidx] if symidx < len(symtab) else None
                    record = dict(offset=offset - symbol["value"], r_type=rtype,
                                  type=R_MIPS_NAMES.get(rtype, str(rtype)),
                                  symbol=target["name"] if target else None)
                    if target and not target["name"] and (target["info"] & 0xF) == 3:
                        record["target_section"] = target["shndx"]
                        record["target_value"] = target["value"]
                    relocations.append(record)
        return self.data[start:end], relocations


class RetailElf:
    """Validated Persona 4 USA executable and addressable PT_LOAD segment."""
    def __init__(self, path: str, target: dict, expected_sha1: str):
        self.data = Path(path).read_bytes()
        elf = target["elf"]
        expected_size = int(elf["size"])
        if len(self.data) != expected_size:
            _die(f"retail ELF size mismatch: got {len(self.data)}, expected {expected_size}")
        actual_sha1 = hashlib.sha1(self.data).hexdigest()
        if actual_sha1 != expected_sha1:
            _die(f"retail ELF sha1 mismatch: got {actual_sha1}, expected {expected_sha1}")
        if len(self.data) < 52 or self.data[:4] != b"\x7fELF" or self.data[4:6] != b"\x01\x01":
            _die("retail ELF must be a 32-bit little-endian ELF")
        fields = struct.unpack_from("<HHIIIIIHHHHHH", self.data, 16)
        elf_type, machine, _version, entry, phoff = fields[:5]
        phentsize, phnum = fields[8], fields[9]
        if (elf_type, machine, entry) != (2, 8, _parse_int(elf["entry"])):
            _die("retail ELF type, machine, or entry point does not match target layout")
        if phentsize < 32 or phoff + phentsize * phnum > len(self.data):
            _die("retail ELF program-header table is malformed")
        expected = (_parse_int(elf["load_offset"]), _parse_int(elf["load_vram"]), _parse_int(elf["load_size"]))
        loads = []
        for index in range(phnum):
            load = struct.unpack_from("<IIIIIIII", self.data, phoff + index * phentsize)
            ptype, offset, vaddr, _paddr, filesz, memsz, flags, _align = load
            if ptype == 1 and filesz and flags & 1:
                if offset + filesz > len(self.data):
                    _die("retail ELF PT_LOAD extends beyond file")
                if vaddr <= entry < vaddr + memsz:
                    loads.append((vaddr, offset, filesz))
        if len(loads) != 1 or (loads[0][1], loads[0][0], loads[0][2]) != expected:
            _die("retail ELF executable PT_LOAD does not match P4 USA layout")
        self.segs = loads

    def bytes_at(self, address: int, size: int) -> bytes:
        for vaddr, offset, filesz in self.segs:
            if vaddr <= address and address + size <= vaddr + filesz:
                start = offset + address - vaddr
                return self.data[start:start + size]
        raise ValueError(f"address {address:#x}+{size:#x} not in retail PT_LOAD")


def strip_line_comment(line: str) -> str:
    return line.split("//", 1)[0]


_CODE_TOKEN_RE = re.compile(r"//|/\*|[\"']")
# Literal bodies within one line: an escape consumes the next character, so
# the first quote not consumed this way closes the literal.
_LITERAL_BODY_RE = {
    "string": re.compile(r'(?:[^"\\]|\\.)*', re.S),
    "char": re.compile(r"(?:[^'\\]|\\.)*", re.S),
}


def sanitize_c_lines(lines: list[str]) -> list[str]:
    """Blank comments/literals without changing line or brace structure.

    Block comments continue across lines; an unterminated string or character
    literal ends at its line unless the line ends in a backslash escape. Every
    blanked character becomes one space, so columns are preserved."""
    output, state = [], "code"
    for line in lines:
        chars, index, size, escaped = [], 0, len(line), False
        while index < size:
            if state == "block":
                end = line.find("*/", index)
                stop = size if end < 0 else end + 2
                chars.append(" " * (stop - index)); index = stop
                if end >= 0: state = "code"
            elif state != "code":
                stop = _LITERAL_BODY_RE[state].match(line, index).end()
                if stop < size and line[stop] != "\\":
                    stop += 1; state = "code"  # the closing quote
                elif stop < size:
                    stop, escaped = size, True  # a dangling final backslash
                chars.append(" " * (stop - index)); index = stop
            else:
                token = _CODE_TOKEN_RE.search(line, index)
                if token is None:
                    chars.append(line[index:]); break
                start = token.start()
                chars.append(line[index:start])
                kind = token.group()
                if kind == "//":
                    chars.append(" " * (size - start)); break
                chars.append(" " * len(kind)); index = token.end()
                state = "block" if kind == "/*" else ("string" if kind == '"' else "char")
        output.append("".join(chars))
        if state in ("string", "char") and not escaped: state = "code"
    return output


def scan_markers(cpath: Path) -> list[dict]:
    try:
        lines = cpath.read_text(errors="replace").splitlines()
    except FileNotFoundError:
        # Concurrent lanes write and delete their own probe scratch files; a
        # source that vanished between the directory walk and this read has no
        # markers to contribute and must not abort the whole run.
        return []
    code_lines, markers, index = sanitize_c_lines(lines), [], 0
    while index < len(lines):
        marker = MARKER_RE.match(lines[index])
        if not marker:
            index += 1; continue
        address, name, cursor, header, knr_header = int(marker.group(2), 16), None, index + 1, "", ""
        if index + 1 < len(lines):
            asm_line = lines[index + 1].split("//", 1)[0].rstrip()
            asm_marker = INCLUDE_MARKER_RE.match(asm_line)
            if asm_marker:
                markers.append(dict(
                    addr=address, name=asm_marker.group(1), line=index + 1,
                    stub=False, nonmatching="NONMATCHING" in lines[index],
                    asm=True,
                ))
                index += 2
                continue
            # A function kept as near-miss C behind a conditional guard
            # (`#ifdef NON_MATCHING`, `#ifdef SKIP_ASM`, ...) with an
            # INCLUDE_ASM fallback in the `#else` arm. The object gets the exact
            # retail bytes, so a byte comparison always succeeds and would score
            # the row MATCH (or STALE_NONMATCHING, inviting someone to drop the
            # tag and inflate progress). What is actually true is that this
            # function is NOT yet matching C, so classify it as the assembly
            # fallback it is and keep the C body findable for whoever finishes it.
            # The floor explanation sits between the marker and the `#ifdef`, in
            # either comment style, and a scoped `#pragma` for the function may
            # sit there too, so skip blanks, comments and pragmas first. Use the
            # comment-stripped view so a `/* ... */` block is handled as well.
            probe = index + 1
            while probe < len(lines) and (
                not code_lines[probe].strip()
                or code_lines[probe].lstrip().startswith("#pragma")
            ):
                probe += 1
            if probe < len(lines) and re.match(
                r"#\s*(?:ifdef|ifndef|if)\b", code_lines[probe].strip()
            ):
                # Search to the NEXT marker rather than a fixed window: the C body
                # being preserved can be arbitrarily long (one is 435 lines).
                fallback, end = None, probe
                for look in range(probe + 1, len(lines)):
                    if MARKER_RE.match(lines[look]):
                        break
                    end = look
                    found = INCLUDE_MARKER_RE.match(lines[look].split("//", 1)[0].rstrip())
                    if found:
                        fallback = found
                        break
                if fallback:
                    markers.append(dict(
                        addr=address, name=fallback.group(1), line=index + 1,
                        stub=False, nonmatching=True, asm=True,
                    ))
                    index = end + 1
                    continue
        # Archive notes can be arbitrarily long; stop at a definition or the
        # next marker, not a fixed number of physical lines.
        while cursor < len(lines):
            if MARKER_RE.match(lines[cursor]): break
            code = code_lines[cursor].strip()
            if not code.startswith("#"):
                # Old-style definitions put typed parameter declarations
                # between the function signature and its opening brace. Keep
                # that signature while discarding the declarations' semicolons.
                if (not knr_header and ";" in code and "(" not in code
                        and code.strip() != ";" and header.rstrip().endswith(")")
                        and NAME_RE.search(header)):
                    knr_header = header
                header += " " + code
                opening = header.find("{")
                if opening >= 0:
                    header = (knr_header or header[:opening].rsplit(";", 1)[-1]) + header[opening:]
                    break
                header = header.rsplit(";", 1)[-1]
                if knr_header:
                    header = knr_header + header
            cursor += 1
        address_name = next(
            (found for found in ADDRESS_NAME_RE.finditer(header)
             if int(found.group(1), 16) == address), None
        )
        if address_name:
            name = address_name.group(0).split("(", 1)[0].strip()
        if not address_name:
            found = NAME_RE.search(header.split("{", 1)[0])
            if found: name = found.group(1)
        stub, end = False, cursor
        if name is not None:
            depth, body, opened = 0, [], False
            while end < len(lines):
                code = code_lines[end]; depth += code.count("{") - code.count("}"); body.append(lines[end])
                opened = opened or "{" in lines[end]
                if depth <= 0 and opened: break
                end += 1
            text = "\n".join(body)
            if "// TODO" in text or "/* TODO" in text:
                meat = [strip_line_comment(line).strip() for line in body]
                meat = [line for line in meat if line and line not in ("{", "}") and not line.startswith("return") and not re.match(r"^[A-Za-z_].*\)\s*\{?$", line)]
                stub = not meat
        markers.append(dict(addr=address, name=name, line=index + 1, stub=stub,
                            nonmatching="NONMATCHING" in lines[index]))
        index = end + 1 if name is not None else index + 1
    return markers


def mask_bytes(size: int, relocations: list[dict]) -> bytearray:
    mask = bytearray(size)
    for relocation in relocations:
        for offset in range(RELOC_MASK_SIZE.get(relocation["r_type"], 0)):
            where = relocation["offset"] + offset
            if 0 <= where < size: mask[where] = 1
    return mask


def compare(body: bytes, relocations: list[dict], retail: bytes) -> tuple[int, list[int]]:
    mask = mask_bytes(len(body), relocations)
    differences = [index for index, byte in enumerate(body)
                   if not mask[index] and (retail[index] if index < len(retail) else None) != byte]
    return len(differences), differences[:16]


def fishing_stack_layout_diagnostic(body: bytes, relocations: list[dict], retail: bytes) -> dict:
    """One historical probe; report only categorical comparisons, never instruction values."""
    offsets = (0, 328, 420, 512, 604, 720, 816)
    if len(body) != 828 or len(retail) != 832 or any(retail[len(body):]):
        return {"available": False}
    if compare(body, relocations, retail) != (len(offsets), list(offsets)):
        return {"available": False}
    mask = mask_bytes(len(body), relocations)
    # Do not classify even a partly masked instruction, or an unknown relocation
    # at/overlapping one of these instruction words.
    if (any(any(mask[offset:offset + 4]) for offset in offsets)
            or any(any(offset - 3 <= reloc["offset"] < offset + 4 for offset in offsets)
                   for reloc in relocations)):
        return {"available": False}

    def decode(data, offset):
        word = struct.unpack_from("<I", data, offset)[0]
        imm = word & 0xFFFF
        return (word >> 26, (word >> 21) & 31, (word >> 16) & 31,
                imm - 0x10000 if imm & 0x8000 else imm)

    old = [decode(retail, offset) for offset in offsets]
    new = [decode(body, offset) for offset in offsets]
    same_form = all(a[:3] == b[:3] for a, b in zip(old, new))
    def stack_address(fields):
        opcode, source, destination, _ = fields
        return opcode in (9, 25) and source == 29

    frame_pair = all(stack_address(fields) and fields[2] == 29
                     for fields in (old[0], old[-1], new[0], new[-1]))
    repeated_address = (all(stack_address(fields) and fields[2] != 29
                            for fields in old[1:-1] + new[1:-1])
                        and len({fields[:3] for fields in old[1:-1] + new[1:-1]}) == 1)
    result = {
        "available": True,
        "same_instruction_forms": same_form,
        "frame_adjust_pair": frame_pair,
        "repeated_stack_address": repeated_address,
        "all_second_argument_addresses": repeated_address and old[1][2] == 5,
    }
    if same_form and frame_pair:
        inverse = (old[0][3] < 0 and new[0][3] < 0
                   and old[0][3] == -old[-1][3] and new[0][3] == -new[-1][3])
        result["inverse_frame_adjustments"] = inverse
        if inverse:
            growth = new[-1][3] - old[-1][3]
            result["frame_grew"] = growth > 0
            if repeated_address:
                deltas = [b[3] - a[3] for a, b in zip(old[1:-1], new[1:-1])]
                result["uniform_address_delta"] = len(set(deltas)) == 1
                result["address_delta_matches_frame_growth"] = all(delta == growth for delta in deltas)
                result["address_delta_opposes_frame_growth"] = all(delta == -growth for delta in deltas)
    return result


def decode_reloc_values(relocations: list[dict], retail: bytes, body: bytes = b"") -> list[dict]:
    for relocation in relocations:
        offset = relocation["offset"] & ~3
        if offset + 4 > len(retail): continue
        word = struct.unpack_from("<I", retail, offset)[0]
        if relocation["r_type"] == 4: relocation["retail_target"] = f"{(word & 0x03ffffff) << 2:#010x}"
        elif relocation["r_type"] in (5, 6, 7):
            relocation["retail_imm"] = f"{word & 0xffff:#06x}"
            # The candidate's immediate is the relocation addend (MWCC emits REL,
            # not RELA): what the linker adds to the symbol's address. Kept so a
            # wrong-but-plausible symbol can be caught without a full link.
            if offset + 4 <= len(body):
                relocation["addend"] = f"{struct.unpack_from('<I', body, offset)[0] & 0xffff:#06x}"
    return relocations


SYMBOL_ADDRESSES_PATH = REPO / "config" / "symbols_recovered.txt"


def symbol_addresses() -> tuple[int | None, dict[str, int]]:
    """gp and every data symbol the linker will define, from the recovered symbol
    table; a symbol whose name encodes its own address resolves without an entry."""
    gp, table = None, {}
    if SYMBOL_ADDRESSES_PATH.is_file():
        for line in SYMBOL_ADDRESSES_PATH.read_text().splitlines():
            found = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+).*?type:(\w+)", line)
            if not found: continue
            if found.group(3) == "gp": gp = int(found.group(2), 16)
            elif found.group(3) == "data": table[found.group(1)] = int(found.group(2), 16)
    return gp, table


def resolve_symbol(name: str, gp: int | None, table: dict[str, int]) -> int | None:
    if name in table: return table[name]
    encoded = re.fullmatch(r"(?:func|FUN|D|DAT|jtbl|LAB)_([0-9a-fA-F]{8})(?:_abs)?", name)
    if encoded: return int(encoded.group(1), 16)
    gp_relative = re.fullmatch(r"[a-z]Gp([0-9a-f]{8})", name)
    if gp_relative and gp is not None:
        return gp + struct.unpack("<i", struct.pack("<I", int(gp_relative.group(1), 16)))[0]
    return None


def wrong_symbol_relocations(result: dict, gp: int | None, table: dict[str, int]) -> list[str]:
    """Relocations of a MATCH function whose symbol+addend cannot produce the
    immediate retail encodes. Byte comparison masks these fields, so a sibling
    symbol a few bytes off scores MATCH; the link would catch it only for units
    that are link-eligible, and the b119 units are not."""
    problems, pending_hi = [], None
    for reloc in result.get("relocations", []):
        rtype, name = reloc["r_type"], reloc.get("symbol") or ""
        if rtype not in (5, 6, 7) or "retail_imm" not in reloc or "addend" not in reloc:
            pending_hi = None
            continue
        address = resolve_symbol(name, gp, table)
        if address is None:
            pending_hi = None
            continue
        retail_imm, addend = int(reloc["retail_imm"], 16), int(reloc["addend"], 16)
        signed = addend - 0x10000 if addend & 0x8000 else addend
        if rtype == 7:
            if gp is None: continue
            displacement = address - gp + signed
            expected = displacement & 0xffff
            if not -0x8000 <= displacement < 0x8000:
                # Only the low half is compared, so a symbol a multiple of 64K
                # away from the real one (D_008872F8 for the float at 0x7672F8)
                # would otherwise pass; nothing outside gp's reach can be right.
                problems.append(f"+{reloc['offset']}: gp-relative {name}{signed:+#x} is {displacement:#x} from gp, out of reach")
            elif expected != retail_imm:
                problems.append(f"+{reloc['offset']}: gp-relative {name}{signed:+#x} encodes {expected:#06x}, retail {retail_imm:#06x}")
            pending_hi = None
        elif rtype == 5:
            pending_hi = (name, addend, reloc)
        else:
            if pending_hi and pending_hi[0] == name:
                value = address + (pending_hi[1] << 16) + signed
                expected_hi = ((value + 0x8000) >> 16) & 0xffff
                hi_retail = int(pending_hi[2]["retail_imm"], 16)
                if expected_hi != hi_retail:
                    problems.append(f"+{pending_hi[2]['offset']}: %hi({name}{signed:+#x}) encodes {expected_hi:#06x}, retail {hi_retail:#06x}")
            expected = (address + signed) & 0xffff
            if expected != retail_imm:
                problems.append(f"+{reloc['offset']}: %lo({name}{signed:+#x}) encodes {expected:#06x}, retail {retail_imm:#06x}")
            pending_hi = None
    return problems


def window_for(address: int, boundaries: list[int]) -> int | None:
    index = bisect.bisect_right(boundaries, address)
    return boundaries[index] - address if index < len(boundaries) else None


def _mwccgap_command(cpath: Path, cfg: dict, output: Path) -> list[str]:
    mwccgap = TOOLS / "mwccgap" / "mwccgap.py"
    flags = [
        "--mwcc-path", unit_compiler(cpath, cfg),
        "--asm-dir-prefix", str(REPO),
        "--symbol-map", str(REPO / "config" / "symbol_addrs.txt"),
        "--macro-inc-path", str(REPO / "asm" / "macro.inc"),
        "--as-march", "r5900", "--as-mabi", "eabi",
        *unit_compile_flags(cpath, cfg["compile_flags"]),
    ]
    as_path = cfg.get("as_path") or os.environ.get("P4_AS")
    if as_path:
        flags[0:0] = ["--as-path", str(as_path)]
    return [sys.executable, str(mwccgap), str(cpath), str(output), *flags]


def _compile(cpath: Path, cfg: dict, output: Path) -> tuple[bool, str]:
    process = subprocess.run(
        _mwccgap_command(cpath, cfg, output),
        cwd=REPO,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    return process.returncode == 0 and output.is_file(), process.stdout


# Part of P4 was not built with Metrowerks.  Functions whose retail prologue
# saves callee-saved `$s` registers with `sd` rather than `sq` come from
# ee-gcc 2.96, and MWCCPS2 cannot reproduce them at any optimisation level.
# Those translation units are listed in config/gcc_units.txt and compiled with
# tools/eegcc_shim.py instead.  The split is per translation unit because the
# two compilers separate cleanly by file in this game.
#
# mwccgap is not used for them: it splices assembly through MWCC's `asm void
# f() {}` extension, which GCC cannot parse.  The shim splices the same
# assembly as file-scope `__asm__`, which keeps retail's function order.
GCC_UNITS_PATH = REPO / "config" / "gcc_units.txt"
_GCC_UNITS: set[str] | None = None


# The loaders below publish each table only once it is complete: verification
# runs files on worker threads, and a half-filled table would silently give a
# unit the default compiler or flags.
def gcc_units() -> set[str]:
    global _GCC_UNITS
    if _GCC_UNITS is None:
        units = set()
        if GCC_UNITS_PATH.is_file():
            for line in GCC_UNITS_PATH.read_text().splitlines():
                line = line.split("#", 1)[0].strip()
                if line:
                    units.add(line)
        _GCC_UNITS = units
    return _GCC_UNITS


def is_gcc_unit(cpath: Path) -> bool:
    try:
        return cpath.resolve().relative_to(REPO).as_posix() in gcc_units()
    except ValueError:
        return False


# A second per-unit split, this time inside MWCC: retail built some translation
# units with the "optimize for speed" variant (`-O2,p`).  It is a command-line
# state -- no #pragma spelling reaches it, and it survives a later `#pragma
# optimization_level N` -- so it has to be carried per unit.  Measured
# 2026-09-02: a global `-O2,p` verify loses 962 matched functions, while the
# units in config/speed_units.txt lose none and only they show the `,p`
# signature (an alignment nop after a filled back-edge delay slot).
SPEED_UNITS_PATH = REPO / "config" / "speed_units.txt"
_SPEED_UNITS: set[str] | None = None


def speed_units() -> set[str]:
    global _SPEED_UNITS
    if _SPEED_UNITS is None:
        units = set()
        if SPEED_UNITS_PATH.is_file():
            for line in SPEED_UNITS_PATH.read_text().splitlines():
                line = line.split("#", 1)[0].strip()
                if line:
                    units.add(line)
        _SPEED_UNITS = units
    return _SPEED_UNITS


def is_speed_unit(cpath: Path) -> bool:
    try:
        return cpath.resolve().relative_to(REPO).as_posix() in speed_units()
    except ValueError:
        return False


# A third per-unit split: the compiler BUILD.  The RenderWare-derived block
# contains functions that MWCCPS2 3.0.1 b210 cannot produce at any option
# (`movz` conditional moves, measured 2026-09-03: every `-O` level, `,p`, C and
# C++) while the 2003-2005 builds b74/b119/b151 emit them byte-exact from a
# one-line ternary.  Retail linked prebuilt RenderWare objects next to Atlus's
# b210 code, so the compiler is carried per unit here, the same way
# config/gcc_units.txt carries ee-gcc units and config/speed_units.txt carries
# `-O2,p`.  Each line is `<unit path> <version key>`; the key names an entry of
# `mwcc_versions` in the local config (or the environment variable
# `P4_MWCC_<KEY>` with non-alphanumerics folded to `_`).  A unit that names a
# version with no configured compiler is an error, never a silent fallback to
# b210: that would score its functions against the wrong compiler.
COMPILER_UNITS_PATH = REPO / "config" / "compiler_units.txt"
_COMPILER_UNITS: dict[str, str] | None = None


def compiler_units() -> dict[str, str]:
    global _COMPILER_UNITS
    if _COMPILER_UNITS is None:
        units = {}
        if COMPILER_UNITS_PATH.is_file():
            for line in COMPILER_UNITS_PATH.read_text().splitlines():
                line = line.split("#", 1)[0].strip()
                if not line:
                    continue
                parts = line.split()
                if len(parts) != 2:
                    _die(f"{COMPILER_UNITS_PATH.name}: expected `<unit> <version>`, got {line!r}")
                units[parts[0]] = parts[1]
        _COMPILER_UNITS = units
    return _COMPILER_UNITS


def _version_env_name(key: str) -> str:
    return "P4_MWCC_" + re.sub(r"[^A-Za-z0-9]", "_", key).upper()


def compiler_versions(cfg: dict) -> dict[str, str]:
    """Version key -> compiler path, from config `mwcc_versions` plus environment."""
    versions = dict(cfg.get("mwcc_versions") or {})
    for key in set(compiler_units().values()) | set(versions):
        env = os.environ.get(_version_env_name(key))
        if env:
            versions[key] = env
    return versions


def unit_compiler(cpath: Path, cfg: dict) -> str:
    """The compiler binary this unit is verified and built with."""
    try:
        relative = cpath.resolve().relative_to(REPO).as_posix()
    except ValueError:
        return cfg["mwcc"]
    key = compiler_units().get(relative)
    if key is None:
        return cfg["mwcc"]
    path = (cfg.get("mwcc_versions") or compiler_versions(cfg)).get(key)
    if not path or not Path(path).is_file():
        _die(f"{relative} is built with compiler version {key!r}, which is not configured: "
             f"add it to `mwcc_versions` in tools/verify_config.local.json / "
             f"tools/build_config.local.json or set {_version_env_name(key)}")
    return path


# Extra compile flags per compiler version, `config/version_flags.txt`:
# `<version key> <flag> [flag ...]`, appended to the flags of every unit
# compiler_units.txt maps to that key. The RenderWare block (the b119 units)
# is built against the vendored RenderWare 3.7 headers under include/rw.
VERSION_FLAGS_PATH = REPO / "config" / "version_flags.txt"
_VERSION_FLAGS: dict[str, list[str]] | None = None


def version_flags() -> dict[str, list[str]]:
    global _VERSION_FLAGS
    if _VERSION_FLAGS is None:
        flags: dict[str, list[str]] = {}
        if VERSION_FLAGS_PATH.is_file():
            for line in VERSION_FLAGS_PATH.read_text().splitlines():
                line = line.split("#", 1)[0].strip()
                if not line:
                    continue
                key, *extra = line.split()
                flags.setdefault(key, []).extend(extra)
        _VERSION_FLAGS = flags
    return _VERSION_FLAGS


def unit_compile_flags(cpath: Path, flags: list[str]) -> list[str]:
    """`-O<n>` becomes `-O<n>,p` for speed units; units built with a non-default
    compiler version get that version's extra flags; everything else is unchanged."""
    out = list(flags)
    try:
        key = compiler_units().get(cpath.resolve().relative_to(REPO).as_posix())
    except ValueError:
        key = None
    if key is not None:
        # A version's own `-O<n>` replaces the default level (the RenderWare
        # block is `-O4`); its other flags are appended.
        extra = version_flags().get(key, [])
        level = [f for f in extra if re.fullmatch(r"-O[0-4]", f)]
        if level:
            out = [level[-1] if re.fullmatch(r"-O[0-4]", f) else f for f in out]
        out.extend(f for f in extra if not re.fullmatch(r"-O[0-4]", f))
    if is_speed_unit(cpath):
        out = [f + ",p" if re.fullmatch(r"-O[0-4]", f) else f for f in out]
    return out


def _compile_gcc(cpath: Path, cfg: dict, output: Path) -> tuple[bool, str]:
    # The ee-gcc units are vendor code and the CRI ones need their own header
    # roots, the way the RenderWare block needs `include/rw/*`.  Those sets
    # are declared in config/version_flags.txt like every other
    # compiler-specific flag list; only the `-I` entries are taken, because
    # the shim pins the optimisation level itself.
    #
    # The key is per unit, not per compiler, because two independent
    # reconstructions of CRI's library live side by side - one from the RECVX
    # decompilation, one from RE4's - and each brings its own `cri_xpt.h` and
    # `sj.h`.  A single shared include path would silently give one tree the
    # other's headers, and they disagree: RE4's `Sint32` is `signed long`,
    # which is 4 bytes on GameCube and 8 here.
    try:
        key = compiler_units().get(cpath.resolve().relative_to(REPO).as_posix())
    except ValueError:
        key = None
    includes = [flag for flag in version_flags().get(key or "eegcc296", [])
                if flag.startswith("-I")]
    shim = TOOLS / "eegcc_shim.py"
    process = subprocess.run(
        [sys.executable, str(shim), "-c", *cfg["compile_flags"], *includes,
         "-o", str(output), str(cpath)],
        cwd=REPO,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    return process.returncode == 0 and output.is_file(), process.stdout



def compile_object(
    cpath: Path,
    cfg: dict,
    objdir: Path | None = None,
) -> tuple[ObjectFile | None, str]:
    """Compile one source file (one translation unit)."""
    if objdir is None:
        objdir = Path(tempfile.mkdtemp(prefix="p4-verify-"))
    relative = cpath.relative_to(REPO)
    output = objdir / (relative.as_posix().replace("/", "_") + ".o")
    output.parent.mkdir(parents=True, exist_ok=True)
    if is_gcc_unit(cpath):
        compiled, log = _compile_gcc(cpath, cfg, output)
    else:
        compiled, log = _compile(cpath, cfg, output)
    return (ObjectFile(output) if compiled else None), log


def verify_file(
    cpath: Path,
    cfg: dict,
    retail: RetailElf,
    boundaries: list[int],
    objdir: Path,
    markers: list[dict] | None = None,
    fishing_stack_diagnostic: bool = False,
) -> list[dict]:
    relative = cpath.relative_to(REPO)
    if markers is None: markers = scan_markers(cpath)
    if not markers: return []
    output = objdir / (relative.as_posix().replace("/", "_") + ".o")
    if is_gcc_unit(cpath):
        compiled, log = _compile_gcc(cpath, cfg, output)
    else:
        compiled, log = _compile(cpath, cfg, output)
    if not compiled:
        return [dict(file=str(relative), **marker, status="COMPILE_ERROR", detail=log.strip()[:400]) for marker in markers]
    obj, results = ObjectFile(output), []
    for marker in markers:
        entry = dict(file=str(relative), addr=f"{marker['addr']:08x}", name=marker["name"], line=marker["line"])
        if marker["stub"]: entry["status"] = "STUB"
        elif not marker["name"]: entry.update(status="NO_SYMBOL", detail="could not parse function name after marker")
        else:
            window = window_for(marker["addr"], boundaries)
            if window is None or window > 0x10000:
                entry.update(status="UNKNOWN_ADDR", detail="no plausible function boundary above marker address")
            else:
                try: body, relocs = obj.function(marker["name"])
                except KeyError: entry["status"] = "NO_SYMBOL"
                else:
                    target = retail.bytes_at(marker["addr"], window)
                    difference, first = compare(body, relocs, target)
                    tail = target[len(body):]
                    entry.update(object_size=len(body), window=window, normalized_diff=difference)
                    if difference or len(body) > window or any(tail):
                        entry["status"] = "NONMATCHING" if marker["nonmatching"] else ("SIZE_MISMATCH" if not difference else "MISMATCH")
                        if difference: entry["first_diffs"] = first
                    elif marker.get("asm"):
                        # An INCLUDE_ASM fallback reproduces retail by construction:
                        # it IS the extracted assembly. It is tracked and byte-correct,
                        # but it is NOT decompiled C, so it must never be counted as
                        # MATCH or the progress metric becomes meaningless. This is
                        # checked BEFORE the stale-tag branch: such a row always
                        # compares equal, so otherwise it would read as
                        # STALE_NONMATCHING and invite someone to drop a tag that is
                        # still true.
                        entry.update(status="ASM", detail="assembly fallback; not yet decompiled to C")
                    elif marker["nonmatching"]:
                        entry.update(status="STALE_NONMATCHING", detail="function now matches; remove the NONMATCHING tag")
                    else: entry["status"] = "MATCH"
                    if (fishing_stack_diagnostic and entry["status"] == "MISMATCH"
                            and relative.as_posix() == "src/cmmScript.c"
                            and marker["addr"] == 0x24BB00 and marker["name"] == "cmmScriptSpawnHandle"):
                        entry["fishing_stack_layout"] = fishing_stack_layout_diagnostic(body, relocs, target)
                    entry["relocations"] = decode_reloc_values(relocs, target, body)
        results.append(entry)
    return results

def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", help="specific .c files (default: all of src/)")
    parser.add_argument("--json", metavar="PATH", help="write full JSON report")
    parser.add_argument("--show-mismatches", action="store_true", help="print non-MATCH/non-STUB detail")
    parser.add_argument("--skip-gcc-units", action="store_true",
                        help="omit config/gcc_units.txt units, for an "
                             "environment with no ee-gcc toolchain")
    parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 1,
                        help="files compiled concurrently (default: CPU count)")
    parser.add_argument("--fishing-stack-diagnostic", action="store_true",
                        help="categorical comparison for the exact historical fishing probe only")
    args = parser.parse_args()
    if args.fishing_stack_diagnostic and (not args.json or
            [Path(file).resolve() for file in args.files] != [REPO / "src/cmmScript.c"]):
        parser.error("--fishing-stack-diagnostic requires --json and only src/cmmScript.c")
    cfg, target, windows = load_config(), _read_json(TARGET), _read_json(FUNCTION_WINDOWS)
    if windows.get("program") != "SLUS_217.82" or windows.get("sha1") != target["elf"]["sha1"]:
        _die("slus21782_functions.json does not describe the configured P4 USA target")
    retail = RetailElf(cfg["retail_elf"], target, windows["sha1"])

    # config/gcc_units.txt units used to be excluded here. That was written
    # when every one of them held nothing but INCLUDE_ASM: scoring them would
    # have reported COMPILE_ERROR wherever the ee-gcc toolchain was absent,
    # CI included, and MATCH on a developer machine that happened to have it,
    # so the same tree graded differently in two places for no gain.
    #
    # The CRI units under src/cri broke that premise. They are real
    # reconstructed C that compiles to retail's bytes, so excluding them
    # would hide genuine matches and, worse, leave those addresses owned by a
    # unit nothing ever verifies. The toolchain is a build requirement now
    # rather than an optional extra, and `--skip-gcc-units` remains for an
    # environment that truly cannot supply one.
    source_files = sorted(
        path for path in (REPO / "src").rglob("*.c")
        if not is_generated(path)
        and not (args.skip_gcc_units and is_gcc_unit(path))
    )
    requested = [Path(file).resolve() for file in args.files] if args.files else source_files
    files: list[Path] = list(requested)

    bounds = {int(address, 16) for address in windows["windows"]}
    bounds.update(int(address, 16) + size for address, size in windows["windows"].items() if size)
    scanned = {path: scan_markers(path) for path in source_files}
    for markers in scanned.values():
        bounds.update(marker["addr"] for marker in markers)
    results: list[dict] = []
    boundaries = sorted(bounds)
    # Each file is one compiler subprocess writing its own uniquely named
    # object, so files verify independently; map() keeps the report order.
    with tempfile.TemporaryDirectory(prefix="p4verify_") as directory, \
            ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        for file_results in pool.map(
                lambda path: verify_file(path, cfg, retail, boundaries, Path(directory),
                                         scanned.get(path), args.fishing_stack_diagnostic), files):
            results.extend(file_results)
    counts: dict[str, int] = {}
    for result in results: counts[result["status"]] = counts.get(result["status"], 0) + 1
    first_party = [
        r for r in results
        if code_origin(r["file"], r.get("addr")) == "main"
    ]
    fp_counts: dict[str, int] = {}
    for result in first_party: fp_counts[result["status"]] = fp_counts.get(result["status"], 0) + 1
    order = ("MATCH", "ASM", "STUB", "NONMATCHING", "STALE_NONMATCHING", "MISMATCH", "SIZE_MISMATCH", "NO_SYMBOL", "COMPILE_ERROR", "UNKNOWN_ADDR")
    print(f"functions scanned: {len(results)}")
    for status in order:
        if counts.get(status): print(f"  {status:<18} {counts[status]}")
    # First-party is the decomp's actual goal; rw/cri/sce, the C runtime, and the
    # prebuilt vendor libraries in VENDOR_CODE_RANGES are code we did not write,
    # tracked only because they occupy retail windows.
    fp_match = fp_counts.get("MATCH", 0)
    fp_pct = f" ({100 * fp_match / len(first_party):.1f}%)" if first_party else ""
    print(f"first-party functions scanned: {len(first_party)}")
    print(f"  {'MATCH':<18} {fp_match}{fp_pct}")
    for status in order[1:]:
        if fp_counts.get(status): print(f"  {status:<18} {fp_counts[status]}")
    for origin, label in (("sony_sdk", "Sony PS2 SDK"), ("third_party", "other third-party")):
        selected = [r for r in results if code_origin(r["file"], r.get("addr")) == origin]
        print(f"{label} functions scanned: {len(selected)}")
        for status in order:
            count = sum(r["status"] == status for r in selected)
            if count:
                print(f"  {status:<18} {count}")
    # Relocation TARGETS are masked by the byte comparison, so a call to the
    # wrong function is invisible to `normalized_diff` -- it matches per-function
    # and then corrupts the linked image by exactly that one jal word. Where the
    # callee's symbol name encodes an address, cross-check it against the target
    # retail actually calls. This caught a real defect (nmCmdList func_002bbdd0
    # calling func_00278170 where retail calls func_002781e0) that had passed
    # per-function verification and broke the byte-exact image.
    # Functions ported under their library names (the RenderWare block keeps
    # `_rwChunkGroupOpen` rather than func_003e46e0) are located by their
    # marker, so a call to such a name is checked the same way.
    defined_at = {}
    for result in results:
        if result.get("name") and isinstance(result.get("addr"), str):
            defined_at.setdefault(result["name"], int(result["addr"], 16))
    wrong_callees = []
    for result in results:
        # Only meaningful where our layout already agrees with retail. On a
        # NONMATCHING function the instruction at the same offset need not be a
        # call at all, so `retail_target` decodes to a garbage address and the
        # comparison would cry wolf.
        if result["status"] != "MATCH":
            continue
        for reloc in result.get("relocations", []):
            target = reloc.get("retail_target")
            symbol = reloc.get("symbol", "") or ""
            named = re.fullmatch(r"(?:func|FUN)_([0-9a-fA-F]{8})", symbol)
            callee = int(named.group(1), 16) if named else defined_at.get(symbol)
            if not target or callee is None:
                continue
            if callee != int(target, 16):
                wrong_callees.append((result, reloc))
    if wrong_callees:
        print(f"WRONG CALLEE: {len(wrong_callees)} relocation(s) name a function other than the one retail calls")
        for result, reloc in wrong_callees:
            print(f"  {result['file']}:{result.get('line', '?')} {result.get('name')} "
                  f"+{reloc['offset']}: calls {reloc['symbol']}, retail calls {reloc['retail_target']}")
    # Data symbols have the same blind spot: %hi/%lo and gp-relative immediates
    # are masked, so a MATCH can name a symbol whose address plus addend does
    # not produce retail's immediate. The full link exposes that only for
    # link-eligible units; the b119 units are not linked, and three of their
    # functions carried a sibling symbol off by 8..0xC04 bytes until this check.
    gp, table = symbol_addresses()
    wrong_symbols = []
    for result in results:
        if result["status"] != "MATCH":
            continue
        for problem in wrong_symbol_relocations(result, gp, table):
            wrong_symbols.append((result, problem))
    if wrong_symbols:
        print(f"WRONG SYMBOL: {len(wrong_symbols)} relocation(s) name a data symbol whose address cannot encode retail's immediate")
        for result, problem in wrong_symbols:
            print(f"  {result['file']}:{result.get('line', '?')} {result.get('name')} {problem}")

    # ASM is a healthy in-progress state (byte-correct assembly fallback), so it
    # does not fail the run -- but it is deliberately excluded from MATCH above.
    # A wrong callee is a hard failure: it silently breaks the linked image.
    bad = [result for result in results if result["status"] not in ("MATCH", "ASM", "STUB", "NONMATCHING")]
    if wrong_callees:
        bad.append({"status": "WRONG_CALLEE", "file": "", "name": None, "addr": None})
    if wrong_symbols:
        bad.append({"status": "WRONG_SYMBOL", "file": "", "name": None, "addr": None})
    if args.show_mismatches:
        for result in bad:
            print(f"\n{result['status']}: {result['file']}:{result.get('line', '?')} {result.get('name')} @ {result.get('addr')}")
            if "normalized_diff" in result: print(f"  obj {result['object_size']}B window {result['window']}B normalized_diff {result['normalized_diff']} first {result.get('first_diffs', [])}")
            if result.get("detail"): print(f"  {result['detail']}")
    if args.json:
        by_origin = {
            origin: {
                status: sum(r["status"] == status for r in results
                            if code_origin(r["file"], r.get("addr")) == origin)
                for status in counts
            }
            for origin in ("main", "sony_sdk", "third_party", "unclassified")
        }
        Path(args.json).write_text(json.dumps(dict(
            summary=counts, summary_first_party=fp_counts,
            summary_by_origin=by_origin, results=results,
        ), indent=1) + "\n", encoding="utf-8")
        print(f"report: {args.json}")
    raise SystemExit(1 if bad else 0)

if __name__ == "__main__":
    main()
