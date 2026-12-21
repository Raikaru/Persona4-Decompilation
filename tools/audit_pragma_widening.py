#!/usr/bin/env python3
"""Report balanced local pragma scopes that newly cover unchanged P4 C.

Usage: python tools/audit_pragma_widening.py BASE HEAD

Reads both Git commits, ignoring working files. Only an unambiguous pair of
flat push/pop frames with the same ordered, explicit on/off settings and an
unchanged C definition inside both can be compared. A finding is a newly
covered, byte-for-byte unchanged C definition for which that frame supplies
a previously absent or different local setting. Existing unit settings and
intentional, measured brackets are not prohibited. This is a source review
report, not a check of CodeWarrior options or retail object equivalence.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from copy import copy
from dataclasses import dataclass, field
import json
from pathlib import Path
import re
import sys

from audit_name_provenance import Blob, GitObjects, sdk_addresses
from decomp_lint import Source, iter_functions
from pragma_scope_audit import CONDITIONAL, DEFAULTS, MARK, PRAGMA, _branch_activity
import verify


# The extra knobs are explicit on/off spellings in checked-in Battle/Effect
# scopes. This set is a lexical allowlist, not a table of compiler defaults.
ON_OFF = (set(DEFAULTS) - {"optimization_level"}) | {
    "opt_dead_assignments", "opt_lifetimes", "opt_rebuildconditionals",
}
INCLUDE = re.compile(r'^\s*#\s*include\b(.*)$')
INCLUDE_LITERAL = re.compile(r'(?:"([^"]+)"|<([^>]+)>)')
UNMODELED_PP = re.compile(
    r"^\s*#\s*(?:(?:elifdef|elifndef|include_next)\b|"
    r"(?:define|undef)\s+NON_MATCHING\b)")
MAYBE_PRAGMA = re.compile(r"\b(?:_Pragma|__pragma)\s*\(")


@dataclass
class Frame:
    start: int
    end: int = 0
    flat: bool = True
    settings: list[tuple[str, str]] = field(default_factory=list)
    members: set[int] = field(default_factory=set)


@dataclass
class Site:
    address: int
    name: str
    line: int
    definition: bytes
    frame: int | None = None
    settings: dict[str, tuple[str, int | None]] = field(default_factory=dict)


@dataclass(frozen=True)
class Finding:
    path: str
    address: int
    name: str
    line: int
    before: tuple[int, int]
    after: tuple[int, int]
    anchors: tuple[int, ...]
    changes: tuple[tuple[str, str | None, str], ...]


class Unmodeled(Exception):
    """The whole file is outside this deliberately narrow lexical model."""


def source_path(path: str) -> bool:
    return (path.startswith("src/") and path.endswith(".c")
            and not path.startswith("src/generated/")
            and not verify.is_generated(Path(path)) and not verify.is_third_party(path))


def active_source(blob: Blob):
    source = Source(Path(blob.path), blob.data)
    activity = list(_branch_activity(source))
    conditionals = []
    for i, (line, active) in enumerate(zip(source.code, activity)):
        def unsupported(reason):
            raise Unmodeled(f"line {i + 1}: {reason}")

        if directive := CONDITIONAL.match(line):
            kind = directive[1]
            if kind in ("if", "ifdef", "ifndef"):
                conditionals.append(False)
            elif not conditionals or (kind in ("else", "elif") and conditionals[-1]):
                unsupported("malformed conditional")
            elif kind == "else":
                conditionals[-1] = True
            elif kind == "endif":
                conditionals.pop()
        if active is False:
            continue
        if active is None or UNMODELED_PP.match(line):
            unsupported("unknown preprocessor state")
        if match := INCLUDE.match(source.text[i]):
            literal = INCLUDE_LITERAL.fullmatch(match[1].strip())
            if literal is None or (literal[1] or literal[2]).endswith(".c"):
                unsupported("macro or C-file include")
        if MAYBE_PRAGMA.search(line):
            unsupported("pragma operator")
    if conditionals:
        raise Unmodeled("unterminated conditional")

    visible = copy(source)
    for name in ("code", "line_comments"):
        setattr(visible, name, [line if active is True else ""
                               for line, active in zip(getattr(source, name), activity)])
    return source, visible


def c_sites(blob: Blob, source: Source, visible: Source, spans, addresses):
    # Read genuine markers only. Keep other real markers as ownership boundaries
    # even when they denote assembly, a stub or a nonmatching body.
    marker_lines = [i for i, line in enumerate(visible.line_comments) if MARK.match(line)]
    counts = Counter(int(MARK.match(visible.line_comments[i])[1], 16) for i in marker_lines)
    marker_text = "\n".join(line if not MARK.match(line) or visible.line_comments[i] else ""
                            for i, line in enumerate(source.lines))
    claims = {m["line"] - 1: m for m in verify.scan_markers(
        Blob(blob.path, marker_text.encode("utf-8")))}
    raw_lines = blob.data.split(b"\n")
    openings = [start for start, _ in spans]
    sites = {}
    for i, mark in enumerate(marker_lines):
        claim = claims.get(mark)
        if not claim:
            continue
        addr, name = claim["addr"], claim["name"]
        if (counts[addr] != 1 or addr not in addresses or not name
                or claim.get("asm") or claim.get("stub") or claim.get("nonmatching")
                or "M2C_CANDIDATE" in visible.line_comments[mark].split()):
            continue
        slot = bisect_right(openings, mark)
        if slot >= len(spans):
            continue
        start, end = spans[slot]
        limit = marker_lines[i + 1] if i + 1 < len(marker_lines) else len(visible.code)
        if end >= limit:
            continue
        prefix = visible.code[mark + 1:start + 1]
        if "\n".join(prefix).partition("{")[0].count("\n") != start - mark - 1:
            continue
        first = next((line for line in range(mark + 1, start + 1)
                      if visible.code[line].strip() and
                      not visible.code[line].lstrip().startswith("#")), None)
        if first is None or any(line.lstrip().startswith("#") for line in source.code[first:end + 1]):
            continue
        if any(raw.rstrip(b"\r").endswith(b"\\") for raw in raw_lines[first:end + 1]):
            continue  # logical lines may cover additional physical lines
        signature = " ".join(visible.code[first:start + 1]).partition("{")[0].strip()
        simple = r"[A-Za-z_][\w\s*]*?(?<!\w)" + re.escape(name) + r"\s*\([^;={}]*\)"
        if not re.fullmatch(simple, signature):
            continue
        sites[first] = Site(addr, name, first + 1, b"\n".join(raw_lines[first:end + 1]))
    return sites


def snapshot(blob: Blob, addresses: set[int]):
    source, visible = active_source(blob)
    spans = list(iter_functions(visible))
    starts = [start for start, _ in spans]
    sites = c_sites(blob, source, visible, spans, addresses)
    frames, stack, state = {}, [], {}
    for i, line in enumerate(visible.code):
        if pragma := PRAGMA.match(line):
            name, arg = pragma[1], pragma[2].strip()
            preceding = bisect_right(starts, i) - 1
            if preceding >= 0 and i <= spans[preceding][1]:
                raise Unmodeled(f"line {i + 1}: pragma within a brace span")
            if name == "push" and not arg:
                frames[i] = Frame(i + 1, flat=not stack)
                if stack:
                    frames[stack[-1][0]].flat = False
                stack.append((i, state.copy()))
            elif name == "pop" and not arg:
                if not stack:
                    raise Unmodeled(f"line {i + 1}: unmatched pragma pop")
                opening, state = stack.pop()
                frames[opening].end = i + 1
            elif name in ON_OFF and arg in {"on", "off"}:
                frame = stack[-1][0] if stack else None
                state[name] = (arg, frame)
                if frame is not None:
                    frames[frame].settings.append((name, arg))
            else:
                raise Unmodeled(f"line {i + 1}: unmodeled pragma {name} {arg}".rstrip())
        if i in sites:
            site = sites[i]
            site.settings = state.copy()
            if stack:
                site.frame = stack[-1][0]
                frames[site.frame].members.add(site.address)
    if stack:
        raise Unmodeled("unclosed pragma push")
    return {s.address: s for s in sites.values()}, {
        key: frame for key, frame in frames.items() if frame.flat and frame.settings
    }


def compare_file(before: Blob, after: Blob, addresses: set[int]):
    old, old_frames = snapshot(before, addresses)
    new, new_frames = snapshot(after, addresses)
    unchanged = {a for a in old.keys() & new.keys() if old[a].definition == new[a].definition}
    candidates, inverse = defaultdict(list), Counter()
    for left, past in old_frames.items():
        for right, now in new_frames.items():
            if past.settings == now.settings and (anchors := past.members & now.members & unchanged):
                candidates[left].append((right, tuple(sorted(anchors))))
                inverse[right] += 1

    for left, matches in candidates.items():
        if len(matches) != 1 or inverse[matches[0][0]] != 1:
            continue
        right, anchors = matches[0]
        past, now = old_frames[left], new_frames[right]
        for address in sorted((now.members - past.members) & unchanged):
            prev, curr = old[address], new[address]
            changes = []
            for knob, (value, owner) in sorted(curr.settings.items()):
                previous = prev.settings.get(knob, (None, None))[0]
                if owner == right and previous != value:
                    changes.append((knob, previous, value))
            if changes:
                yield Finding(after.path, address, curr.name, curr.line,
                              (past.start, past.end), (now.start, now.end),
                              anchors, tuple(changes))


def eligible(git, tree):
    fn = "tools/slus21782_functions.json"
    windows = json.loads(git.blob(tree, fn).read_text())["windows"]
    return {int(addr, 16) for addr in windows
            if not verify.is_vendor_address(addr)} - sdk_addresses(git, tree)


def unique_owners(git, revision, tree, addresses):
    if not addresses:
        return set()
    spellings = "|".join(f"{address:08x}" for address in sorted(addresses))
    pattern = rf"^[[:space:]]*//[[:space:]]*FUN_({spellings})([^[:xdigit:]]|$)"
    matches = git.git("grep", "-z", "-l", "-i", "-E", "-e", pattern, revision, "--", "src")
    counts = Counter()
    for match in matches.split(b"\x00"):
        if not match:
            continue
        path = match.split(b":", 1)[1].decode("utf-8", errors="surrogateescape")
        if path in tree and source_path(path):
            counts.update(d.address for d in git.definitions(tree, path) if d.address in addresses)
    return {address for address, count in counts.items() if count == 1}


def compare(git, base, head):
    old, new = git.tree(base), git.tree(head)
    addresses = eligible(git, old) & eligible(git, new)
    results, skipped = [], {}
    for path in sorted(old.keys() & new.keys()):
        if not source_path(path) or old[path] == new[path]:
            continue
        before, after = git.blob(old, path), git.blob(new, path)
        if not all(re.search(rb"(?m)^\s*#\s*pragma\s+push\b", b.data) for b in (before, after)):
            continue
        try:
            results.extend(compare_file(before, after, addresses))
        except Unmodeled as exc:
            skipped[path] = str(exc)
    involved = {a for row in results for a in (row.address, *row.anchors)}
    unique = (unique_owners(git, base, old, involved)
              & unique_owners(git, head, new, involved))
    return ([row for row in results if row.address in unique and unique.intersection(row.anchors)],
            skipped)


def main(argv=None, *, root=verify.REPO):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("base", help="earlier Git revision")
    parser.add_argument("head", help="candidate Git revision")
    args = parser.parse_args(argv)
    try:
        git = GitObjects(root)
        base, head = git.resolve(args.base), git.resolve(args.head)
        results, skipped = compare(git, base, head)
    except (OSError, RuntimeError, KeyError, ValueError) as exc:
        print(f"audit_pragma_widening: {exc}", file=sys.stderr)
        return 2

    print(f"P4 local pragma scope widening: {base} -> {head}")
    print(f"{len(results)} unchanged C definition(s) newly covered; {len(skipped)} unit(s) not modeled")
    for row in sorted(results, key=lambda r: (r.path, r.line, r.address)):
        settings = ", ".join(f"{k} {old or '<not written>'} -> {new}" for k, old, new in row.changes)
        print(f"  {row.path}:{row.line} 0x{row.address:08X} {row.name}: {settings} "
              f"(push/pop {row.before[0]}..{row.before[1]} -> {row.after[0]}..{row.after[1]})")
    for path, reason in sorted(skipped.items()):
        print(f"  skipped {path}: {reason}")
    if results:
        print("Review the widened brackets or measure the listed definitions with the pinned compiler.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
