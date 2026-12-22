#!/usr/bin/env python3
"""Find narrowly evidenced layout review sites in first-party marked C.

This is a narrow review aid, not a correctness test. Packed records and
runtime buffers can require byte arithmetic. Neither a finding nor the
absence of findings proves that a function should be rewritten.

--layout-casts selects a separate advisory for redundant typed layout
views. By default only literal-offset dereferences are reviewed.

--callback-casts reviews explicit casts to locally defined marked callback
functions by prototype class. It does not infer indirect dispatch.

--gate-self-cast-macros instead checks a narrower rule across first-party C
and headers: a function-like macro must not hide casts on a call to its own
function name. This public check needs neither the compiler nor the retail ELF.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter
from pathlib import Path
import re
import sys

from decomp_lint import (Source, gather, is_third_party, iter_functions,
                         _param_classes, _signatures, _type_class, _describe)
import verify

# One named base and a nonzero literal, with an optional byte-pointer
# cast. The type of the base is not inferred. Not a general C parser.
OFFSET = re.compile(
    r"\*\s*(?P<wrapped>\(\s*)?\(\s*(?:\w+\s+)*\w+\s*\*+\s*\)\s*\("
    r"\s*(?:\(\s*(?:const\s+)?(?:u8|s8|(?:un)?signed\s+char|char)\s*\*\s*\))?"
    r"\s*&?\s*[A-Za-z_]\w*\s*[+-]\s*(?P<offset>0[xX][\da-fA-F]+|\d+)\s*\)(?(wrapped)\s*\))"
)


# Start with one P4 witness: the tagged RenderWare line payload. Require its
# definition in the same source, not merely a familiar parameter name or cast.
RW_LINE_FIELDS = r"RwV3d\s+start\s*;\s*RwV3d\s+end\s*;"
RW_INTERSECTION = re.compile(
    r"\bstruct\s+RpIntersection\s*\{\s*union\s*\{"
    r"(?P<payload>(?:[^{}]|\{[^{}]*\})*)\}\s*t\s*;\s*s32\s+type\s*;\s*\}\s*;"
)
RW_LINE_VIEW = (
    r"\btypedef\s+struct\s+FldFrameLine\s*\{\s*(?:%s)\s*\}\s*FldFrameLine\s*;"
)
RW_LINE_ALIAS = re.compile(
    r"\s*const\s+RwV3d\s*\*\s*(?P<alias>[A-Za-z_]\w*)\s*=\s*"
    r"(?P<cast>\(\s*const\s+RwV3d\s*\*\s*\)\s*(?P<query>[A-Za-z_]\w*))\s*;"
)


def _has_rw_line_member(code):
    query = RW_INTERSECTION.search(code)
    if not query or "#" in query[0]:
        return False
    if re.search(r"\bstruct\s*\{\s*" + RW_LINE_FIELDS + r"\s*\}\s*line\s*;",
                 query["payload"]):
        return True
    return (re.search(r"\bFldFrameLine\s+line\s*;", query["payload"]) is not None
            and re.search(RW_LINE_VIEW % RW_LINE_FIELDS, code[:query.start()]) is not None)


def _layout_cast(source, start, end, marker):
    # Require the alias to be the first statement and consumed exactly once
    # by a matching whole-line snapshot. Do not report vector math, scalar
    # loads, copies using the sphereBits member, or standalone pointer casts.
    header = "\n".join(source.code[marker["line"]:start + 1]).partition("{")[0]
    body = "\n".join(source.code[start:end + 1]).partition("{")[2]
    alias = RW_LINE_ALIAS.match(body)
    if not alias or not re.search(
        r"[(,]\s*(?:const\s+)?(?:struct\s+)?RpIntersection\s*\*\s*"
        + re.escape(alias["query"]) + r"\s*[,)]", header
    ):
        return None
    local = re.escape(alias["alias"])
    tail = body[alias.end():]
    if len(re.findall(r"\b" + local + r"\b", tail)) != 1:
        return None
    snapshot = re.search(
        r"(?m)^\s*(?P<target>[A-Za-z_]\w*)\s*=\s*\*\s*"
        r"\(\s*const\s+FldFrameLine\s*\*\s*\)\s*" + local + r"\s*;",
        tail,
    )
    if not snapshot:
        return None
    prefix = tail[:snapshot.start()]
    view = re.search(RW_LINE_VIEW % (RW_LINE_FIELDS + r"|RwV3d\s+point\s*\[\s*2\s*\]\s*;"),
                     prefix)
    if not view:
        return None
    # Do not associate a typedef or copy across a nested or conditional scope.
    declarations = prefix[:view.start()] + prefix[view.end():]
    if re.search(r"[{}#]", declarations) or not re.search(
            r"\bFldFrameLine\s+" + re.escape(snapshot["target"]) + r"\s*;",
            prefix[view.end():]):
        return None
    line = start + 1 + body.count("\n", 0, alias.start("cast"))
    cast = " ".join(alias["cast"].split())
    return line, f"{cast} and whole-line copy; review &{alias['query']}->t.line"


# Narrow callback-contract review: explicit C function pointer casts whose
# target has one marked definition in the same translation unit. No typedef
# expansion, aliases, callback field resolution or ABI inference.
CALLBACK_CAST = re.compile(
    r"\(\s*(?P<ret>[A-Za-z_]\w*(?:[ \t]+\w+)*\s*\**)"
    r"\s*\(\s*\*\s*\)\s*\((?P<args>[^(){};#]*)\)"
    r"\s*\)\s*&?\s*(?P<target>[A-Za-z_]\w*)\b\s*(?=[,;)])"
)


def _known_contract(ret, params):
    return (ret not in ("agg", "?") and params is not None
            and not set(params) & {"agg", "?", "..."})


def _marked_bodies(source, relative, markers):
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
        yield marker, start, end


def callback_cast_findings(source, relative, markers):
    """Review differing explicit prototype classes; unknown types abstain."""
    bodies = list(_marked_bodies(source, relative, markers))
    definitions = {}
    # Count all definitions, including unmarked/non-matching duplicates;
    # never choose between ambiguous local definitions.
    for line, name, ret, params, definition in _signatures(source, {}):
        if not definition:
            continue
        owners = [m for m, start, end in bodies
                  if m["name"] == name and m["line"] <= line <= start]
        definitions.setdefault(name, []).append(
            (ret, params, owners[0] if len(owners) == 1 else None))
    for marker, start, end in bodies:
        callers = definitions.get(marker["name"], [])
        if len(callers) != 1 or callers[0][2] != marker:
            continue
        # Drop directives and keep brace-delimited statements within one body.
        lines = source.code[start:end + 1]
        if any(re.match(r"\s*#\s*(?:if|else|elif|endif|define|undef)", l) for l in lines):
            continue
        text = "\n".join(" " * len(l) if l.lstrip().startswith("#") else l for l in lines)
        for cast in CALLBACK_CAST.finditer(text):
            target = cast["target"]
            refs = definitions.get(target, [])
            if len(refs) != 1:
                continue
            ret, params, owner = refs[0]
            cast_ret = _type_class(cast["ret"], {})
            cast_params = _param_classes(cast["args"], {})
            if (owner is None or not _known_contract(ret, params)
                    or not _known_contract(cast_ret, cast_params)
                    or (ret, params) == (cast_ret, cast_params)):
                continue
            line = start + 1 + text.count("\n", 0, cast.start())
            yield (line, marker["addr"], marker["name"],
                   f"{target} (0x{owner['addr']:08X}): "
                   f"{_describe(ret, params)} -> {_describe(cast_ret, cast_params)}")



def findings(path: Path, relative: str, *, layout_casts: bool = False, callback_casts: bool = False):
    source = Source(path, path.read_bytes())
    if layout_casts and not _has_rw_line_member("\n".join(source.code)):
        return
    markers = verify.scan_markers(path)
    if callback_casts:
        yield from callback_cast_findings(source, relative, markers)
        return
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
        if layout_casts:
            if hit := _layout_cast(source, start, end, marker):
                line, description = hit
                yield line, marker["addr"], marker["name"], description
            continue
        for line in range(start, end + 1):
            if source.code[line].lstrip().startswith("#"):
                continue
            for site in OFFSET.finditer(source.code[line]):
                offset = site["offset"].lower()
                if int(offset, 16 if offset.startswith("0x") else 10):
                    yield line + 1, marker["addr"], marker["name"], site[0]


# The no-space form is a function-like macro; '#define Name (value)' isn't.
FUNCTION_MACRO = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\(([^()]*)\)(.*)$")
TOKEN = re.compile(r'''"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'|[A-Za-z_]\w*|->|[^\s]''')
# Unambiguous type forms only. A typedef with no pointer star could be an
# expression, so for scalar casts accept only known integer type names.
POINTER_TYPE = re.compile(
    r"(?:[A-Za-z_]\w* )+\*(?: (?:\*|const|volatile|restrict))*")
INTEGER_TYPE = re.compile(
    r"(?:(?:const|volatile) )*(?:(?:un)?signed(?: int| short| long)?"
    r"|int|short|long(?: long)?|[us](?:8|16|32|64)|u?intptr_t)")
FUNCTION_POINTER_TYPE = re.compile(
    r"(?:[A-Za-z_]\w* |\* )+\( \* \) \(.*\)")


def _groups(tokens):
    """Map opening delimiters to closing ones, and back, in a macro body."""
    close_for = {"(": ")", "[": "]", "{": "}"}
    stack, ends, starts = [], {}, {}
    for i, token in enumerate(tokens):
        if token in close_for:
            stack.append(i)
        elif token in close_for.values():
            if stack and close_for[tokens[stack[-1]]] == token:
                start = stack.pop()
                ends[start], starts[i] = i, start
            else:
                stack.clear()
    return ends, starts


def _strip_parens(tokens, ends, begin, end):
    while begin < end and tokens[begin] == "(" and ends.get(begin) == end - 1:
        begin, end = begin + 1, end - 1
    return begin, end


def _arguments(tokens, ends, left, right):
    """Yield ranges of arguments, not subexpressions in nested calls."""
    begin = i = left + 1
    while i < right:
        if i in ends:
            i = ends[i] + 1
            continue
        if tokens[i] == ",":
            yield begin, i
            begin = i + 1
        i += 1
    yield begin, right


def _cast_argument(tokens, ends, begin, end):
    begin, end = _strip_parens(tokens, ends, begin, end)
    cast_end = ends.get(begin, end)
    if begin >= end or tokens[begin] != "(" or cast_end + 1 >= end:
        return False
    ctype = " ".join(tokens[begin + 1:cast_end])
    return bool(POINTER_TYPE.fullmatch(ctype) or INTEGER_TYPE.fullmatch(ctype))


def _self_cast_kind(name, body):
    tokens = TOKEN.findall(body)
    ends, starts = _groups(tokens)
    for left, right in ends.items():
        if not left or tokens[left] != "(":
            continue
        if tokens[left - 1] == name and (left < 2 or tokens[left - 2] not in (".", "->")):
            if any(_cast_argument(tokens, ends, a, b)
                   for a, b in _arguments(tokens, ends, left, right)):
                return "casts arguments to itself"
        # ((Ret (*)(Args))Name)(args): the cast replaces the prototype of
        # the shadowed function. A different call target is out of scope.
        if tokens[left - 1] != ")" or left - 1 not in starts:
            continue
        a, b = _strip_parens(tokens, ends, starts[left - 1], left)
        if a < b and tokens[a] == "*":
            a, b = _strip_parens(tokens, ends, a + 1, b)
        if a == b or tokens[a] != "(" or ends.get(a, b) >= b:
            continue
        cast_end = ends[a]
        target_a, target_b = _strip_parens(tokens, ends, cast_end + 1, b)
        if target_a < target_b and tokens[target_a] == "&":
            target_a, target_b = _strip_parens(tokens, ends, target_a + 1, target_b)
        ctype = " ".join(tokens[a + 1:cast_end])
        if tokens[target_a:target_b] == [name] and FUNCTION_POINTER_TYPE.fullmatch(ctype):
            return "calls itself through a function-pointer cast"
    return None


def self_cast_macros(source):
    """Yield (physical definition line, name, reason) for one C/header file."""
    for number, line in enumerate(source.text, start=1):
        match = FUNCTION_MACRO.match(line)
        if not match:
            continue
        name, parameters, body = match.groups()
        if name not in re.findall(r"[A-Za-z_]\w*", parameters):
            if reason := _self_cast_kind(name, body):
                yield number, name, reason


def gate_self_cast_macros(root):
    errors = []
    files = gather([root / "src", root / "include"], [], errors)
    if errors:
        return 2
    scanned = violations = 0
    for path in files:
        if not path.is_relative_to(root):
            print(f"self-cast macro gate: source is outside the checkout: {path}", file=sys.stderr)
            return 2
        rel = path.relative_to(root).as_posix()
        if verify.is_generated(path) or is_third_party(rel):
            continue
        try:
            source = Source(path, path.read_bytes())
        except OSError as exc:
            print(f"self-cast macro gate: cannot read {rel}: {exc}", file=sys.stderr)
            return 2
        scanned += 1
        for line, name, reason in self_cast_macros(source):
            print(f"{rel}:{line}: {name}: {reason}")
            violations += 1
    if not scanned:
        print("self-cast macro gate: no first-party source files scanned", file=sys.stderr)
        return 2
    print(f"self-cast macro gate: {violations} finding(s) in {scanned} first-party files")
    return int(violations != 0)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="*", type=Path, help="specific source files")
    parser.add_argument("--summary", action="store_true", help="only print counts")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--layout-casts", action="store_true",
                      help="review known equivalent layout casts instead of literal offsets")
    mode.add_argument("--callback-casts", action="store_true",
                      help="review named same-unit callback casts with differing prototype classes")
    mode.add_argument("--gate-self-cast-macros", action="store_true",
                      help="fail on first-party self-cast macros; scan the whole tree")
    args = parser.parse_args(argv)
    root = verify.REPO
    if args.gate_self_cast_macros:
        if args.files or args.summary:
            parser.error("--gate-self-cast-macros requires a whole-tree scan")
        return gate_self_cast_macros(root)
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
        for line, address, name, expression in findings(path, relative,
                                                         layout_casts=args.layout_casts,
                                                         callback_casts=args.callback_casts):
            counts[relative] += 1
            owners.add(address)
            if not args.summary:
                print(f"{relative}:{line}  {name} (0x{address:08X}): {expression}")
    label = ("layout-cast review sites" if args.layout_casts else
             "callback-cast review sites" if args.callback_casts else "review sites")
    print(f"{sum(counts.values())} {label} in {len(owners)} marked functions "
          f"across {len(counts)} files (advisory)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
