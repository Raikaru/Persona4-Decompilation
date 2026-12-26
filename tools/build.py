#!/usr/bin/env python3
"""Persona 4 USA matching build driver.

Pipeline:
  verified retail ELF --extract--> image.bin
  matched src/*.c --mwccgap (locally configured MWCC + GNU R5900 assembler)--> objects
  unmatched ranges --GNU R5900 assembler--> objects, carved around linked C
  data ranges --.incbin image.bin--> objects
  all objects --selected linker--> a loadable image, then byte/hash checked against retail.

Machine-specific paths belong in tools/build_config.local.json (gitignored) or
the P4_MWCC, P4_RETAIL_ELF, P4_AS, and P4_OBJCOPY environment variables. Select
the GNU linker explicitly with --linker-backend gnu or P4_LINKER_BACKEND=gnu;
P4_LD overrides its executable using the existing GNU tool discovery. The
retail target identity and memory layout come from config/target.json.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BUILD = REPO / "build"
ASM = REPO / "asm"
OBJ = BUILD / "obj"
IMAGE = REPO / "image.bin"
TARGET_PATH = REPO / "config" / "target.json"
sys.path.insert(0, str(REPO / "tools"))
import verify as V  # noqa: E402
import asm as A  # noqa: E402
import build_cache as BC  # noqa: E402
from elf_text_runs import (Placement, SplitError, split_object, text_runs, localize_private_bridges,
                           validate_whole_object)  # noqa: E402
import gnu_link as G  # noqa: E402


def parse_int(value):
    return int(value, 0) if isinstance(value, str) else int(value)


def load_target():
    try:
        target = json.loads(TARGET_PATH.read_text(encoding="utf-8"))
        elf, image = target["elf"], target["image"]
        segments = target["segments"]
    except (OSError, ValueError, KeyError, TypeError) as exc:
        sys.exit(f"build: invalid {TARGET_PATH.relative_to(REPO)}: {exc}")
    required = ("filename", "size", "sha1", "entry", "gp", "load_offset", "load_vram", "load_size")
    if any(key not in elf for key in required) or any(key not in image for key in ("size", "sha1")):
        sys.exit("build: target.json is missing required ELF or image metadata")
    normalized = []
    for segment in segments:
        try:
            start, end = parse_int(segment["start"]), parse_int(segment["end"])
            name = segment["name"]
        except (KeyError, TypeError, ValueError) as exc:
            sys.exit(f"build: invalid target segment: {exc}")
        if not isinstance(name, str) or start >= end:
            sys.exit("build: target.json has an invalid segment range")
        normalized.append((name, "code" if name.startswith("code") else "data", start, end))
    vram, image_size = parse_int(elf["load_vram"]), parse_int(image["size"])
    if parse_int(elf["load_size"]) != image_size:
        sys.exit("build: target.json ELF and image sizes disagree")
    if not normalized or normalized[0][2] != vram or normalized[-1][3] - vram != image_size:
        sys.exit("build: target.json segments do not cover exactly the loadable image")
    if any(a[3] != b[2] for a, b in zip(normalized, normalized[1:])):
        sys.exit("build: target.json segments are not contiguous")
    return target, normalized


TARGET, TARGET_SEGMENTS = load_target()
ELF_TARGET = TARGET["elf"]
IMAGE_TARGET = TARGET["image"]
VRAM = parse_int(ELF_TARGET["load_vram"])
IMAGE_SIZE = parse_int(IMAGE_TARGET["size"])
IMAGE_SHA1 = IMAGE_TARGET["sha1"]
RETAIL_SHA1 = ELF_TARGET["sha1"]
# (name, kind, file-offset lo, file-offset hi); code regions get carved for C.
SEGMENTS = [(name, kind, start - VRAM, end - VRAM)
            for name, kind, start, end in TARGET_SEGMENTS]
BYTES_RE = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]{8}")


def get_glabel(blk: list[str]) -> str | None:
    for line in blk:
        m = re.match(r"\s*glabel\s+([A-Za-z0-9_]+)", line)
        if m:
            return m.group(1)
    return None


def make_sdk_aliases(addr: int, blk: list[str], prov_map: dict) -> list[str]:
    existing_label = get_glabel(blk)
    if existing_label is None:
        raise ValueError(f"Sony SDK function {addr:08x} has no assembly entry label")
    aliases = []
    canonical = prov_map[addr]["name"]
    func_name = f"func_{addr:08x}"
    targets = {canonical, func_name} - {None, existing_label}
    for target in sorted(targets):
        aliases.append(f".globl {target}\n{target} = {existing_label}\n")
    return aliases

def cfg():
    c = {}
    for name in ("build_config.json", "build_config.local.json"):
        path = REPO / "tools" / name
        if path.is_file():
            try:
                c.update(json.loads(path.read_text(encoding="utf-8")))
            except ValueError as exc:
                sys.exit(f"build: invalid {path.relative_to(REPO)}: {exc}")
    c["mwcc"] = os.environ.get("P4_MWCC", c.get("mwcc"))
    V.apply_native_mwcc(c)
    c["mwcc_versions"] = V.compiler_versions(c)
    c["retail_elf"] = os.environ.get("P4_RETAIL_ELF", c.get("retail_elf"))
    # mwld ships with the original compiler
    c["ld_exe"] = c.get("ld_exe") or (
        str(Path(c["mwcc_original"]).with_name("mwldps2.exe")) if c.get("mwcc_original") else None
    )
    default_optimization = TARGET.get("compiler", {}).get("optimization", "-O2")
    c["cflags"] = c.get("cflags", [default_optimization])
    if not isinstance(c["cflags"], list) or not all(isinstance(flag, str) for flag in c["cflags"]):
        sys.exit("build: cflags in tools/build_config*.json must be a JSON string list")
    c["compile_flags"] = [*c["cflags"], "-Iinclude"]
    c["linker_backend"] = os.environ.get("P4_LINKER_BACKEND", c.get("linker_backend", "mwld"))
    if c["linker_backend"] not in ("mwld", "gnu"):
        sys.exit("build: linker_backend must be mwld or gnu")
    return c


def sh(cmd, **kw):
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, **kw)
    if p.returncode:
        sys.stderr.write(p.stdout)
        sys.exit(f"build: command failed: {cmd[0]}")
    return p.stdout


def retail_load(c):
    path_value = c.get("retail_elf")
    if not path_value:
        sys.exit("build: set retail_elf in tools/build_config.local.json or P4_RETAIL_ELF")
    path = Path(path_value)
    try:
        elf = path.read_bytes()
    except OSError as exc:
        sys.exit(f"build: cannot read retail ELF {path}: {exc}")
    if len(elf) != parse_int(ELF_TARGET["size"]):
        sys.exit(f"build: retail ELF size mismatch (expected {ELF_TARGET['size']})")
    if hashlib.sha1(elf).hexdigest() != RETAIL_SHA1:
        sys.exit("build: retail ELF SHA-1 mismatch")
    if len(elf) < 52 or elf[:4] != b"\x7fELF" or elf[4:6] != b"\x01\x01":
        sys.exit("build: retail ELF is not a 32-bit little-endian ELF")
    elf_type, machine, _version, entry, phoff, *_rest = struct.unpack_from("<HHIIIIIHHHHHH", elf, 16)
    if elf_type != 2 or machine != 8 or entry != parse_int(ELF_TARGET["entry"]):
        sys.exit("build: retail ELF header does not match config/target.json")
    phentsize, phnum = struct.unpack_from("<HH", elf, 0x2A)
    candidates = []
    for index in range(phnum):
        header = phoff + index * phentsize
        if header + 32 > len(elf):
            sys.exit("build: retail ELF program header table is truncated")
        fields = struct.unpack_from("<IIIIIIII", elf, header)
        segment = dict(zip(
            ("type", "offset", "vaddr", "paddr", "filesz", "memsz", "flags", "align"), fields
        ))
        if segment["type"] == 1 and segment["filesz"] and (segment["flags"] & 1):
            candidates.append(segment)
    loads = [item for item in candidates
             if item["vaddr"] <= entry < item["vaddr"] + item["memsz"]]
    if len(loads) != 1:
        sys.exit("build: expected exactly one executable PT_LOAD containing entry point")
    load = loads[0]
    expected = {
        "offset": parse_int(ELF_TARGET["load_offset"]),
        "vaddr": VRAM,
        "filesz": IMAGE_SIZE,
    }
    if any(load[key] != value for key, value in expected.items()):
        sys.exit("build: retail ELF PT_LOAD layout does not match config/target.json")
    end = load["offset"] + load["filesz"]
    if end > len(elf):
        sys.exit("build: retail ELF PT_LOAD extends beyond the file")
    payload = elf[load["offset"]:end]
    if hashlib.sha1(payload).hexdigest() != IMAGE_SHA1:
        sys.exit("build: retail ELF loadable image SHA-1 mismatch")
    return elf, load, payload


def validate_image():
    try:
        image = IMAGE.read_bytes()
    except OSError as exc:
        sys.exit(f"build: cannot read image.bin: {exc}")
    if len(image) != IMAGE_SIZE or hashlib.sha1(image).hexdigest() != IMAGE_SHA1:
        sys.exit("build: image.bin does not match config/target.json")
    return image


def extract_image(c):
    _elf, _load, image = retail_load(c)
    temporary = IMAGE.with_name(f".{IMAGE.name}.tmp")
    temporary.write_bytes(image)
    temporary.replace(IMAGE)


# Set by main(): the validated image bytes, and the assembled-object cache
# directory (None keeps assemble_cached a plain A.assemble call).
_IMAGE_BYTES = None
ASM_CACHE = None


def image_bytes():
    """The retail image; main() reads and validates it once per build."""
    return _IMAGE_BYTES if _IMAGE_BYTES is not None else IMAGE.read_bytes()


def parallel_map(function, items):
    """Run ``function`` over ``items`` on a thread pool and return a dict of
    item -> result. The work here is subprocess-bound (mwccgap, assembler), so
    threads overlap it. P4_BUILD_JOBS overrides the worker count."""
    from concurrent.futures import ThreadPoolExecutor
    items = list(items)
    workers = int(os.environ.get("P4_BUILD_JOBS", 0)) or min(16, os.cpu_count() or 1)
    with ThreadPoolExecutor(max_workers=max(1, workers)) as pool:
        return dict(zip(items, pool.map(function, items)))


def _asm_cache_key(src, vram, ref_lo, keep_text, with_ref):
    """Everything A.assemble's output depends on: the source text, the
    directory its relative includes resolve from, macro.inc, the assembler
    driver and tools, the validated image (for .incbin and the retail
    comparison) and the call arguments."""
    h = hashlib.sha256()
    for part in (
        json.dumps(CACHE_TOOL_VERSIONS, sort_keys=True).encode(),
        (REPO / "tools" / "asm.py").read_bytes(),
        (ASM / "macro.inc").read_bytes(),
        IMAGE_SHA1.encode(),
        src.parent.resolve().relative_to(REPO).as_posix().encode(),
        repr((vram, ref_lo, keep_text, with_ref)).encode(),
        src.read_bytes(),
    ):
        h.update(hashlib.sha256(part).digest())
    return h.hexdigest()


def assemble_cached(src, obj, *, ref=None, vram=0, ref_lo=0, keep_text=True):
    """A.assemble with a content-addressed result cache under build/cache/asm.

    Each assemble runs GNU as/objcopy several times (through WSL here), so
    reusing unchanged carved chunks dominates rebuild time. A hit restores the
    object and the repaired source lines exactly as the miss produced them."""
    src, obj = Path(src), Path(obj)
    if ASM_CACHE is None:
        return A.assemble(src, obj, AS_TOOL, OBJCOPY_TOOL,
                          ref=ref, vram=vram, ref_lo=ref_lo, keep_text=keep_text)
    key = _asm_cache_key(src, vram, ref_lo, keep_text, ref is not None)
    cached_obj = ASM_CACHE / f"{key}.o"
    cached_src = ASM_CACHE / f"{key}.s"
    if cached_obj.is_file() and cached_src.is_file():
        obj.write_bytes(cached_obj.read_bytes())
        return True, "", cached_src.read_bytes().decode("utf-8").splitlines(keepends=True)
    ok, log, lines = A.assemble(src, obj, AS_TOOL, OBJCOPY_TOOL,
                                ref=ref, vram=vram, ref_lo=ref_lo, keep_text=keep_text)
    if ok:
        ASM_CACHE.mkdir(parents=True, exist_ok=True)
        for path, data in ((cached_src, "".join(lines).encode("utf-8")), (cached_obj, obj.read_bytes())):
            temporary = path.with_name(path.name + ".tmp")
            temporary.write_bytes(data)
            temporary.replace(path)
    return ok, log, lines


def patch_align1(path, sec):
    d = bytearray(path.read_bytes())
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    she, shn, shx = struct.unpack_from("<HHH", d, 0x2e)
    sto = struct.unpack_from("<IIIIII", d, shoff + shx * she)[4]

    def nm(n):
        e = d.find(b"\0", sto + n)
        return d[sto + n:e].decode()
    for i in range(shn):
        o = shoff + i * she
        if nm(struct.unpack_from("<I", d, o)[0]) == sec:
            struct.pack_into("<I", d, o + 0x20, 1)
    path.write_bytes(d)


def rename_text_sections(path, addresses):
    """Give every placed function's .text section a unique name and align 1.

    write_lcf previously placed one OBJECT per directive: `. = start; obj (.text)`
    gathered every .text section and the linker laid them out back to back,
    honouring each section's alignment. That reproduces retail's inter-function
    padding only when the padding is exactly the alignment the retail address
    implies; an arbitrary gap (a 12-byte pad in front of a merely 4-aligned
    address) is unreachable, so the whole object was rejected.

    Placing every FUNCTION individually lets the LCF express any gap: each
    section is renamed to a unique `.text.<symbol>` and its alignment is forced
    to 1 so mwldps2 lands it exactly on its `. = <address>` directive instead of
    rounding the placement up to the section's old power-of-two alignment.

    Section names live in .shstrtab; the new strings are appended at the end of
    the file and the section's size field is extended to cover them. ``addresses``
    maps function symbol name -> retail address; only .text sections whose owning
    function is listed are renamed. A .text section left over is not placed by
    anything, so callers must treat any leftover as unplaceable.
    """
    data = bytearray(path.read_bytes())
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    entsize, count, stridx = struct.unpack_from("<HHH", data, 0x2e)
    str_off = struct.unpack_from("<IIIIII", data, shoff + stridx * entsize)[4]

    def section_name(offset):
        end = data.find(b"\0", str_off + offset)
        return data[str_off + offset:end].decode()

    symtab = strtab = None
    for index in range(count):
        header = shoff + index * entsize
        if struct.unpack_from("<I", data, header + 4)[0] == 2:  # SHT_SYMTAB
            symtab = struct.unpack_from("<IIIIIIIIII", data, header)
            strtab = struct.unpack_from("<IIIIII", data, shoff + symtab[6] * entsize)[4]
            break
    if symtab is None:
        return

    # MWCC emits one function symbol per .text section; take the largest placed
    # symbol as the section's owner (a section holding two placed functions is
    # rejected by object_layout_is_placeable before this ever runs).
    owner: dict[int, tuple[str, int]] = {}
    offset, size = symtab[4], symtab[5]
    for k in range(size // 16):
        entry = offset + k * 16
        nameoff, _value, sym_size, info, _other, shndx = struct.unpack_from("<IIIBBH", data, entry)
        if not shndx or shndx >= count or (info & 0xF) != 2:
            continue
        end = data.find(b"\0", strtab + nameoff)
        name = data[strtab + nameoff:end].decode(errors="replace")
        if name not in addresses:
            continue
        if section_name(struct.unpack_from("<I", data, shoff + shndx * entsize)[0]) != ".text":
            continue
        if shndx not in owner or sym_size > owner[shndx][1]:
            owner[shndx] = (name, sym_size)
    if not owner:
        return

    rename_sections(path, {index: '.text.' + name for index, (name, _size) in owner.items()},
                    alignments={index: 1 for index in owner})


def rename_sections(path, names, *, alignments=None):
    """Change section names and requested alignment metadata, preserving payloads.

    Relocations refer to section and symbol indices, which remain unchanged.
    Literal pools retain their compiler alignment; only text callers request 1.
    """
    if not names:
        return
    obj = V.ObjectFile(path)
    data = bytearray(obj.data)
    shoff = struct.unpack_from('<I', data, 0x20)[0]
    entsize, count, stridx = struct.unpack_from('<HHH', data, 0x2e)
    str_off = struct.unpack_from('<I', data, shoff + stridx * entsize + 0x10)[0]
    if (len(set(names.values())) != len(names)
            or any(index <= 0 or index >= count or index == stridx for index in names)
            or any(not name or '\0' in name for name in names.values())
            or any(section['name'] in names.values() for section in obj.sections
                   if section['idx'] not in names)):
        raise ValueError('Section rename would collide with existing names or metadata')
    alignments = alignments or {}
    if any(index not in names or alignment < 1 or alignment & (alignment - 1)
           for index, alignment in alignments.items()):
        raise ValueError('Invalid section alignment override')
    # New strings live after the existing file, so offsets are relative to the
    # original table's file position rather than its former size.
    appended = bytearray()
    offsets = {}
    append_base = len(data) - str_off
    for shndx, name in sorted(names.items()):
        offsets[shndx] = append_base + len(appended)
        appended += name.encode() + b"\0"
    if appended:
        data += appended
        # The table now spans from its original offset to the end of the file,
        # covering both the original strings and the appended ones.
        struct.pack_into("<I", data, shoff + stridx * entsize + 0x14,
                         len(data) - str_off)
        for shndx, nameoff in offsets.items():
            header = shoff + shndx * entsize
            struct.pack_into("<I", data, header, nameoff)     # sh_name
            if shndx in alignments:
                struct.pack_into("<I", data, header + 0x20, alignments[shndx])
    path.write_bytes(data)


def progbitsify(path, names=(".sbss", ".bss")):
    """Convert a compiled object's NOBITS data sections (.sbss/.bss) to PROGBITS
    backed by real zero bytes. Retail keeps these small-bss regions inside the
    loadable image as zeros, so linking them as zero-filled PROGBITS reproduces
    the bytes and keeps file-offset == vaddr through the linked image (mwldps2
    will not advance the file offset across a NOBITS section placed mid-image)."""
    d = bytearray(path.read_bytes())
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    she, shn, shx = struct.unpack_from("<HHH", d, 0x2e)
    sto = struct.unpack_from("<IIIIII", d, shoff + shx * she)[4]

    def nm(n):
        e = d.find(b"\0", sto + n)
        return d[sto + n:e].decode()
    for i in range(shn):
        o = shoff + i * she
        name_off, s_type = struct.unpack_from("<II", d, o)
        size = struct.unpack_from("<I", d, o + 0x14)[0]
        if s_type == 8 and size and nm(name_off) in names:  # SHT_NOBITS
            zoff = len(d)
            d += b"\x00" * size
            struct.pack_into("<I", d, o + 0x04, 1)      # sh_type -> PROGBITS
            struct.pack_into("<I", d, o + 0x10, zoff)   # sh_offset -> the zeros
    path.write_bytes(d)


# ---------------------------------------------------------------- symbol table

def load_lcf_symbols():
    """Symbols the linker must DEFINE: _gp, recovered data symbols, and splat's
    auto undefined lists. Recovered *function* symbols are defined by the asm
    objects, so they are intentionally excluded here to avoid duplicates."""
    gp = parse_int(ELF_TARGET["gp"])
    defs = {}  # name -> addr
    rec = REPO / "config" / "symbols_recovered.txt"
    if rec.is_file():
        for line in rec.read_text().splitlines():
            m = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+).*?type:(\w+)", line)
            if not m:
                continue
            name, addr, kind = m.group(1), int(m.group(2), 16), m.group(3)
            if kind == "gp":
                if addr != gp:
                    sys.exit("build: recovered _gp conflicts with config/target.json")
            elif kind == "data":
                defs[name] = addr
    for fname in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt"):
        p = REPO / fname
        if not p.is_file():
            continue
        for line in p.read_text().splitlines():
            m = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+|\d+)", line)
            if m and m.group(1) not in defs:
                defs[m.group(1)] = int(m.group(2), 0)
    return gp, defs




def source_marker_locations():
    """Candidate addresses of function names in authoritative source markers.

    A provider excluded from the C link is still emitted by the assembly
    fallback, possibly under its numeric name. Keep its source name available
    for the existing unresolved-symbol completion step, without adding duplicate
    addresses to splat's input symbol table.
    """
    addresses = {}
    for path in (REPO / "src").rglob("*.c"):
        if V.is_generated(path):
            continue
        for marker in V.scan_markers(path):
            if marker.get("name"):
                name, address = marker["name"], marker["addr"]
                addresses.setdefault(name, set()).add(address)
    return addresses


def source_marker_addresses():
    """Resolve only unique source names; duplicate library names are not aliases.

    Different archived library versions can define the same C name at different
    retail addresses. An absent configuration entry must not choose one of them.
    Such a name remains unresolved unless an actual linked object exports it.
    """
    return {name: next(iter(addresses))
            for name, addresses in source_marker_locations().items() if len(addresses) == 1}


def source_marker_names():
    """Names eligible for linkage through their C owner or retail fallback."""
    return set(source_marker_locations())


def load_symbol_addr_map():
    """Canonical addresses, immutable ASM spellings, and source markers."""
    out = {}
    p = REPO / "config" / "symbol_addrs.txt"
    if p.is_file():
        for line in p.read_text().splitlines():
            m = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0[xX][0-9A-Fa-f]+|\d+)\s*;", line)
            if m:
                name, address = m.group(1), int(m.group(2), 0)
                out[name] = address
                out.setdefault(f"func_{address:08x}", address)
    for name, address in source_marker_addresses().items():
        if name in out and out[name] != address:
            raise ValueError(f"source/configuration address disagreement for {name}")
        out[name] = address
    return out


def c_object_exports(obj_path):
    """Global defined symbol names exported by a compiled C object."""
    obj = V.ObjectFile(obj_path)
    return {s["name"] for s in obj.symbols
            if s["name"] and s.get("shndx", 0) != 0 and (s["info"] >> 4) in (1, 2)}

def c_object_undefineds(obj_path):
    """Named undefined symbols referenced by a compiled C object."""
    obj = V.ObjectFile(obj_path)
    return {s["name"] for s in obj.symbols
            if s["name"] and s.get("shndx", 0) == 0}


def complete_missing_definitions(defs, unresolved, exported, addresses):
    """Define referenced symbols whose bytes are present but labels were carved.

    Some SDK regions are emitted as unlabeled baseline bytes inside a neighboring
    assembly block. A C caller still needs an absolute linker symbol for that
    retail address. Never define a symbol that a linked object already exports.
    """
    for name in sorted(unresolved - exported - set(defs)):
        if name in addresses:
            defs[name] = addresses[name]


def _load_window_data():
    path = REPO / "tools" / "slus21782_functions.json"
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
        if data["sha1"] != RETAIL_SHA1:
            raise ValueError("retail SHA-1 mismatch")
        return data["windows"]
    except (OSError, ValueError, KeyError, TypeError) as exc:
        sys.exit(f"build: invalid authoritative function windows {path.name}: {exc}")


def load_windows():
    return sorted(int(address, 16) for address in _load_window_data())


def load_window_sizes():
    return {
        int(address, 16): int(size)
        for address, size in _load_window_data().items()
    }


def function_window(address, boundaries, window_sizes=None):
    """Bound a function by its recorded extent and its containing code segment.

    The next function can belong to another code segment. Its address must not
    make the last function in this segment claim the intervening data region.
    A recorded extent may leave a gap, but cannot overlap the next entry point
    or extend beyond the code segment.
    """
    import bisect

    segment_end = next((end for _name, kind, start, end in TARGET_SEGMENTS
                        if kind == "code" and start <= address < end), None)
    if segment_end is None:
        return None
    following = bisect.bisect_right(boundaries, address)
    limit = min(segment_end, boundaries[following]) if following < len(boundaries) else segment_end
    size = (window_sizes or {}).get(address, limit - address)
    if not isinstance(size, int) or not 0 < size <= 0x10000 or address + size > limit:
        return None
    return size


# ---------------------------------------------------------------- C-object choice

DATA_SECTIONS = (".rodata", ".data", ".sdata", ".sbss", ".bss", ".lit4", ".lit8")


def _s16(x):
    x &= 0xFFFF
    return x - 0x10000 if x & 0x8000 else x


def section_relocs(obj, target_idx):
    """(offset, r_type, symbol_name) for relocations targeting a section."""
    out = []
    for s in obj.sh:
        if s["type"] == 9 and s["info"] == target_idx:  # SHT_REL for this section
            syms = obj.symtabs[s["link"]]
            ent = s["entsize"] or 8
            for j in range(s["size"] // ent):
                ro, ri = struct.unpack_from("<II", obj.data, s["offset"] + j * ent)
                nm = syms[ri >> 8]["name"] if (ri >> 8) < len(syms) else None
                out.append((ro, ri & 0xFF, nm))
    return out

def live_rodata_size(obj, section, relocations):
    """Exclude only assembler alignment zeros after the last live table entry."""
    size = section["size"]
    if section["name"] != ".rodata" or not relocations:
        return size
    end = max((offset + 4 for offset, _kind, _name in relocations), default=0)
    end = max((s["value"] + s["size"] for s in obj.symbols
               if s.get("shndx") == section["idx"] and s.get("size")),
              default=end)
    if end and end < size and not any(obj.data[section["offset"] + end:
                                             section["offset"] + size]):
        return end
    return size


def _section_base_votes(obj, real, retail, gp):
    """Retain every code-derived address, including conflicting evidence."""
    import collections
    sym = {}
    for s in obj.symbols:
        if s["name"]:
            sym.setdefault(s["name"], (s.get("shndx", 0), s["value"]))
    secname = {s["idx"]: s.get("name", "") for s in obj.sh}
    votes = collections.defaultdict(collections.Counter)
    for m in real:
        try:
            body, rels = obj.function(m["name"])
        except KeyError:
            continue
        win = retail.bytes_at(m["addr"], len(body))
        pend = collections.defaultdict(list)
        for r in rels:
            off, t, nm = r["offset"], r["r_type"], r["symbol"]
            if off + 4 > len(win):
                continue
            if nm in sym:
                shndx, stval = sym[nm]
            elif r.get("target_section") is not None:
                shndx, stval = r["target_section"], r["target_value"]
            else:
                continue
            if shndx == 0 or secname.get(shndx) not in DATA_SECTIONS:
                continue
            wc, wr = struct.unpack_from("<I", body, off)[0], struct.unpack_from("<I", win, off)[0]
            if t == 4:
                a = (((wr & 0x03FFFFFF) << 2) | ((m["addr"] + off) & 0xF0000000)) - ((wc & 0x03FFFFFF) << 2)
                votes[shndx][a - stval] += 1
            elif t == 5:
                pend[(shndx, stval)].append((wc, wr))
            elif t == 6:
                for hc, hr in pend[(shndx, stval)]:
                    a = (((hr & 0xFFFF) << 16) + _s16(wr)) - (((hc & 0xFFFF) << 16) + _s16(wc))
                    votes[shndx][a - stval] += 1
                pend[(shndx, stval)] = []
            elif t == 7:
                votes[shndx][gp + (_s16(wr) - _s16(wc))] += 1
            elif t == 8:
                # The literal symbol may name an interior entry of its pool.
                votes[shndx][gp + (_s16(wr) - _s16(wc)) - stval] += 1
    return votes


def recover_section_bases(obj, real, retail, gp):
    """Recover unique owned-data addresses from matched code references."""
    votes = _section_base_votes(obj, real, retail, gp)
    return {index: next(iter(addresses)) for index, addresses in votes.items() if len(addresses) == 1}


def _initialized_data_relocations(obj, section):
    """Read only bounded, unambiguous R_MIPS_32 references in writable data."""
    alignment = section['addralign'] or 1
    if (section['name'] not in ('.data', '.sdata') or section['type'] != 1
            or section['flags'] & 3 != 3 or section['flags'] & ~0x10000003
            or alignment < 1 or alignment & (alignment - 1)
            or section['offset'] + section['size'] > len(obj.data)):
        return None
    result = []
    occupied = set()
    for relocations in obj.sh:
        if (relocations['type'] not in (4, 9) or not relocations['size']
                or relocations.get('info') != section['idx']):
            continue
        if (relocations['type'] != 9 or relocations['entsize'] not in (0, 8)
                or relocations['size'] % 8 or relocations['link'] not in obj.symtabs
                or relocations['offset'] + relocations['size'] > len(obj.data)):
            return None
        symbols = obj.symtabs[relocations['link']]
        for position in range(relocations['offset'], relocations['offset'] + relocations['size'], 8):
            offset, info = struct.unpack_from('<II', obj.data, position)
            index, kind = info >> 8, info & 0xff
            if (kind != 2 or offset % 4 or offset + 4 > section['size']
                    or offset in occupied or not 0 < index < len(symbols)):
                return None
            symbol = symbols[index]
            if not symbol['name']:
                return None
            occupied.add(offset)
            addend, = struct.unpack_from('<I', obj.data, section['offset'] + offset)
            result.append((offset, symbol, addend))
    return result


def recover_pointer_data_bases(obj, real, retail, gp):
    """Follow data pointers only from code-rooted, byte-checked native objects.

    A stored retail pointer gives the address of its actual local target, after
    accounting for the symbol offset and relocation addend. Unanchored cycles
    provide no evidence; any conflicting code or pointer address rejects the
    entire inference instead of retaining descendants of a disputed object.
    """
    votes = _section_base_votes(obj, real, retail, gp)
    if any(len(addresses) != 1 for addresses in votes.values()):
        return None
    bases = {index: next(iter(addresses)) for index, addresses in votes.items()}
    objects = {}
    for section in obj.sh:
        if section['name'] in ('.data', '.sdata') and section['size']:
            references = _initialized_data_relocations(obj, section)
            if references is None:
                return None
            objects[section['idx']] = (section, references)
    checked = set()
    while True:
        ready = [index for index in objects if index in bases and index not in checked]
        if not ready:
            return bases
        for index in ready:
            section, references = objects[index]
            address = bases[index]
            if address < 0 or address % (section['addralign'] or 1):
                return None
            try:
                expected = retail.bytes_at(address, section['size'])
            except (ValueError, KeyError):
                return None
            raw = obj.data[section['offset']:section['offset'] + section['size']]
            if len(expected) != len(raw):
                return None
            mutable = {offset + byte for offset, _symbol, _addend in references for byte in range(4)}
            if any(left != right for offset, (left, right) in enumerate(zip(raw, expected))
                   if offset not in mutable):
                return None
            for offset, symbol, addend in references:
                target_index = symbol['shndx']
                if not 0 < target_index < len(obj.sh):
                    continue  # External/function references are checked when resolving the payload.
                target = obj.sh[target_index]
                if target['name'] not in DATA_SECTIONS:
                    continue
                if (not target['flags'] & 2 or target['flags'] & 4 or target['type'] not in (1, 8)
                        or symbol['value'] + symbol['size'] > target['size']):
                    return None
                stored, = struct.unpack_from('<I', expected, offset)
                base = (stored - addend - symbol['value']) & 0xffffffff
                alignment = target['addralign'] or 1
                if alignment < 1 or alignment & (alignment - 1) or base % alignment:
                    return None
                if target_index in bases and bases[target_index] != base:
                    return None
                bases[target_index] = base
            checked.add(index)


def resolved_initialized_payload(obj, section, real, bases, symbol_addresses):
    """Resolve every pointer and preserve every non-pointer byte of an object."""
    references = _initialized_data_relocations(obj, section)
    if references is None:
        return None
    markers = {marker['name']: marker['addr'] for marker in real}
    if len(markers) != len(real):
        return None
    payload = bytearray(obj.data[section['offset']:section['offset'] + section['size']])
    for offset, symbol, addend in references:
        index, name = symbol['shndx'], symbol['name']
        if index == 0:
            address = symbol_addresses.get(name)
            if address is None:
                return None
        elif 0 < index < len(obj.sh):
            target = obj.sh[index]
            if target['name'] in DATA_SECTIONS and index in bases:
                if symbol['value'] + symbol['size'] > target['size']:
                    return None
                address = bases[index] + symbol['value']
            elif target['flags'] & 4 and symbol['info'] & 0xf == 2 and name in markers:
                address = markers[name]
            else:
                return None
            if name in symbol_addresses and symbol_addresses[name] != address:
                return None
        else:
            return None
        struct.pack_into('<I', payload, offset, (address + addend) & 0xffffffff)
    return bytes(payload)


def initialized_data_fingerprint(obj, section):
    """Pin the native payload and exact relocation targets across compile paths."""
    references = _initialized_data_relocations(obj, section)
    if references is None:
        return None
    value = {'payload': obj.data[section['offset']:section['offset'] + section['size']].hex(),
             'alignment': section['addralign'], 'flags': section['flags'],
             'references': [(offset, {key: symbol[key] for key in
                 ('name', 'value', 'size', 'info', 'shndx')}, addend)
                 for offset, symbol, addend in references]}
    return hashlib.sha256(json.dumps(value, sort_keys=True).encode()).hexdigest()


def recover_concatenated_layout(sections, recovered_bases):
    """Recover an absolute mwld section-group layout from section addresses."""
    sections = sorted(sections, key=lambda section: section["idx"])
    max_align = max(section["addralign"] or 1 for section in sections)

    def layout(candidate_base):
        offsets = []
        off = 0
        for section in sections:
            align = section["addralign"] or 1
            absolute = (candidate_base + off + align - 1) & ~(align - 1)
            off = absolute - candidate_base
            offsets.append(off)
            off += section["size"]
        return offsets, off

    candidates = set()
    for position, section in enumerate(sections):
        if section["idx"] not in recovered_bases:
            continue
        for residue in range(max_align):
            trial_offsets, _total = layout(residue)
            candidates.add(recovered_bases[section["idx"]] - trial_offsets[position])

    valid = []
    for candidate in candidates:
        offsets, total = layout(candidate)
        if offsets[0] == 0 and all(
            section["idx"] not in recovered_bases
            or recovered_bases[section["idx"]] == candidate + offset
            for section, offset in zip(sections, offsets)
        ):
            valid.append((candidate, offsets, total))
    return valid[0] if len(valid) == 1 else None


def _independent_rodata_payload(obj, section, real, retail, address, symbol_addresses):
    """Resolve one compiler-local R_MIPS_32 jump table and prove its retail bytes.

    This path is intentionally narrower than generic .rodata placement: every
    four-byte table word must carry exactly one R_MIPS_32 relocation. Defined
    targets must be unique text markers in this owner; undefined targets need an
    exact address from the caller's known-symbol map. The object payload remains
    untouched -- the resolved copy exists only for eligibility comparison.
    """
    import collections
    alignment = section['addralign'] or 1
    if (section['type'] != 1 or section['flags'] & 2 == 0
            or section['flags'] & (1 | 4) or section['size'] % 4
            or alignment < 1 or alignment & (alignment - 1)
            or address % alignment):
        return None
    local_symbols = [symbol for symbol in obj.symbols if symbol['shndx'] == section['idx']]
    if not local_symbols or any(symbol['info'] >> 4 != 0
            or symbol['value'] + symbol['size'] > section['size'] for symbol in local_symbols):
        return None

    marker_addresses = collections.defaultdict(set)
    for marker in real:
        if marker.get('name'):
            marker_addresses[marker['name']].add(marker['addr'])

    relocation_sections = [candidate for candidate in obj.sh
        if candidate.get('info') == section['idx'] and candidate['size']
        and candidate['type'] in (4, 9)]
    if len(relocation_sections) != 1 or relocation_sections[0]['type'] != 9:
        return None
    relocations = relocation_sections[0]
    if ((relocations['entsize'] or 8) != 8 or relocations['size'] % 8
            or relocations['offset'] + relocations['size'] > len(obj.data)
            or section['offset'] + section['size'] > len(obj.data)
            or relocations['link'] not in obj.symtabs):
        return None
    symbols = obj.symtabs[relocations['link']]
    raw = obj.data[section['offset']:section['offset'] + section['size']]
    resolved = bytearray(raw)
    seen = set()
    for offset in range(relocations['offset'], relocations['offset'] + relocations['size'], 8):
        position, info = struct.unpack_from('<II', obj.data, offset)
        symbol_index, relocation_type = info >> 8, info & 0xFF
        if (relocation_type != 2 or position % 4 or position + 4 > section['size']
                or position in seen or symbol_index >= len(symbols)):
            return None
        seen.add(position)
        symbol = symbols[symbol_index]
        name = symbol['name']
        if not name:
            return None
        shndx = symbol.get('shndx', 0)
        if shndx:
            if shndx >= len(obj.sh):
                return None
            target_section = obj.sh[shndx]
            addresses = marker_addresses.get(name, set())
            if (target_section['flags'] & 4 == 0 or symbol['info'] & 0xF != 2
                    or len(addresses) != 1):
                return None
            target = next(iter(addresses))
            if name in symbol_addresses and symbol_addresses[name] != target:
                return None
        else:
            if name not in symbol_addresses:
                return None
            target = symbol_addresses[name]
        addend, = struct.unpack_from('<I', raw, position)
        struct.pack_into('<I', resolved, position, (target + addend) & 0xFFFFFFFF)
    if seen != set(range(0, section['size'], 4)):
        return None
    return bytes(resolved) if bytes(resolved) == retail.bytes_at(address, section['size']) else None


def independent_zero_storage(obj, sections, bases, retail):
    """Prove separate native BSS objects without claiming the gaps between them."""
    placements = {}
    ranges = []
    for section in sections:
        index = section['idx']
        address = bases.get(index)
        alignment = section['addralign'] or 1
        name = f'{section["name"]}.p4_{index:x}'
        if (address is None or alignment < 1 or alignment & (alignment - 1)
                or address % alignment or section['type'] != 8
                or section['flags'] & 3 != 3 or section['flags'] & ~0x10000003
                or any(candidate['name'] == name for candidate in obj.sh)
                or any(candidate['type'] in (4, 9) and candidate['size']
                       and candidate.get('info') == index for candidate in obj.sh)
                or retail.bytes_at(address, section['size']) != bytes(section['size'])):
            return None
        placements[name] = (address, section['size'])
        ranges.append((address, address + section['size']))
    ranges.sort()
    if any(end > following for (_, end), (following, _) in zip(ranges, ranges[1:])):
        return None
    return placements


def plan_data_sections(obj, real, retail, gp, resolvable, *, independent_literals=False,
                       independent_rodata=False, independent_bss=False,
                       independent_initialized=False, symbol_addresses=None,
                       rejection=None):
    """Decide whether all of a TU's owned data sections can be placed byte-exact.
    Returns (ok, {section_name: (base, size)}).

    mwldps2 concatenates same-name sections in object order, aligning each to its
    addralign, so the region size is that simulated layout length -- not just the
    span of recovered symbol addresses (which can disagree when the source indexes
    an array out of bounds). The region base comes from the first section whose
    address is reliably recovered; each section is then checked at base+offset:
    reloc-free PROGBITS must byte-match retail, reloc-bearing sections need every
    target resolvable, and NOBITS regions must be zero in retail.

    GNU can select separately named literal sections in retail-address order.
    When requested, an otherwise invalid same-name literal concatenation may use
    that path, provided every pool has its own consistent relocation-derived
    address, original alignment, and byte-exact payload. No pool is duplicated.

    First-party GNU owners may separately opt into relocated .rodata jump tables.
    This path requires every table word to be independently proven R_MIPS_32 data
    whose resolved payload exactly matches retail; arbitrary .rodata is rejected.

    Separately placed native BSS requires a known aligned address and exact zero
    retail extent for every object. Overlap and outgoing relocations are refused;
    gaps between these objects remain outside the source owner's storage.

    Independently placed initialized objects additionally require every byte,
    including every resolved R_MIPS_32 pointer, to equal retail. Pointer-only
    strings can be located from already proven pointer tables; no unanchored
    address or foreign gap is inferred from adjacency.
    """
    def fail(reason):
        if rejection is not None:
            rejection.append(reason)
        return False, {}

    import collections
    symbol_addresses = symbol_addresses or {}
    local_syms = {s["name"] for s in obj.symbols if s["name"] and s.get("shndx", 0) != 0}
    bases = recover_section_bases(obj, real, retail, gp)
    by_name = collections.defaultdict(list)
    for s in obj.sh:
        if s.get("name") in DATA_SECTIONS and s["size"]:
            by_name[s["name"]].append(s)
    needs_initialized_layout = independent_initialized and any(
        name in ('.data', '.sdata') and recover_concatenated_layout(sections, bases) is None
        for name, sections in by_name.items())
    if needs_initialized_layout:
        bases = recover_pointer_data_bases(obj, real, retail, gp)
        if bases is None:
            return fail("initialized-base-recovery")
        # Check concatenated groups too: their pointer words can be the anchors
        # that located a separately emitted string or object in another group.
        for name, sections in by_name.items():
            if name not in ('.data', '.sdata'):
                continue
            for section in sections:
                address = bases.get(section['idx'])
                payload = resolved_initialized_payload(obj, section, real, bases, symbol_addresses)
                if address is None or payload is None:
                    return fail("initialized-payload-unresolved")
                try:
                    if payload != retail.bytes_at(address, section['size']):
                        return fail("initialized-payload-mismatch")
                except (ValueError, KeyError):
                    return fail("initialized-retail-unavailable")
    per_name = {}
    independent_data_names = set()
    for name, secs in by_name.items():
        if name == ".rodata" and len(secs) == 1:
            section = secs[0]
            size = live_rodata_size(obj, section, section_relocs(obj, section["idx"]))
            if size != section["size"]:
                secs = [dict(section, size=size)]
        secs.sort(key=lambda s: s["idx"])  # mwld concatenates same-name sections in shndx order
        layout = recover_concatenated_layout(secs, bases)
        if layout is None and independent_literals and name in ('.lit4', '.lit8'):
            individual = {}
            intervals = []
            for section in secs:
                index = section['idx']
                address = bases.get(index)
                renamed = f'{name}.p4_{index:x}'
                if (address is None or address % max(section['addralign'], 1)
                        or section['type'] != 1 or not section['flags'] & 2
                        or section_relocs(obj, index)
                        or any(s['name'] == renamed for s in obj.sh)
                        or obj.data[section['offset']:section['offset'] + section['size']]
                           != retail.bytes_at(address, section['size'])):
                    return fail("independent-literal-unplaceable")
                individual[renamed] = (address, section['size'])
                intervals.append((address, address + section['size']))
            intervals.sort()
            if any(end > following for (_, end), (following, _) in zip(intervals, intervals[1:])):
                return fail("independent-literal-overlap")
            per_name.update(individual)
            continue
        if layout is None and independent_rodata and name == '.rodata':
            individual = {}
            intervals = []
            for section in secs:
                index = section['idx']
                address = bases.get(index)
                renamed = f'{name}.p4_{index:x}'
                if (address is None or any(s['name'] == renamed for s in obj.sh)
                        or _independent_rodata_payload(
                            obj, section, real, retail, address, symbol_addresses) is None):
                    return fail("independent-rodata-unplaceable")
                individual[renamed] = (address, section['size'])
                intervals.append((address, address + section['size']))
            intervals.sort()
            if any(end > following for (_, end), (following, _) in zip(intervals, intervals[1:])):
                return fail("independent-rodata-overlap")
            per_name.update(individual)
            independent_data_names.update(individual)
            continue
        if layout is None and independent_bss and name in ('.bss', '.sbss'):
            individual = independent_zero_storage(obj, secs, bases, retail)
            if individual is None:
                return fail("independent-bss-unplaceable")
            per_name.update(individual)
            independent_data_names.update(individual)
            continue
        if layout is None and needs_initialized_layout and name in ('.data', '.sdata'):
            individual = {}
            for section in secs:
                index = section['idx']
                address = bases[index]
                renamed = f'{name}.p4_{index:x}'
                if (address % (section['addralign'] or 1)
                        or any(candidate['name'] == renamed for candidate in obj.sh)):
                    return fail("independent-initialized-unplaceable")
                individual[renamed] = (address, section['size'])
            per_name.update(individual)
            independent_data_names.update(individual)
            continue
        if layout is None:
            return fail("concatenated-layout-unplaceable")
        base, offsets, total = layout
        for s, o in zip(secs, offsets):
            addr = base + o
            # a recovered address that disagrees with the concat layout means the
            # source's data model does not reproduce retail (e.g. aliased arrays);
            # refuse rather than emit a wrong image.
            if s["idx"] in bases and bases[s["idx"]] != addr:
                return fail("concatenated-base-disagreement")
            if s["type"] == 8:  # NOBITS -> zero-filled PROGBITS; retail must be zero
                if any(retail.bytes_at(addr, s["size"])):
                    return fail("nonzero-retail-bss")
            else:
                relocs = section_relocs(obj, s["idx"])
                if relocs:
                    if any(nm and nm not in local_syms and nm not in resolvable
                           for _o, _t, nm in relocs):
                        return fail("data-relocation-unresolved")
                elif obj.data[s["offset"]:s["offset"] + s["size"]] != retail.bytes_at(addr, s["size"]):
                    return fail("data-payload-mismatch")
        per_name[name] = (base, total)
    if independent_data_names:
        independent_intervals = [(base, base + size, name) for name, (base, size) in per_name.items()
                                 if name in independent_data_names]
        other_intervals = [(base, base + size, name) for name, (base, size) in per_name.items()
                           if name not in independent_data_names]
        if any(start < other_end and other_start < end
               for start, end, _name in independent_intervals
               for other_start, other_end, _other_name in other_intervals):
            return fail("independent-data-overlap")
        independent_intervals.sort()
        if any(end > following for (_start, end, _name), (following, _end, _other)
               in zip(independent_intervals, independent_intervals[1:])):
            return fail("independent-data-overlap")
    return True, per_name

def trim_placed_rodata(path, sections):
    """Trim proven-unused jump-table alignment bytes so retail strings survive.

    GNU as rounds ee-gcc jump-table sections up to their 16-byte alignment.
    Eligibility measured the live extent; the linked object must use the same
    extent rather than overwriting adjacent retail strings.
    """
    planned = sections.get(".rodata")
    if planned is None:
        return
    obj = V.ObjectFile(path)
    candidates = [s for s in obj.sh if s["name"] == ".rodata" and s["size"]]
    if len(candidates) != 1:
        return
    section = candidates[0]
    size = planned[1]
    if size == section["size"]:
        return
    if size > section["size"] or live_rodata_size(
        obj, section, section_relocs(obj, section["idx"])
    ) != size:
        sys.exit(f"build: unsafe .rodata extent for {path.name}")
    data = bytearray(obj.data)
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    entsize = struct.unpack_from("<H", data, 0x2e)[0]
    struct.pack_into("<I", data, shoff + section["idx"] * entsize + 0x14, size)
    path.write_bytes(data)


def object_layout_is_placeable(addrs):
    """Validate whole-function windows, allowing gaps through separate objects.

    Contiguous windows form one text run. Gaps are left to the existing per-window
    assembly carver. Shared sections, overlong functions and overlapping windows
    remain rejected. The eligibility path additionally validates the actual ELF
    splitter before admitting a gapped first-party owner.
    """
    try:
        return bool(text_runs(addrs))
    except SplitError:
        return False


def merge_symbol_sections(symbols):
    """Map each symbol name to its section index, preferring a real definition.

    A function with an ``INCLUDE_ASM`` fallback in this unit that the unit's own
    C also references by name -- a callback stored into a dispatch table -- lands
    in the symbol table TWICE: defined by the spliced assembly (a real section
    index) and undefined by the C ``extern`` (index 0). Keeping whichever came
    last would call a genuinely defined function undefined and silently drop the
    entire object from the link, so any defined index wins over a later 0.
    """
    sections: dict[str, int] = {}
    for symbol in symbols:
        name = symbol["name"]
        sections[name] = sections.get(name, 0) or symbol.get("shndx", 0)
    return sections


LINK_FLOOR = REPO / "config" / "link_floor.json"


def check_link_floor(count, cobjs=None, rejections=None):
    """Fail when C functions silently drop out of the from-source link.

    Both image SHA1s keep verifying when a TU loses eligibility, because an
    ineligible unit falls back to the retail bytes it was supposed to replace.
    So SHA1 cannot detect this, and neither can verify.py: a function whose
    relocation points at data the linker cannot place still compares equal
    under relocation masking and reports MATCH.

    That combination cost ten functions of proven from-source linking once
    already. `func_00266690` referenced compiler-local `@165` -- its switch
    table, which retail places at 0x00748020 AFTER the table of the unit's
    INCLUDE_ASM neighbour func_00266050 (0x747FE0); the C object's .rodata
    concatenation could not reproduce that gap, and the body also carried the
    wrong GP symbol (iGpffff8570 for retail's 0x84a4). verify.py said MATCH,
    both SHA1s said OK, and the whole cldDayChange.c unit quietly left the
    link (166 -> 165 TUs, 1815 -> 1805 functions). Both were fixed later: the
    fallback .s now carries its own jump table (see mwccgap's rodata
    transplant), and the symbol was corrected against the retail immediate.

    ``count`` is the number of C functions linked from source, not the number
    of translation units: merging files into their original TU legitimately
    reduces the unit count while every function stays linked, so a unit-count
    ratchet forced a manual floor edit (and a merge race) on every merge.

    The floor only ratchets upward: raise it when functions are genuinely added.
    """
    if not LINK_FLOOR.exists():
        return
    policy = json.loads(LINK_FLOOR.read_text())
    floor = policy["linked_function_count"]
    if count >= floor:
        check_required_c_functions(policy.get("required_c_functions", {}), cobjs)
        return
    sys.exit(
        f"build: linked C function count {count} is below the recorded floor {floor}.\n"
        "  A translation unit lost link eligibility. SHA1 cannot catch this -- "
        "the unit falls back to retail bytes -- and verify.py cannot either, "
        "because relocation masking hides an unplaceable operand.\n"
        "  Find it by diffing linked_functions in the --progress-report JSON "
        "against the previous run, then check that function's relocations "
        "resolve to data the object actually places.\n"
        f"  If a function was legitimately removed from C, lower {LINK_FLOOR.name} "
        "deliberately and say why in the commit."
        + format_eligibility_rejections(rejections)
    )


def check_required_c_functions(required, cobjs):
    """Pin proven C bodies to eligible owners, independently of the TU count.

    Eligible objects can also contain INCLUDE_ASM fallbacks. Those markers must
    not satisfy a required C body, even when its bytes and owner still link.
    The optional mapping leaves older count-only floor configurations valid.
    """
    if not isinstance(required, dict):
        sys.exit("build: required_c_functions must map source paths to address lists")
    if not required:
        return
    if cobjs is None:
        sys.exit("build: required C-function check needs eligible C objects")
    owners = {obj["src"].relative_to(REPO).as_posix(): obj for obj in cobjs}
    for source, addresses in required.items():
        if (not isinstance(source, str) or not source.startswith("src/")
                or ".." in source.split("/") or not isinstance(addresses, list)
                or not addresses or any(not isinstance(a, str)
                    or re.fullmatch(r"[0-9a-fA-F]{8}", a) is None for a in addresses)):
            sys.exit("build: invalid required_c_functions entry; expected src/path.c "
                     "and a nonempty list of eight-digit hexadecimal addresses")
        owner = owners.get(source)
        if owner is None:
            sys.exit(f"build: required C owner {source} lost link eligibility; "
                     "unrelated C objects cannot replace it")
        markers = {int(m["addr"], 16) if isinstance(m["addr"], str) else m["addr"]: m
                   for m in owner["funcs"]}
        for address in addresses:
            marker = markers.get(int(address, 16))
            if marker is None or not marker.get("name"):
                sys.exit(f"build: required C function {address} is missing from {source}")
            if any(marker.get(flag, False) for flag in ("stub", "nonmatching", "asm")):
                sys.exit(f"build: required C function {address} in {source} "
                         "is a stub, NONMATCHING body, or assembly fallback")


def format_eligibility_rejections(rejections):
    """Report only public source identifiers and static status/counts.

    These are *current* first failures, not a delta from a previous build.
    Never include object symbols, offsets, raw comparison bytes, compiler
    messages, or local/private input paths.
    """
    if not rejections:
        return ""
    return ("\n  First rejection of each currently ineligible compiled candidate "
            "(includes existing debt; compare previous eligible owner list):\n"
            + "\n".join("  " + row for row in rejections))



def _gcc_unit_has_c(path):
    """True when a gcc unit carries compiled C, not just INCLUDE_ASM.

    Most config/gcc_units.txt entries are pure assembly holders: compiling
    them produces .text no marker owns, which the per-function layout cannot
    place, and their bytes are identical whichever way they arrive. Only the
    units with real reconstructed C -- the CRI ones -- need the compiler.
    """
    try:
        return any(not m.get("asm") and m.get("name") and not m.get("stub")
                   for m in V.scan_markers(path))
    except Exception:
        return False


def eligible_c_objects(c, resolvable, boundaries, gp, cache, window_sizes=None,
                       symbol_addresses=None, rejections=None):
    """Select matching C source units that can be placed byte-exact.

    If supplied, rejections collects the first reason for each compiled
    candidate refused. No diagnostics are printed here.
    """
    retail = V.RetailElf(c["retail_elf"], TARGET, RETAIL_SHA1)
    out = []
    # config/gcc_units.txt lists units retail built with ee-gcc rather than
    # MWCCPS2. Those used to be excluded and linked from their extracted
    # retail assembly instead, so the build needed only one compiler. The CRI
    # units under src/cri ended that: they are reconstructed C that compiles
    # to retail's bytes, and linking assembly over them would throw the
    # source away. ee-gcc is a build requirement now; _compile_unit routes
    # these through tools/eegcc_shim.py.
    sources = sorted(p for p in (REPO / "src").rglob("*.c")
                     if not V.is_generated(p)
                     and (not V.is_gcc_unit(p) or _gcc_unit_has_c(p)))
    def placeable(markers):
        real = [m for m in markers if m["name"]]
        # A stub is a placeholder with no real body, so it can never be placed.
        # A NONMATCHING function whose body is real-but-wrong C would corrupt the
        # image, so it blocks the object too -- EXCEPT when it carries an
        # INCLUDE_ASM fallback. That fallback is the extracted retail assembly:
        # it reproduces the window byte-for-byte by construction and fills it
        # exactly, which is precisely what lets a translation unit containing an
        # unmatched function still link as one object. Rejecting those would
        # reinstate the per-unit guard scheme's whole reason for existing.
        return bool(real) and not any(m["stub"] or (m["nonmatching"] and not m.get("asm")) for m in real)

    def reject(path, markers, reason, marker=None):
        if rejections is None:
            return
        relative = path.relative_to(REPO).as_posix()
        suffix = ""
        if marker is not None:
            # The scanner obtains names from public C, not a compiler/symtab.
            name = marker["name"]
            public_name = name if re.fullmatch(r"[A-Za-z_]\w*", name) else "<marked>"
            suffix = f" {parse_int(marker['addr']):08X} {public_name}"
        rejections.append(f"{relative}{suffix}: {reason} (owner markers={len(markers)})")

    scanned = [(cpath, V.scan_markers(cpath)) for cpath in sources]
    # Each compile is its own mwccgap process; run them concurrently, then the
    # in-order selection below reads the results.
    compiled = parallel_map(lambda cpath: compile_eligibility(c, cpath, cache),
                            [cpath for cpath, markers in scanned if placeable(markers)])
    for cpath, markers in scanned:
        real = [m for m in markers if m["name"]]
        if not placeable(markers):
            continue
        obj = compiled[cpath]
        if obj is None:
            reject(cpath, real, "compile-no-object")
            continue
        symtab = merge_symbol_sections(obj.symbols)
        ok = True
        addrs = []
        for m in real:
            try:
                body, rels = obj.function(m["name"])
            except KeyError:
                reject(cpath, real, "missing-emitted-function", m)
                ok = False
                break
            win = function_window(m["addr"], boundaries, window_sizes)
            if win is None:
                reject(cpath, real, "missing-function-window", m)
                ok = False
                break
            wb = retail.bytes_at(m["addr"], win)
            differing = V.compare(body, rels, wb[:len(body)])[0]
            if differing != 0 or len(body) > win or any(wb[len(body):]):
                if len(body) > win:
                    reason = f"function-overlong (size={len(body)}, window={win})"
                elif differing:
                    reason = (f"function-byte-mismatch (differing={differing}, "
                              f"size={len(body)}, window={win})")
                else:
                    reason = f"nonzero-retail-tail (size={len(body)}, window={win})"
                reject(cpath, real, reason, m)
                ok = False
                break
            for r in rels:
                nm = r["symbol"]
                if nm and symtab.get(nm, 0) == 0 and nm not in resolvable:
                    reject(cpath, real, "function-relocation-unresolved", m)
                    ok = False
                    break
            if not ok:
                break
            addrs.append((m["addr"], win, len(body), symtab.get(m["name"], 0)))
        if not ok or not addrs:
            continue
        addrs.sort()
        if not object_layout_is_placeable(addrs):
            reject(cpath, real, "text-layout-unplaceable")
            continue
        # A verbatim RenderWare unit compiles every function in the source
        # file, marked or not; code no marker owns cannot be placed, so the
        # unit waits until each of its functions is claimed (or the unclaimed
        # ones are guarded out).
        marked_funcs = {m["name"] for m in real}
        unowned = [s for s in obj.symbols
                   if (s["info"] & 0xF) == 2 and s["size"] and s["name"] not in marked_funcs
                   and s["shndx"] not in (0, 0xFFF1)]
        if unowned:
            reject(cpath, real, f"unowned-emitted-functions (count={len(unowned)})")
            continue
        relative = cpath.relative_to(REPO).as_posix()
        has_first_party = any(V.code_origin(relative, marker["addr"]) == "main" for marker in real)
        run_count = len(text_runs(addrs))
        if run_count > 1:
            # Mixed owners retain their native object and per-function origins.
            # A vendor tail must not strand the first-party functions before it.
            # Entirely third-party gapped owners keep their previous restriction.
            if not has_first_party:
                reject(cpath, real, "gapped-third-party-owner")
                continue
            windows_by_address = {address: window for address, window, _size, _section in addrs}
            try:
                placements = [Placement(marker["name"], marker["addr"],
                    windows_by_address[marker["addr"]]) for marker in real]
                if c.get("linker_backend", "mwld") == "gnu":
                    validate_whole_object(obj.data, placements)
                else:
                    split_object(obj.data, placements, relative)
            except SplitError:
                reject(cpath, real, "whole-object-or-split-validation-failed")
                continue
        independent_literals = c.get('linker_backend', 'mwld') == 'gnu' and has_first_party
        data_rejection = [] if rejections is not None else None
        data_ok, sections = plan_data_sections(obj, real, retail, gp, resolvable,
                                              independent_literals=independent_literals,
                                              independent_rodata=independent_literals,
                                              independent_bss=independent_literals,
                                              independent_initialized=independent_literals,
                                              symbol_addresses=symbol_addresses,
                                              rejection=data_rejection)
        if not data_ok:
            reject(cpath, real, "data-placement-" + (
                data_rejection[0] if data_rejection else "unplaceable"))
            continue
        out.append(dict(
            src=cpath,
            start=addrs[0][0],
            end=addrs[-1][0] + addrs[-1][1],
            ranges=[(address, address + window) for address, window, _size, _section in addrs],
            funcs=real,
            sections=sections,
            initialized_data_fingerprints={name: initialized_data_fingerprint(obj, obj.sh[int(match[1], 16)])
                for name in sections if (match := re.fullmatch(r'\.s?data\.p4_([0-9a-f]+)', name))},
            text_run_count=run_count,
        ))
    out.sort(key=lambda d: d["start"])
    return out


# ---------------------------------------------------------------- asm carving

def split_blocks(text):
    """Split a splat asm file into (preamble, [(addr, lines)]). A block begins
    at a `nonmatching`/`glabel` line; its address is the first byte comment."""
    lines = text.splitlines(keepends=True)
    i = 0
    while i < len(lines) and not re.match(r"\s*(nonmatching|glabel)\b", lines[i]):
        i += 1
    preamble = lines[:i]
    blocks = []
    cur = []
    for ln in lines[i:]:
        if re.match(r"\s*nonmatching\b", ln) and cur:
            blocks.append(cur)
            cur = []
        cur.append(ln)
    if cur:
        blocks.append(cur)
    parsed = []
    for blk in blocks:
        addr = None
        for ln in blk:
            m = BYTES_RE.search(ln)
            if m:
                addr = int(m.group(1), 16)
                break
        parsed.append((addr, blk))
    return preamble, parsed


def build_sony_sdk_objects(preamble, sdk_runs, entries, window_sizes):
    sdk_dir = OBJ / "sony_sdk"
    sdk_dir.mkdir(parents=True, exist_ok=True)
    prov_map = V.sony_sdk_provenance()
    retail = image_bytes() if sdk_runs else b""
    sdk_objects = []
    for run in sdk_runs:
        first_addr = run[0][0]
        last_win = window_sizes[run[-1][0]]
        end_addr = run[-1][0] + last_win
        members = {prov_map[a]["member"] for a, _ in run}
        archives = {prov_map[a]["archive"] for a, _ in run}
        if len(archives) == 1 and len(members) == 1:
            arch = list(archives)[0].replace(".a", "")
            mem = list(members)[0].replace(".o", "")
            base_name = f"{arch}_{mem}"
        else:
            base_name = "sony_sdk"
        sdk_obj_name = f"{base_name}_{first_addr:08x}.o"
        sdk_obj_path = sdk_dir / sdk_obj_name
        sdk_s_path = sdk_dir / f"{base_name}_{first_addr:08x}.s"
        sdk_body = []
        funcs_in_obj = []
        for a, b_lines in run:
            sdk_body.extend(b_lines)
            sdk_body.extend(make_sdk_aliases(a, b_lines, prov_map))
            funcs_in_obj.append({"addr": a, "name": prov_map[a]["name"], "origin": "sony_sdk"})
        sdk_s_path.write_text("".join(preamble) + "".join(sdk_body))
        ok, log, _lines = assemble_cached(
            sdk_s_path, sdk_obj_path,
            ref=retail, vram=first_addr, ref_lo=first_addr - VRAM,
            keep_text=True
        )
        if not ok:
            sys.stderr.write(log + "\n")
            sys.exit(f"build: failed to assemble Sony SDK object {sdk_obj_name}")
        patch_align1(sdk_obj_path, ".text")
        entries.append((first_addr, sdk_obj_path, ".text"))
        sdk_objects.append({
            "obj": sdk_obj_path,
            "src": sdk_obj_path.relative_to(REPO),
            "funcs": funcs_in_obj,
            "start": first_addr,
            "end": end_addr,
        })
    return sdk_objects


def build_code_carved(c, name, lo, hi, cobjs, entries, window_sizes):
    """Assemble a code region around matching C bodies and residual SDK/retail ASM."""
    src = ASM / f"{name}.s"
    preamble, blocks = split_blocks(src.read_text())
    seg_lo, seg_hi = VRAM + lo, VRAM + hi
    c_ranges = [(s, e, o) for o in cobjs for s, e in o["ranges"] if seg_lo <= s < seg_hi]
    c_starts = {s for s, _e, _o in c_ranges}

    # Source-linked Sony functions take precedence; assemble only the residual
    # SDK windows, splitting their archived run at each reconstructed C body.
    sdk_runs = []
    cur_run = []
    for addr, blk in blocks:
        if (addr is not None and seg_lo <= addr < seg_hi
                and V.code_origin(None, addr) == "sony_sdk"
                and addr not in c_starts):
            cur_run.append((addr, blk))
        else:
            if cur_run:
                sdk_runs.append(cur_run)
                cur_run = []
    if cur_run:
        sdk_runs.append(cur_run)

    # Build and register Sony SDK objects
    sdk_objects = build_sony_sdk_objects(preamble, sdk_runs, entries, window_sizes)

    sdk_ranges = [(o["start"], o["end"], o) for o in sdk_objects]
    for sdk_start, sdk_end, _ in sdk_ranges:
        if any(start < sdk_end and sdk_start < end for start, end, _ in c_ranges):
            raise ValueError(f"Sony SDK text at {sdk_start:08x} overlaps a linked C object")
    all_carved = sorted(c_ranges + [(s, e, None) for s, e, _o in sdk_ranges])
    starts = [r[0] for r in all_carved]
    # Prefix maxima preserve exact union membership for overlapping/nested ranges;
    # the idx > 0 guard below also covers an empty carved-range list.
    prefix_max_end = []
    for _start, end, _owner in all_carved:
        prefix_max_end.append(max(prefix_max_end[-1], end) if prefix_max_end else end)

    import bisect
    chunks = {}  # chunk index -> list of block lines (order preserved)
    for _addr, blk in blocks:
        pending = []
        current_idx = None
        last_carved = False
        for ln in blk:
            match = BYTES_RE.search(ln)
            if match:
                addr = int(match.group(1), 16)
                idx = bisect.bisect_right(starts, addr)
                carved = idx > 0 and addr < prefix_max_end[idx - 1]
                if carved:
                    pending.clear()
                else:
                    chunks.setdefault(idx, []).extend(pending)
                    pending.clear()
                    chunks[idx].append(ln)
                    current_idx = idx
                last_carved = carved
                continue
            if ln.strip().startswith("endlabel"):
                if not last_carved and current_idx is not None:
                    chunks[current_idx].append(ln)
                continue
            pending.append(ln)
        if pending and not last_carved and current_idx is not None:
            chunks[current_idx].extend(pending)
    # emit + assemble each chunk, compute its start address
    chunk_dir = ASM / "chunks"
    chunk_dir.mkdir(parents=True, exist_ok=True)
    jobs = []
    for idx, body in sorted(chunks.items()):
        first = None
        for ln in body:
            m = BYTES_RE.search(ln)
            if m:
                first = int(m.group(1), 16)
                break
        if first is None:
            continue
        cpath = chunk_dir / f"{name}_{idx}.s"
        cpath.write_text("".join(preamble) + "".join(body))
        jobs.append((first, cpath, OBJ / f"{name}_{idx}.o"))
    image = image_bytes()

    def assemble_chunk(job):
        first, cpath, obj = job
        return assemble_cached(cpath, obj, ref=image, vram=first, ref_lo=first - VRAM, keep_text=True)

    # Chunks are independent objects; cache misses each spend several
    # assembler/objcopy runs, so run them concurrently.
    results = parallel_map(assemble_chunk, jobs)
    for job in jobs:
        first, cpath, obj = job
        ok, log, lines = results[job]
        cpath.write_text("".join(lines))
        if not ok:
            sys.stderr.write(log + "\n")
            sys.exit(f"build: failed to assemble {cpath.name}")
        patch_align1(obj, ".text")
        entries.append((first, obj, ".text"))
    return sdk_objects

def build_code_plain(c, name, lo, hi, entries):
    src = ASM / f"{name}.s"
    obj = OBJ / f"{name}.o"
    ok, log, lines = assemble_cached(src, obj, ref=image_bytes(), vram=VRAM + lo, ref_lo=lo, keep_text=True)
    src.write_text("".join(lines))
    if not ok:
        sys.stderr.write(log + "\n")
        sys.exit(f"build: failed to assemble {name}")
    patch_align1(obj, ".text")
    entries.append((VRAM + lo, obj, ".text"))


def build_data_carved(name, lo, hi, data_carves, entries):
    """Emit the data blob as .incbin pieces around the C-owned data ranges."""
    seg_lo, seg_hi = VRAM + lo, VRAM + hi
    carves = sorted((s, e) for s, e in data_carves if seg_lo <= s < seg_hi)
    pieces = []
    cur = lo
    for s, e in carves:
        s_off, e_off = s - VRAM, e - VRAM
        if s_off > cur:
            pieces.append((cur, s_off))
        cur = max(cur, e_off)
    if cur < hi:
        pieces.append((cur, hi))
    chunk_dir = ASM / "chunks"
    chunk_dir.mkdir(parents=True, exist_ok=True)
    for i, (a, b) in enumerate(pieces):
        src = chunk_dir / f"{name}_{i}.s"
        obj = OBJ / f"{name}_{i}.o"
        src.write_text(f'.section .{name}, "aw"\n.incbin "../image.bin", {hex(a)}, {hex(b - a)}\n')
        ok, log, _ = assemble_cached(src, obj, keep_text=False)
        if not ok:
            sys.stderr.write(log + "\n")
            sys.exit(f"build: failed to assemble {name}_{i}")
        patch_align1(obj, f".{name}")
        entries.append((VRAM + a, obj, f".{name}"))


def _include_dirs(flags):
    directories = []
    index = 0
    while index < len(flags):
        flag = flags[index]
        if flag == "-I" and index + 1 < len(flags):
            index += 1
            value = flags[index]
        elif flag.startswith("-I") and len(flag) > 2:
            value = flag[2:]
        else:
            index += 1
            continue
        path = Path(value)
        directories.append(path if path.is_absolute() else REPO / path)
        index += 1
    return directories


def _mwccgap_flags(c, src=None):
    """Return the compiler/assembler flags shared by every C compile path."""
    flags = [
        "--mwcc-path", V.unit_compiler(Path(src), c) if src is not None else c["mwcc"],
        "--asm-dir-prefix", str(REPO),
        "--symbol-map", str(REPO / "config" / "symbol_addrs.txt"),
        "--macro-inc-path", str(ASM / "macro.inc"),
        "--as-march", "r5900", "--as-mabi", "eabi",
        *(V.unit_compile_flags(Path(src), c["cflags"]) if src is not None else c["cflags"]),
        "-Iinclude",
    ]
    if AS_TOOL is not None and not AS_TOOL.wsl and len(AS_TOOL.argv) == 1:
        flags[0:0] = ["--as-path", AS_TOOL.argv[0]]
    return flags


def _compile_with_mwccgap(c, src, output):
    mwccgap = REPO / "tools" / "mwccgap" / "mwccgap.py"
    sh(
        [sys.executable, str(mwccgap), str(src), str(output),
         *_mwccgap_flags(c, src)],
        cwd=str(REPO),
    )


def _unit_flags(c, src):
    """Cache-key flags for a unit, from whichever compiler actually builds it.

    `_mwccgap_flags` calls `V.unit_compiler`, which resolves the unit's key
    against `mwcc_versions` -- and a gcc unit's key names an ee-gcc include
    set, not a Metrowerks build, so asking mwccgap about it is an error.
    """
    if V.is_gcc_unit(Path(src)):
        key = V.compiler_units().get(
            Path(src).resolve().relative_to(REPO).as_posix()) or "eegcc296"
        return [*c["compile_flags"], *V.version_flags().get(key, [])]
    return _mwccgap_flags(c, src)


def _compile_unit(c, src, output):
    """Compile one unit with whichever compiler retail used for it.

    `config/gcc_units.txt` units go through tools/eegcc_shim.py, which
    compiles to assembly, splices the INCLUDE_ASM listings and assembles.
    verify.py already owns that invocation, including the per-unit include
    set, so it is reused here rather than duplicated.
    """
    if V.is_gcc_unit(src):
        compiled, log = V._compile_gcc(src, c, Path(output))
        if not compiled:
            sys.stderr.write(log)
            sys.exit(f"build: ee-gcc failed for {src.relative_to(REPO)}")
        return
    _compile_with_mwccgap(c, src, output)


INCLUDE_ASM_CACHE_RE = re.compile(
    r'^\s*INCLUDE_(?:ASM|RODATA)\s*\(\s*"([^"]*)"\s*,\s*'
    r"([A-Za-z_][A-Za-z0-9_]*)"
)


def _cache_asm_inputs(source):
    if source is None:
        return []
    paths = []
    for line in source.read_text(errors="replace").splitlines():
        match = INCLUDE_ASM_CACHE_RE.match(line)
        if match:
            paths.append(REPO / match.group(1) / f"{match.group(2)}.s")
    return paths


def _cache_inputs(mode, source=None):
    inputs = [Path(__file__), Path(BC.__file__)]
    inputs.extend(sorted((REPO / "tools" / "mwccgap").rglob("*.py")))
    inputs.append(ASM / "macro.inc")
    inputs.extend(_cache_asm_inputs(source))
    # gcc_units.txt is still consulted to EXCLUDE those units from the C build,
    # so it belongs in the key for every source rather than only for them.
    inputs.append(V.GCC_UNITS_PATH)
    inputs.append(V.COMPILER_UNITS_PATH)
    if mode == "eligibility":
        inputs.append(Path(V.__file__))
    return inputs


def _cache_tools(c, mode, src=None):
    # A gcc unit is not built by mwcc at all, so its cache key must name the
    # ee-gcc root instead; otherwise swapping toolchains would reuse objects
    # built by the other compiler.
    if src is not None and V.is_gcc_unit(Path(src)):
        tools = {"eegcc": str(c.get("eegcc_root", "")),
                 "eegcc_flags": V.version_flags().get(
                     V.compiler_units().get(
                         Path(src).resolve().relative_to(REPO).as_posix())
                     or "eegcc296", [])}
        if AS_TOOL is not None:
            tools["assembler"] = AS_TOOL.argv
        return tools
    tools = {"mwcc": V.unit_compiler(Path(src), c) if src is not None else c["mwcc"]}
    if AS_TOOL is not None:
        tools["assembler"] = AS_TOOL.argv
    if mode == "link":
        tools["objcopy"] = OBJCOPY_TOOL.argv
    return tools


def compile_eligibility(c, src, cache):
    relative = src.relative_to(REPO)
    obj = OBJ / "eligibility" / (relative.as_posix().replace("/", "_") + ".o")
    # Both the eligibility and link paths now compile through mwccgap, so the
    # cache key must record the mwccgap flags actually used -- keying on the
    # bare compile_flags would miss an assembler/prefix change.
    flags = _unit_flags(c, src)

    def produce(temporary):
        _compile_unit(c, src, temporary)
        return True, ""

    compiled, _log = cache.build(
        mode="eligibility",
        output=obj,
        source=src,
        include_dirs=_include_dirs(c["compile_flags"]),
        flags=flags,
        tools=_cache_tools(c, "eligibility", src),
        inputs=_cache_inputs("eligibility", src),
        producer=produce,
    )
    return V.ObjectFile(obj) if compiled else None


def compile_c(c, src, obj, cache):
    def produce(temporary):
        _compile_unit(c, src, temporary)
        progbitsify(temporary)
        return True, ""

    compiled, log = cache.build(
        mode="link",
        output=obj,
        source=src,
        include_dirs=_include_dirs(c["compile_flags"]),
        flags=_unit_flags(c, src),
        tools=_cache_tools(c, "link", src),
        inputs=_cache_inputs("link", src),
        producer=produce,
    )
    if not compiled:
        if log:
            sys.stderr.write(log)
        sys.exit(f"build: failed to compile {src.relative_to(REPO)}")


def prepare_link_objects(cobj, owner, linker_backend="mwld"):
    """Materialize a linked owner's real object fragments and placement entries.

    The original owner remains one progress-record source. Only its physical
    MWLD link inputs multiply. GNU keeps the original owner whole. A data-only
    fragment is returned even without an
    allocated placement, so any original ABS/COMMON definitions are retained.
    """
    if linker_backend not in ("mwld", "gnu"):
        raise ValueError(f"unknown linker backend: {linker_backend}")
    windows = {start: end - start for start, end in owner["ranges"]}
    placements = [Placement(marker["name"],
        marker["addr"] if isinstance(marker["addr"], int) else int(marker["addr"], 16),
        windows[marker["addr"] if isinstance(marker["addr"], int) else int(marker["addr"], 16)])
        for marker in owner["funcs"]]
    entries = []
    owner["private_bridges"] = []
    trim_placed_rodata(cobj, owner["sections"])
    if owner.get("text_run_count", 1) > 1 and linker_backend == "mwld":
        relative = owner["src"].relative_to(REPO).as_posix()
        result = split_object(cobj.read_bytes(), placements, relative)
        owner["private_bridges"] = [bridge["name"] for bridge in result.bridges]
        objects = []
        data_object = None
        for fragment in result.fragments:
            path = cobj.with_name(cobj.stem + "." + fragment.label + ".o")
            temporary = path.with_suffix(".tmp")
            temporary.write_bytes(fragment.data)
            temporary.replace(path)
            objects.append(path)
            for placement in fragment.placements:
                entries.append((placement.address, path, ".text." + placement.name))
            if fragment.label == "data":
                data_object = path
        if data_object is None:
            raise ValueError("split object has no data/metadata fragment")
    else:
        if owner.get("text_run_count", 1) > 1:
            validate_whole_object(cobj.read_bytes(), placements)
        rename_text_sections(cobj, {p.name: p.address for p in placements})
        if linker_backend == 'gnu':
            native = V.ObjectFile(cobj)
            independent_names = {}
            for name, (address, size) in owner['sections'].items():
                match = re.fullmatch(r'(\.lit[48]|\.rodata|\.s?bss|\.s?data)\.p4_([0-9a-f]+)', name)
                if match:
                    literal = match[1] in ('.lit4', '.lit8')
                    kind = 'Literal section' if literal else f'Independent {match[1]}'
                    index = int(match[2], 16)
                    if not 0 < index < len(native.sections):
                        raise ValueError(f'{kind} index changed after eligibility')
                    section = native.sections[index]
                    if (section['name'] != match[1] or section['size'] != size
                            or address % max(section['addralign'], 1)):
                        raise ValueError(f'{kind} layout changed after eligibility')
                    if match[1] == '.rodata':
                        relocs = section_relocs(native, index)
                        if (section['type'] != 1 or section['flags'] & 2 == 0
                                or section['flags'] & (1 | 4) or size % 4
                                or len(relocs) != size // 4
                                or {offset for offset, reloc_type, _symbol in relocs}
                                   != set(range(0, size, 4))
                                or any(reloc_type != 2 or not symbol
                                       for _offset, reloc_type, symbol in relocs)):
                            raise ValueError('Independent .rodata shape changed after eligibility')
                    if match[1] in ('.bss', '.sbss'):
                        # compile_c materializes NOBITS as zero PROGBITS before
                        # this step. Keep its exact extent, alignment and symbols.
                        if (section['type'] != 1 or section['flags'] & 3 != 3
                                or section['flags'] & ~0x10000003
                                or any(candidate['type'] in (4, 9) and candidate['size']
                                       and candidate.get('info') == index for candidate in native.sh)
                                or native.data[section['offset']:section['offset'] + size] != bytes(size)):
                            raise ValueError(f'{kind} shape changed after eligibility')
                    if match[1] in ('.data', '.sdata'):
                        fingerprint = initialized_data_fingerprint(native, section)
                        if (fingerprint is None or fingerprint != owner.get(
                                'initialized_data_fingerprints', {}).get(name)):
                            raise ValueError(f'{kind} payload or relocations changed after eligibility')
                    independent_names[index] = name
            rename_sections(cobj, independent_names)
        leftover = [s for s in V.ObjectFile(cobj).sections if s["name"] == ".text" and s["size"]]
        if leftover:
            sys.exit(f"build: {cobj.name} has .text sections no placed marker owns; "
                     "cannot lay it out per function")
        objects = [cobj]
        data_object = cobj
        entries.extend((p.address, cobj, ".text." + p.name) for p in placements)
    for name, (base, _size) in owner["sections"].items():
        entries.append((base, data_object, name))
    return objects, entries


def finalize_private_symbols(linked, names):
    """MWLD drops hidden visibility; restore only the generated aliases to local."""
    if not names:
        return
    original = linked.read_bytes()
    localized = localize_private_bridges(original, names)
    temporary = linked.with_suffix(".symbols.tmp")
    temporary.write_bytes(localized)
    temporary.replace(linked)


# ---------------------------------------------------------------- link

def lcf_placements(entries):
    placed = []
    for start, obj, sec in sorted(entries, key=lambda entry: entry[0]):
        placed.append(f"        . = {start:#010x};")
        placed.append(f"        {obj.name} ({sec})")
    return placed


def write_lcf(entries, gp, defs):
    body = []
    if gp is not None:
        body.append(f"    _gp = {gp:#010x};")
    for nm, addr in sorted(defs.items(), key=lambda kv: kv[1]):
        body.append(f"    {nm} = {addr:#010x};")
    placed = lcf_placements(entries)
    lcf = (
        "MEMORY {\n"
        f"    image : ORIGIN = {VRAM:#x}, LENGTH = {IMAGE_SIZE:#x}\n"
        "}\n"
        "SECTIONS {\n"
        + "\n".join(body) + "\n"
        "    .image : {\n" + "\n".join(placed) + "\n    } > image\n"
        "}\n"
    )
    (BUILD / "slus21782.lcf").write_text(lcf)


def link(c, entries, additional_objects=(), *, gp=None, defs=None):
    if c.get("linker_backend", "mwld") == "gnu":
        tool = c.get("gnu_ld_tool") or A.find_gnu_tool("mipsel-linux-gnu-ld", "P4_LD")
        entry_symbol = ELF_TARGET.get("entry_symbol", f"func_{parse_int(ELF_TARGET['entry']):08x}")
        return G.link(tool, entries, additional_objects, BUILD, VRAM, IMAGE_SIZE,
                      entry_symbol, parse_int(ELF_TARGET["entry"]), gp, defs or {})
    objs, seen = [], set()
    for _a, obj, _s in sorted(entries, key=lambda e: e[0]):
        if str(obj) not in seen:
            seen.add(str(obj))
            objs.append(str(obj))
    for obj in additional_objects:
        if str(obj) not in seen:
            seen.add(str(obj))
            objs.append(str(obj))
    entry_symbol = ELF_TARGET.get("entry_symbol", f"func_{parse_int(ELF_TARGET['entry']):08x}")
    args = [c["ld_exe"], "-nostdlib", "-nodeadstrip", "-m", entry_symbol,
            "-o", str(BUILD / "slus21782.elf"), str(BUILD / "slus21782.lcf"), *objs]
    response = BUILD / "slus21782.rsp"
    response.write_text(subprocess.list2cmdline(args[1:]), encoding="utf-8")
    sh([args[0], f"@{response}"])



def linked_function_records(cobjs, windows):
    """Return unique C-owned functions at authoritative window starts.

    ``scan_markers`` normally provides integer addresses, but progress-verifier
    rows encode them as hexadecimal strings. Normalize either representation
    before comparing against the integer window map loaded for this build.
    """
    authoritative_addresses = set(windows)
    by_address = {}
    for obj in cobjs:
        source = obj["src"].relative_to(REPO).as_posix()
        for func in obj["funcs"]:
            marker_address = func["addr"]
            try:
                address = (int(marker_address, 16)
                           if isinstance(marker_address, str) else int(marker_address))
            except (TypeError, ValueError):
                sys.exit(
                    f"build: invalid marker address {marker_address!r} "
                    f"for {func['name']} in {source}"
                )
            if address not in authoritative_addresses:
                sys.exit(
                    f"build: marker address {address:#010x} for {func['name']} "
                    f"in {source} is not an authoritative function window"
                )
            record = (func["name"], source)
            previous = by_address.get(address)
            if previous is not None and previous != record:
                sys.exit(
                    f"build: conflicting markers at {address:#010x}: "
                    f"{previous[0]} in {previous[1]} vs {record[0]} in {record[1]}"
                )
            by_address[address] = record
    return [
        {"address": f"{address:08x}", "name": name, "file": source,
         "origin": V.code_origin(source, address)}
        for address, (name, source) in sorted(by_address.items())
    ]


def write_progress_report(path, image_sha1, retail_sha1, function_total, cobjs, linked_functions):
    """Atomically publish successful real-C linkage information."""
    import tempfile

    path = Path(path)
    report = {
        "schema_version": 1,
        "build_succeeded": True,
        "image_sha1": image_sha1,
        "retail_sha1": retail_sha1,
        "function_total": function_total,
        "linked_tu_count": len({row["file"] for row in linked_functions}) if linked_functions else len(cobjs),
        "linked_function_count": len(linked_functions),
        "linked_functions": linked_functions,
    }
    path.parent.mkdir(parents=True, exist_ok=True)
    temp_path = None
    try:
        with tempfile.NamedTemporaryFile(
            mode="w", encoding="utf-8", dir=path.parent,
            prefix=f".{path.name}.", suffix=".tmp", delete=False,
        ) as temp:
            temp_path = Path(temp.name)
            json.dump(report, temp, indent=2, sort_keys=True)
            temp.write("\n")
        os.replace(temp_path, path)
    except Exception:
        if temp_path is not None:
            temp_path.unlink(missing_ok=True)
        raise

def build_matching_elf(c, n_cobj, n_sdk=0):
    linked = (BUILD / "slus21782.elf").read_bytes()
    retail, retail_load_header, image = retail_load(c)
    phoff = struct.unpack_from("<I", linked, 0x1C)[0]
    phentsize, phnum = struct.unpack_from("<HH", linked, 0x2A)
    payload = None
    for index in range(phnum):
        header = phoff + index * phentsize
        if header + 32 > len(linked):
            print("build: linked ELF program header table is truncated")
            return 1
        segment = struct.unpack_from("<IIIIIIII", linked, header)
        if segment[0] == 1 and segment[2] == VRAM:
            payload = linked[segment[1]:segment[1] + segment[4]]
            break
    if payload is None:
        print("build: no loadable segment at target VRAM in linked output")
        return 1
    print(f"C objects linked from source: {n_cobj}")
    if n_sdk:
        print(f"Sony SDK objects linked: {n_sdk}")
    image_sha1 = hashlib.sha1(payload).hexdigest()
    img_ok = payload == image
    print(f"loadable image sha1: {image_sha1}  {'OK' if img_ok else 'MISMATCH'}")
    if not img_ok:
        for index in range(min(len(payload), len(image))):
            if payload[index] != image[index]:
                print(f"  first diff at vram {VRAM + index:#x} (payload {payload[index:index + 4].hex()} "
                      f"vs retail {image[index:index + 4].hex()})")
                break
        if len(payload) != len(image):
            print(f"  payload size {len(payload):#x}; expected {len(image):#x}")
        return 1
    offset = retail_load_header["offset"]
    final = retail[:offset] + payload + retail[offset + len(payload):]
    output = BUILD / ELF_TARGET["filename"]
    output.write_bytes(final)
    got = hashlib.sha1(final).hexdigest()
    whole_ok = got == RETAIL_SHA1
    print(f"{ELF_TARGET['filename']} sha1: {got}  {'OK' if whole_ok else 'MISMATCH'}")
    return 0 if whole_ok else 1


AS_TOOL = None
OBJCOPY_TOOL = None
CACHE_TOOL_VERSIONS = {}


def main():
    global AS_TOOL, OBJCOPY_TOOL, CACHE_TOOL_VERSIONS, _IMAGE_BYTES, ASM_CACHE
    parser = argparse.ArgumentParser()
    parser.add_argument("--progress-report", type=Path, metavar="PATH")
    parser.add_argument("--setup-only", action="store_true")
    parser.add_argument("--linker-backend", choices=("mwld", "gnu"),
                        help="override the configured GNU ld or MWLD backend; compilation is unchanged")
    args, _unknown = parser.parse_known_args()
    c = cfg()
    if args.linker_backend:
        c["linker_backend"] = args.linker_backend
    BUILD.mkdir(exist_ok=True)
    OBJ.mkdir(parents=True, exist_ok=True)
    ASM.mkdir(exist_ok=True)
    if args.setup_only:
        extract_image(c)
        print("wrote image.bin")
        return
    # A complete output ELF is hash-verified against retail, so a normal build
    # always needs the verified source ELF even when no C translation unit exists.
    retail_load(c)
    if not IMAGE.is_file():
        extract_image(c)
    _IMAGE_BYTES = validate_image()
    for name, kind, lo, hi in SEGMENTS:
        if kind == "code" and not (ASM / f"{name}.s").is_file():
            sys.exit(f"build: {name}.s missing; run `make split` first")
    if c["linker_backend"] == "gnu":
        c["gnu_ld_tool"] = A.find_gnu_tool("mipsel-linux-gnu-ld", "P4_LD")
    elif not c.get("ld_exe"):
        sys.exit("build: set mwcc/ld_exe in tools/build_config.local.json or P4_MWCC")
    source_files = list((REPO / "src").rglob("*.c"))
    if source_files and not c.get("mwcc"):
        sys.exit("build: matched C sources require mwcc in tools/build_config.local.json or P4_MWCC")
    AS_TOOL = A.find_gnu_tool("mipsel-linux-gnu-as", "P4_AS")
    OBJCOPY_TOOL = A.find_gnu_tool("mipsel-linux-gnu-objcopy", "P4_OBJCOPY")
    CACHE_TOOL_VERSIONS = {
        "assembler": BC.tool_version_identity(AS_TOOL.argv),
        "objcopy": BC.tool_version_identity(OBJCOPY_TOOL.argv),
        "python": {
            "implementation": sys.implementation.name,
            "cache_tag": sys.implementation.cache_tag,
            "version": list(sys.version_info[:3]),
        },
    }
    cache = BC.ObjectCache(BUILD / "cache" / "c", REPO)
    ASM_CACHE = BUILD / "cache" / "asm"

    gp, defs = load_lcf_symbols()
    symbol_addresses = load_symbol_addr_map()
    # Whole-file TUs may reference sibling C objects or immutable fallback ASM
    # spellings; both canonical names and address-form aliases must resolve.
    resolvable = set(defs) | set(symbol_addresses) | source_marker_names()
    for name, address in defs.items():
        if name in symbol_addresses and symbol_addresses[name] != address:
            raise ValueError(f'configured symbol address disagreement for {name}')
        symbol_addresses[name] = address
    boundaries = load_windows()
    window_sizes = load_window_sizes()
    rejections = []
    cobjs = (
        eligible_c_objects(c, resolvable, boundaries, gp, cache, window_sizes,
                           symbol_addresses=symbol_addresses, rejections=rejections)
        if c.get("retail_elf") else []
    )
    print(f"eligible C objects: {len(cobjs)}  "
          f"({', '.join(o['src'].name for o in cobjs) if cobjs else 'none'})")
    linked_functions = linked_function_records(cobjs, boundaries)
    print(f"C functions linked from source: {len(linked_functions)}")
    check_link_floor(len(linked_functions), cobjs, rejections)

    entries = []
    # Compile each decompiled TU once; place its .text and every owned data
    # section, and record the retail ranges to carve out of the baseline.
    c_text_ranges = []
    data_carves = []
    def link_object(o):
        return OBJ / (o["src"].relative_to(REPO / "src").as_posix().replace("/", "_") + ".o")

    # Compile every linked unit concurrently (one mwccgap process each);
    # placement below stays in cobjs order.
    parallel_map(lambda index: compile_c(c, cobjs[index]["src"], link_object(cobjs[index]), cache),
                 range(len(cobjs)))
    for o in cobjs:
        cobj = link_object(o)

        o["obj"] = cobj
        o["objects"], object_entries = prepare_link_objects(cobj, o, c["linker_backend"])
        entries.extend(object_entries)
        c_text_ranges.extend((s, e, o) for s, e in o["ranges"])
        for _name, (base, size) in o["sections"].items():
            data_carves.append((base, base + size))
    print(cache.summary(("eligibility", "link")))

    # Splat ASM and audited fallbacks may reference either spelling for a
    # carved C function. Define the missing spelling at its retail address.
    for o in cobjs:
        for marker in o["funcs"]:
            address = marker["addr"]
            if isinstance(address, str):
                address = int(address, 16)
            symbol_addresses.setdefault(f"func_{address:08x}", address)
    if c_text_ranges:
        c_exports = set()
        for o in cobjs:
            for obj in o["objects"]:
                c_exports |= c_object_exports(obj)
        for nm, addr in symbol_addresses.items():
            if nm in c_exports or nm in defs:
                continue
            if any(s <= addr < e for s, e, _o in c_text_ranges):
                defs[nm] = addr

    all_sdk_objects = []
    for name, kind, lo, hi in SEGMENTS:
        if kind == "code":
            has_c = any(VRAM + lo <= s < VRAM + hi for s, _e, _o in c_text_ranges)
            has_sdk = any(
                V.code_origin(None, addr) == "sony_sdk"
                for addr in (boundaries or [])
                if VRAM + lo <= addr < VRAM + hi
            )
            if has_c or has_sdk:
                sdk_objs = build_code_carved(c, name, lo, hi, cobjs, entries, window_sizes)
                all_sdk_objects.extend(sdk_objs)
            else:
                build_code_plain(c, name, lo, hi, entries)
        else:
            build_data_carved(name, lo, hi, data_carves, entries)

    for sdk_obj in all_sdk_objects:
        for func in sdk_obj["funcs"]:
            addr = func["addr"]
            symbol_addresses.setdefault(f"func_{addr:08x}", addr)
            symbol_addresses.setdefault(func["name"], addr)

    unresolved = set()
    for o in cobjs:
        for obj in o["objects"]:
            unresolved |= c_object_undefineds(obj)
    exported = set()
    seen_objects = set()
    for _address, obj, _section in entries:
        if obj in seen_objects:
            continue
        seen_objects.add(obj)
        exported |= c_object_exports(obj)
    for o in cobjs:
        for obj in o["objects"]:
            if obj not in seen_objects:
                seen_objects.add(obj)
                exported |= c_object_exports(obj)
    complete_missing_definitions(defs, unresolved, exported, symbol_addresses)
    if c["linker_backend"] == "mwld":
        write_lcf(entries, gp, defs)
    link(c, entries, [obj for owner in cobjs for obj in owner["objects"]], gp=gp, defs=defs)
    finalize_private_symbols(BUILD / "slus21782.elf",
        [name for owner in cobjs for name in owner.get("private_bridges", [])])
    status = build_matching_elf(c, len(cobjs), len(all_sdk_objects))
    if status == 0 and args.progress_report is not None:
        all_linked_functions = list(linked_functions)
        seen_addresses = {int(r["address"], 16) for r in all_linked_functions}
        for sdk_obj in all_sdk_objects:
            sdk_file = sdk_obj["src"].as_posix()
            for func in sdk_obj["funcs"]:
                addr = func["addr"]
                if addr not in seen_addresses:
                    seen_addresses.add(addr)
                    all_linked_functions.append({
                        "address": f"{addr:08x}",
                        "name": func["name"],
                        "file": sdk_file,
                        "origin": "sony_sdk",
                    })
        all_linked_functions.sort(key=lambda r: int(r["address"], 16))
        write_progress_report(
            args.progress_report,
            hashlib.sha1(IMAGE.read_bytes()).hexdigest(),
            hashlib.sha1((BUILD / ELF_TARGET["filename"]).read_bytes()).hexdigest(),
            len(boundaries),
            cobjs,
            all_linked_functions,
        )
    sys.exit(status)


if __name__ == "__main__":
    main()
