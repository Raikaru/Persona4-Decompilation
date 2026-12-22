#!/usr/bin/env python3
"""Opt-in categorical return-provenance check for two P4 retail wrappers.

This is not a build/verifier gate. The input is the already-authorized retail
ELF in P4_RETAIL_ELF. Only the two fixed owner windows are fetched. No instruction,
byte, register value, path, exception, or intermediate result is printed.
The restricted analysis is deliberately incomplete: unsupported operations,
indirect calls, control flow outside a window, uncertain stack recovery, loops,
mixed exits, or a bounded-work exhaustion produce UNKNOWN.
"""
from __future__ import annotations

from dataclasses import dataclass
import contextlib
import hashlib
import io
import json
import os
from pathlib import Path
import struct
import sys
from typing import NamedTuple

FORWARDS = "FORWARDS_CALLEE_RESULT"
DOES_NOT_FORWARD = "DOES_NOT_FORWARD"
UNKNOWN = "UNKNOWN"

# Fixed public symbol provenance for the exact target, not a user-selected range.
# The catalog gives owner window lengths; the expected file hashes pin both
# the metadata and the approved target layout (not the checker to a verifier edit).
RETAIL_SHA1 = "4eeec0360cf2715535d9f7e52eb69d786fb0158c"
TARGET_SHA256 = "cb4fffeb0f711f8d97efb9d08776659e9a32b013043f3b59a9ea5bc582c5a85d"
WINDOWS_SHA256 = "bb6362c8ff98699997fec2224714c41b39efcc85625979acbccdc71b063d3cbe"
OWNERS = (
    ("mdlEffectIsActive", 0x004B1540, 32, 0x004860F0, frozenset()),
    ("fclCombineEventSceneCreate", 0x0033E120, 192, 0x00451FC0,
     frozenset({0x0044EA90})),  # known direct allocation-site tag helper
)
MAX_WORDS = 256
MAX_STATES = 4096
MAX_FRAME = 65536

# Abstract values track provenance, not concrete retail data. OTHER is known
# independent of the designated callee result; UNK could contain either.
class Value(NamedTuple):
    tag: str
    offset: int = 0


UNK = Value("unknown")
OTHER = Value("other")
RESULT = Value("result")
RA = Value("caller_return")
ZERO = Value("zero")


def stack(offset: int) -> Value:
    return Value("stack", offset)


@dataclass(frozen=True)
class State:
    regs: tuple[Value, ...]
    # Exact caller-frame intervals (offset, width in bytes, value).
    slots: tuple[tuple[int, int, Value], ...] = ()


class Unsupported(Exception):
    """Internal failure; the CLI never prints exception messages."""


# The EE EABI preserves s0-s7 and fp on a normally returning, conforming call.
# SP is preserved; all caller-saved state and all tracked memory are forgotten.
# This assumes an ordinary ABI-conforming return, not arbitrary corrupt code.
PRESERVED = frozenset(range(16, 24)) | {29, 30}


def initial() -> State:
    regs = [OTHER] * 32
    regs[0], regs[29], regs[31] = ZERO, stack(0), RA
    return State(tuple(regs))


def setreg(s: State, n: int, value: Value) -> State:
    if n == 0:
        return s
    regs = list(s.regs)
    regs[n] = value
    slots = s.slots
    if n == 29:
        # A dynamic/released frame is not evidence of retained caller slots.
        if value.tag != "stack" or s.regs[29].tag != "stack":
            slots = ()
        else:
            slots = tuple(x for x in slots if value.offset <= x[0] and x[0] + x[1] <= 0)
    return State(tuple(regs), slots)


def withslots(s: State, slots: tuple[tuple[int, int, Value], ...]) -> State:
    return State(s.regs, slots)


def after_call(s: State, intended: bool) -> State:
    if s.regs[29].tag != "stack" or s.regs[29].offset % 16:
        raise Unsupported()
    # SP provenance is a prerequisite for any admitted normal call. Do not
    # retain any stack spill across a call: a pointer passed to the callee
    # may alias it, even if current value provenance is otherwise known.
    regs = [v if i in PRESERVED else UNK for i, v in enumerate(s.regs)]
    regs[0] = ZERO
    regs[2] = RESULT if intended else UNK
    regs[31] = OTHER  # jal sets a link, not caller's original return address.
    return State(tuple(regs))


def signed16(n: int) -> int:
    return n - 0x10000 if n & 0x8000 else n


class Op(NamedTuple):
    kind: str
    a: int = 0
    b: int = 0
    c: int = 0
    width: int = 0


# Limited, explicit MIPS/EE encodings. Unused special fields are checked.
# No textual disassembler aliases, unknown decoder result, or generic
# "assume harmless" instruction class is used.
def decode(word: int, pc: int) -> Op:
    op = word >> 26
    rs, rt = (word >> 21) & 31, (word >> 16) & 31
    rd, sa, fn = (word >> 11) & 31, (word >> 6) & 31, word & 63
    imm = word & 0xFFFF
    off = signed16(imm)
    if op == 0:
        if word == 0:
            return Op("nop")
        if fn == 8 and rs == 31 and rt == rd == sa == 0:
            return Op("return")
        if fn in (0x21, 0x25, 0x2D) and sa == 0:
            # addu (word), or (full), daddu (full).
            return Op({0x21: "add32", 0x25: "or", 0x2D: "add64"}[fn], rd, rs, rt)
        if fn == 0 and rs == 0 and sa == 0:
            return Op("copy32", rd, rt)
        raise Unsupported()  # e.g. jalr, unusual jr, traps, variable/conditional writes.
    if op in (2, 3):
        target = ((pc + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
        return Op("jump" if op == 2 else "call", target)
    if op in (4, 5):
        return Op("beq" if op == 4 else "bne", rs, rt, pc + 4 + off * 4)
    # Other branches (especially branch-likely) are unsupported, rather than
    # accidentally treating their annulled delay slots as ordinary instructions.
    if op in (9, 0x19):
        return Op("addi32" if op == 9 else "addi64", rt, rs, off)
    if op == 0x0D:
        return Op("ori", rt, rs, imm)
    if op == 0x0F and rs == 0:
        return Op("constant", rt)
    loads = {0x20: 1, 0x21: 2, 0x23: 4, 0x24: 1, 0x25: 2, 0x27: 4,
             0x37: 8, 0x1E: 16}
    stores = {0x28: 1, 0x29: 2, 0x2B: 4, 0x3F: 8, 0x1F: 16}
    if op in loads:
        return Op("load", rt, rs, off, loads[op])
    if op in stores:
        return Op("store", rt, rs, off, stores[op])
    raise Unsupported()


def copy_value(v: Value, narrow: bool) -> Value:
    # 32-bit operations preserve the low-word result. RA and stack pointers
    # additionally need their full value; cannot infer it from a narrowing copy.
    if narrow and v.tag in ("caller_return", "stack"):
        return UNK
    return v


def transformed(*vs: Value) -> Value:
    # An arbitrary transformation of a tracked result might preserve it,
    # so we cannot classify it definitively as non-forwarding.
    if any(v.tag in ("result", "unknown", "stack", "caller_return") for v in vs):
        return UNK
    return OTHER


def local_access(s: State, base: Value, off: int, width: int) -> int | None:
    sp = s.regs[29]
    if base.tag != "stack" or sp.tag != "stack":
        return None
    addr = base.offset + off
    # Only owned negative offsets inside the current frame are admitted.
    # Owner entry SP is conventionally 16-byte aligned. For EE LQ/SQ the
    # address is aligned down by hardware; refuse unaligned symbolic accesses.
    if addr % width or not (sp.offset <= addr and addr + width <= 0):
        return None
    return addr


def mem_step(s: State, ins: Op) -> State:
    rt, rs, off, width = ins.a, ins.b, ins.c, ins.width
    at = local_access(s, s.regs[rs], off, width)
    if ins.kind == "store":
        if at is None:
            # Non-frame or unproven-address store might alias tracked memory.
            return withslots(s, ())
        slots = tuple(x for x in s.slots if x[0] + x[1] <= at or at + width <= x[0])
        v = s.regs[rt]
        if width < 4:
            v = UNK
        if width < 8 and v.tag in ("caller_return", "stack"):
            v = UNK
        return withslots(s, tuple(sorted((*slots, (at, width, v)))))
    # Only exact interval loads are transparent. In particular no guessing
    # low-byte/overlapping or adjacent loads from a wider stored value.
    v = UNK
    if at is not None and width >= 4:
        for start, size, stored in s.slots:
            if start == at and size == width:
                v = copy_value(stored, width < 8)
                break
    return setreg(s, rt, v)


def data_step(s: State, ins: Op) -> State:
    k, a, b, c = ins.kind, ins.a, ins.b, ins.c
    if k == "nop":
        return s
    if k in ("load", "store"):
        return mem_step(s, ins)
    if k == "constant":
        return setreg(s, a, OTHER)
    if k == "copy32":
        return setreg(s, a, copy_value(s.regs[b], True))
    if k in ("or", "add32", "add64"):
        left, right = s.regs[b], s.regs[c]
        if left == ZERO:
            v = copy_value(right, k == "add32")
        elif right == ZERO:
            v = copy_value(left, k == "add32")
        else:
            v = transformed(left, right)
        return setreg(s, a, v)
    if k in ("addi32", "addi64"):
        v = s.regs[b]
        # The target's stack addresses are 32-bit guest offsets; both addiu
        # and daddiu are used for bounded normal-frame adjustments. Refuse
        # arbitrary SP reconstruction or offsets outside the explicit bound.
        if v.tag == "stack":
            offset = v.offset + c
            if not -MAX_FRAME <= offset <= 0:
                raise Unsupported()
            v = stack(offset)
        elif c == 0:
            v = copy_value(v, k == "addi32")
        else:
            v = transformed(v)
        return setreg(s, a, v)
    if k == "ori":
        v = s.regs[b]
        return setreg(s, a, v if c == 0 else transformed(v))
    raise Unsupported()  # control transfer in delay slot, etc.


def analyze(words: tuple[int, ...], base: int, target: int,
            other_calls: frozenset[int] = frozenset()) -> str:
    """Conservative categorical proof over all admitted normal return paths.

    The owner interval is fixed, forward control transfers only. Unknown branch
    conditions are overapproximated (both paths); negative is emitted only if
    every reachable abstract normal exit is definitely non-forwarding. Mixed
    exits, unsupported paths and absence of an exit fail closed.
    """
    if (not 1 <= len(words) <= MAX_WORDS or base % 4 or target % 4
            or not 0 <= base < 0x80000000
            or base + 4 * len(words) > 0x80000000
            or not 0 <= target < 0x80000000
            or any(x % 4 or not 0 <= x < 0x80000000 for x in other_calls)):
        return UNKNOWN
    if base <= target < base + 4 * len(words):
        return UNKNOWN
    exits: set[str] = set()
    todo = [(base, initial())]
    seen: set[tuple[int, State]] = set()

    def instruction(pc: int) -> Op:
        if pc % 4 or not base <= pc < base + 4 * len(words):
            raise Unsupported()
        return decode(words[(pc-base)//4], pc)

    def queue(pc: int, state: State, origin: int) -> None:
        # This bounded checker does not attempt loop invariants.
        if pc <= origin:
            raise Unsupported()
        todo.append((pc, state))

    def delay(pc: int, s: State) -> State:
        return data_step(s, instruction(pc + 4))

    def normal_return(s: State) -> bool:
        return s.regs[31] == RA and s.regs[29] == stack(0)

    try:
        while todo:
            pc, s = todo.pop()
            key = (pc, s)
            if key in seen:
                continue
            seen.add(key)
            if len(seen) > MAX_STATES:
                raise Unsupported()
            ins = instruction(pc)
            if ins.kind == "return":
                # JR samples its target before the delay instruction.
                if not normal_return(s):
                    # SP may be restored in the return delay slot, but the
                    # branch target itself must already be the caller RA.
                    if s.regs[31] != RA:
                        raise Unsupported()
                end = delay(pc, s)
                if end.regs[29] != stack(0):
                    raise Unsupported()
                v = end.regs[2]
                if v == RESULT:
                    exits.add(FORWARDS)
                elif v in (OTHER, ZERO):
                    exits.add(DOES_NOT_FORWARD)
                else:
                    raise Unsupported()
            elif ins.kind == "jump":
                end = delay(pc, s)
                if ins.a == target:
                    if not normal_return(end):
                        raise Unsupported()
                    exits.add(FORWARDS)  # direct tail transfer to designated owner
                else:
                    queue(ins.a, end, pc)
            elif ins.kind == "call":
                if ins.a != target and ins.a not in other_calls:
                    raise Unsupported()
                if base <= ins.a < base + 4*len(words):
                    raise Unsupported()
                # JAL writes its link before the delay slot. A delay slot
                # touching RA might change the callee's return destination;
                # only admit the normal generated link at the call edge.
                link_state = setreg(s, 31, Value("call_link", pc + 8))
                end = delay(pc, link_state)
                if end.regs[31] != Value("call_link", pc + 8):
                    raise Unsupported()
                queue(pc + 8, after_call(end, ins.a == target), pc)
            elif ins.kind in ("beq", "bne"):
                same = ins.a == ins.b or (s.regs[ins.a] == ZERO and s.regs[ins.b] == ZERO)
                end = delay(pc, s)
                if not same or ins.kind == "beq":
                    queue(ins.c, end, pc)
                if not same or ins.kind == "bne":
                    queue(pc + 8, end, pc)
            else:
                queue(pc + 4, data_step(s, ins), pc)
    except Unsupported:
        return UNKNOWN
    if exits == {FORWARDS}:
        return FORWARDS
    if exits == {DOES_NOT_FORWARD}:
        return DOES_NOT_FORWARD
    return UNKNOWN


def run_protected() -> list[str]:
    """Use pinned helper read-only; produce no auxiliary output or artifacts."""
    unknown = [UNKNOWN] * len(OWNERS)
    path = os.environ.get("P4_RETAIL_ELF")
    if not path or len(sys.argv) != 1:
        return unknown
    try:
        # RetailElf raises SystemExit with details on input failure. Silence
        # all imported helper output and never stringify caught exceptions.
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            from verify import FUNCTION_WINDOWS, TARGET, RetailElf
            target_data = Path(TARGET).read_bytes()
            windows_data = Path(FUNCTION_WINDOWS).read_bytes()
            if hashlib.sha256(target_data).hexdigest() != TARGET_SHA256:
                return unknown
            if hashlib.sha256(windows_data).hexdigest() != WINDOWS_SHA256:
                return unknown
            target = json.loads(target_data)
            catalog = json.loads(windows_data)
            if target.get("elf", {}).get("sha1") != RETAIL_SHA1 or catalog.get("sha1") != RETAIL_SHA1:
                return unknown
            if catalog.get("program") != "SLUS_217.82":
                return unknown
            retail = RetailElf(path, target, RETAIL_SHA1)
            results = []
            for _, addr, size, callee, helpers in OWNERS:
                if catalog["windows"].get(f"{addr:08x}") != size:
                    return unknown
                raw = retail.bytes_at(addr, size)
                if len(raw) != size or size % 4:
                    return unknown
                words = struct.unpack(f"<{size//4}I", raw)
                results.append(analyze(words, addr, callee, helpers))
            return results
    except (Exception, SystemExit, KeyboardInterrupt):
        return unknown


def main() -> None:
    results = run_protected()
    if len(results) != len(OWNERS):
        results = [UNKNOWN] * len(OWNERS)
    for (name, *_), result in zip(OWNERS, results):
        print(name, result if result in (FORWARDS, DOES_NOT_FORWARD, UNKNOWN) else UNKNOWN)


if __name__ == "__main__":
    main()
