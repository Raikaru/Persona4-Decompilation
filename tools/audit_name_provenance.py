#!/usr/bin/env python3
"""Compare recorded P4 function-name evidence for two exact Git revisions.

Only new or changed descriptive spellings at canonical FUN addresses are
considered. A function moving to another source file without a rename is not a
change here. Unchanged legacy aliases, ordinary body edits, and ASM fallbacks
are not audited. Neither a recorded name nor an absent record establishes
whether a name is correct.

    python tools/audit_name_provenance.py BASE HEAD
    python tools/audit_name_provenance.py --check BASE HEAD

The second form fails on missing or different curated records for unambiguous
source names. Unresolved ownership/branch cases are reported but do not fail.
The check reads Git blobs, not working files, and does not modify the checkout.
"""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from copy import copy
from dataclasses import dataclass
import json
from pathlib import Path
import re
import subprocess
import sys

from decomp_lint import MARKER_RE, Source, iter_functions
from pragma_scope_audit import _branch_activity
from reconcile_function_boundaries import (
    NAME_LINE, PLACEHOLDER, load_names, parse_int,
)
import verify


@dataclass(frozen=True, order=True)
class Blob:
    """Minimal text-source interface for the verifier and registry parser."""

    path: str
    data: bytes

    @property
    def name(self) -> str:
        return Path(self.path).name

    def read_text(self, encoding="utf-8", errors="strict") -> str:
        return self.data.decode(encoding, errors)


class GitObjects:
    def __init__(self, root: Path):
        self.root = root
        self.blobs: dict[str, bytes] = {}
        self.parsed: dict[str, tuple[Definition, ...]] = {}

    def git(self, *args: str) -> bytes:
        result = subprocess.run(["git", "-C", str(self.root), *args],
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False)
        if result.returncode:
            raise RuntimeError(result.stderr.decode(errors="replace").strip()
                               or f"git {args[0]} exited {result.returncode}")
        return result.stdout

    def resolve(self, ref: str) -> str:
        return self.git("rev-parse", "--verify", "--end-of-options",
                        f"{ref}^{{commit}}").decode("ascii").strip()

    def tree(self, revision: str) -> dict[str, str]:
        tree = {}
        for entry in self.git("ls-tree", "-r", "-z", revision, "--", "src", "config",
                              "tools/slus21782_functions.json").split(b"\0"):
            if not entry:
                continue
            meta, path = entry.split(b"\t", 1)
            mode, kind, oid = meta.split()
            if kind == b"blob" and mode in (b"100644", b"100755"):
                tree[path.decode("utf-8", errors="surrogateescape")] = oid.decode("ascii")
        return tree

    def blob(self, tree: dict[str, str], path: str) -> Blob:
        oid = tree[path]
        if oid not in self.blobs:
            self.blobs[oid] = self.git("cat-file", "blob", oid)
        return Blob(path, self.blobs[oid])

    def definitions(self, tree: dict[str, str], path: str) -> tuple[Definition, ...]:
        oid = tree[path]
        if oid not in self.parsed:
            self.parsed[oid] = source_definitions(self.blob(tree, path))
        return self.parsed[oid]


@dataclass(frozen=True)
class Definition:
    address: int
    name: str
    line: int
    certain: bool


@dataclass(frozen=True)
class Owner:
    path: str
    definition: Definition


@dataclass(frozen=True)
class Evidence:
    name: str
    path: str
    line: int


@dataclass(frozen=True)
class Snapshot:
    revision: str
    owners: dict[int, list[Owner]]
    evidence: dict[int, Evidence]


@dataclass(frozen=True)
class Result:
    address: int
    kind: str
    before: tuple[Owner, ...]
    after: tuple[Owner, ...]
    evidence: Evidence | None


def source_definitions(blob: Blob) -> tuple[Definition, ...]:
    if b"FUN_" not in blob.data:
        return ()
    source = Source(Path(blob.path), blob.data)
    # Keep literal lines/line numbers for the verifier, but don't let a marker
    # quoted in a block comment claim a function.
    marker_text = "\n".join(
        line if not MARKER_RE.match(line) or MARKER_RE.match(source.line_comments[i]) else ""
        for i, line in enumerate(source.lines)
    )
    markers = [marker for marker in verify.scan_markers(
        Blob(blob.path, marker_text.encode("utf-8")))
        if MARKER_RE.match(source.line_comments[marker["line"] - 1])]
    activity = list(_branch_activity(source))
    visible = copy(source)
    visible.code = [line if active is not False else ""
                    for line, active in zip(source.code, activity)]
    bodies = list(iter_functions(visible))
    starts = [start for start, _ in bodies]
    definitions = []
    for i, marker in enumerate(markers):
        address, name, line = marker["addr"], marker["name"], marker["line"]
        marker_activity = activity[line - 1]
        marker_text = source.line_comments[line - 1]
        if (not name or marker.get("stub") or marker.get("asm") or marker.get("nonmatching")
                or "M2C_CANDIDATE" in marker_text.split() or marker_activity is False):
            continue
        slot = bisect_right(starts, line - 1)
        certain = False
        if slot < len(bodies):
            start, end = bodies[slot]
            limit = markers[i + 1]["line"] - 1 if i + 1 < len(markers) else len(source.code)
            signature = "\n".join(visible.code[line:start + 1]).partition("{")[0]
            certain = (end < limit and line + signature.count("\n") == start
                       and marker_activity is True and activity[start] is True
                       and re.search(r"\b" + re.escape(name) + r"\s*\(", signature) is not None)
        definitions.append(Definition(address, name, line, certain))
    return tuple(definitions)


def sdk_addresses(git: GitObjects, tree: dict[str, str]) -> set[int]:
    path = "config/sdk_symbol_provenance.txt"
    if path not in tree:        # historical revisions predate this registry
        return set()
    addresses = set()
    for i, line in enumerate(git.blob(tree, path).read_text().splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        match = verify.SDK_RECORD_RE.fullmatch(line)
        if not match or int(match["size"]) <= 0 or int(match["address"], 16) in addresses:
            raise ValueError(f"{path}:{i}: invalid or duplicate SDK provenance")
        addresses.add(int(match["address"], 16))
    return addresses


def snapshot(git: GitObjects, revision: str) -> Snapshot:
    tree = git.tree(revision)
    windows = json.loads(git.blob(tree, "tools/slus21782_functions.json").read_text())["windows"]
    canonical = {int(address, 16) for address in windows}
    entry = parse_int(json.loads(git.blob(tree, "config/target.json").read_text())["elf"]["entry"])
    records = [git.blob(tree, path) for path in tree
               if Path(path).parent == Path("config")
               and Path(path).match("symbol_names*.txt")]
    curated = load_names(records, canonical, entry=entry)
    evidence = {}
    for record in records:
        for i, line in enumerate(record.read_text().splitlines(), 1):
            if match := NAME_LINE.match(line):
                address = int(match["addr"], 16)
                if curated.get(address) == match["name"]:
                    evidence[address] = Evidence(match["name"], record.path, i)
    sdk = sdk_addresses(git, tree)
    owners = defaultdict(list)
    for path in sorted(tree):
        if not path.startswith("src/") or not path.endswith(".c"):
            continue
        # Early exact refs carry committed m2c working material here; it is
        # not a second build owner even though present in the Git tree.
        if path.startswith("src/generated/"):
            continue
        if verify.is_generated(Path(path)) or verify.is_third_party(path):
            continue
        for claim in git.definitions(tree, path):
            if (claim.address in canonical and claim.address not in sdk
                    and not verify.is_vendor_address(claim.address)):
                owners[claim.address].append(Owner(path, claim))
    return Snapshot(revision, dict(owners), evidence)


def delta(base: Snapshot, head: Snapshot) -> list[Result]:
    def identity(owners):
        # Do not erase duplicate owners at an address, but ignore source
        # location so a moved translation unit alone is not a rename.
        return Counter((o.definition.name, o.definition.certain) for o in owners)

    results = []
    for address, owners in sorted(head.owners.items()):
        before, after = tuple(base.owners.get(address, ())), tuple(owners)
        if identity(before) == identity(after):
            continue
        if all(PLACEHOLDER.fullmatch(o.definition.name) for o in after):
            continue
        evidence = head.evidence.get(address)
        if (len(before) > 1 or len(after) > 1
                or any(not owner.definition.certain for owner in (*before, *after))):
            kind = "unresolved"
        elif evidence is None:
            kind = "missing-curated-evidence"
        elif evidence.name != after[0].definition.name:
            kind = "different-curated-name"
        else:
            kind = "evidenced"
        results.append(Result(address, kind, before, after, evidence))
    return results


def main(argv=None, *, root=verify.REPO):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("base", help="base Git revision (required)")
    parser.add_argument("head", help="head Git revision (required)")
    parser.add_argument("--check", action="store_true",
                        help="fail on unambiguous new or changed names without exact curated evidence")
    args = parser.parse_args(argv)
    try:
        git = GitObjects(root)
        base, head = git.resolve(args.base), git.resolve(args.head)
        old = snapshot(git, base)
        results = delta(old, old if head == base else snapshot(git, head))
    except (OSError, ValueError, KeyError, RuntimeError) as exc:
        print(f"audit_name_provenance: {exc}", file=sys.stderr)
        return 2

    print(f"P4 function name evidence: {base} -> {head}")
    counts = Counter(result.kind for result in results)
    for result in results:
        before = ", ".join(o.definition.name for o in result.before) or "<no C claim>"
        after = ", ".join(f"{o.definition.name} ({o.path}:{o.definition.line})"
                          for o in result.after)
        print(f"  0x{result.address:08X} {result.kind}: {before} -> {after}")
        if record := result.evidence:
            print(f"    curated {record.name} ({record.path}:{record.line})")
    print(f"{len(results)} new/changed named C claims: "
          f"{counts['evidenced']} evidenced, {counts['missing-curated-evidence']} missing, "
          f"{counts['different-curated-name']} differing, {counts['unresolved']} unresolved")
    return int(args.check and bool(counts["missing-curated-evidence"]
                                   or counts["different-curated-name"]))


if __name__ == "__main__":
    raise SystemExit(main())
