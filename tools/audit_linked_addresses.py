#!/usr/bin/env python3
"""Compare function identities from two supplied successful P4 build/verify runs.

Usage: python tools/audit_linked_addresses.py BASE_REPORT_DIR HEAD_REPORT_DIR

Each directory must contain the raw linked_report.json (build.py
--progress-report) and full verify_report.json (verify.py --json) from the
same successful run, using this checkout's canonical US P4 target/window map.
The raw reports lack commit/run identifiers: this comparison does not prove
that the files came from the same run or certify current CI. A published
decomp.dev report, progress badge, or aggregate count cannot substitute.

A raw linked record can be extracted assembly, even inside a mixed C object.
Only a same-address, same-source MATCH counts as matching C placed into the
image. Across runs only the address is the identity, so an owner move is not
itself a loss. This is report-only; differences do not fail the command.
"""
from __future__ import annotations

import argparse
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
import re
import sys

import progress


SUCCESSFUL_STATUSES = {"MATCH", "ASM", "STUB", "NONMATCHING"}
LINK_ORIGINS = {"main", "third_party", "sony_sdk", "unclassified"}
SHA1 = re.compile(r"[0-9a-f]{40}")


@dataclass(frozen=True)
class Entry:
    name: str
    owner: str
    status: str = ""


@dataclass(frozen=True)
class Evidence:
    placed: dict[int, Entry]
    matched: dict[int, Entry]
    backed: dict[int, Entry]


def owner_path(value, *, black_box=False):
    if not isinstance(value, str):
        raise progress.ProgressError("every owner must be a repository-relative path")
    path = value.replace("\\", "/")
    parts = path.split("/")
    if (any(component in ("", ".", "..") for component in parts)
            or any(c in path for c in ":\0\r\n\t")):
        raise progress.ProgressError("invalid repository-relative owner path")
    if parts[0] == "src" and len(parts) > 1 and path.endswith(".c"):
        return path
    if (black_box and parts[0] == "build" and len(parts) > 3
            and parts[-2] == "sony_sdk" and path.endswith(".o")):
        return path
    raise progress.ProgressError("expected a src/*.c or recognized Sony SDK object owner")


def entry(row, *, status="", black_box=False):
    name = row.get("name")
    if not isinstance(name, str) or not name.strip() or any(c in name for c in "\0\r\n\t"):
        raise progress.ProgressError("every result needs a nonempty name")
    return Entry(name, owner_path(row.get("file"), black_box=black_box), status)


def expected_hashes(target):
    values = target["image"]["sha1"], target["elf"]["sha1"]
    if any(not isinstance(value, str) or not SHA1.fullmatch(value) for value in values):
        raise progress.ProgressError("target metadata needs two canonical SHA-1 strings")
    return values


def collect(linked, verifier, windows, hashes):
    linked = progress.validate_linked_report(linked, windows)
    for field in ("schema_version", "function_total", "linked_tu_count", "linked_function_count"):
        if type(linked[field]) is not int:
            raise progress.ProgressError(f"linked report {field} must be an integer")
    for field, expected in zip(("image_sha1", "retail_sha1"), hashes):
        if linked[field] != expected:
            raise progress.ProgressError(f"linked report {field} does not match the configured target")

    verification = {}
    for result in progress.report_results(verifier):
        addr = progress.canonical_address(result["addr"])
        if addr not in windows:
            raise progress.ProgressError(f"noncanonical verifier address 0x{addr:08X}")
        if addr in verification:
            raise progress.ProgressError(f"duplicate verifier address 0x{addr:08X}")
        status = result["status"]
        if status not in SUCCESSFUL_STATUSES:
            raise progress.ProgressError(f"unsuccessful verifier status {status} at 0x{addr:08X}")
        verification[addr] = entry(result, status=status)
    if missing := windows.keys() - verification.keys():
        raise progress.ProgressError(
            f"full verifier report required: missing {len(missing)} canonical address(es), "
            f"starting at 0x{min(missing):08X}")
    declared = verifier.get("summary")
    actual = Counter(result.status for result in verification.values())
    if (not isinstance(declared, dict) or any(type(n) is not int for n in declared.values())
            or declared != actual):
        raise progress.ProgressError("verifier summary does not agree with result statuses")

    placed, backed = {}, {}
    for row in linked["linked_functions"]:
        addr = progress.canonical_linked_address(row["address"])
        origin = row.get("origin")
        if not isinstance(origin, str) or origin not in LINK_ORIGINS:
            raise progress.ProgressError(f"unsupported linked origin at 0x{addr:08X}")
        placed[addr] = found = entry(row, black_box=origin == "sony_sdk")
        if not found.owner.startswith("src/"):
            continue  # Black-box SDK placement never proves a C input.
        observed = verification[addr]
        if (found.owner != observed.owner or found.name != observed.name
                or observed.status not in {"MATCH", "ASM"}):
            raise progress.ProgressError(
                f"link and verifier disagree at 0x{addr:08X}: "
                "expected the same C source owner and symbol with MATCH or ASM; "
                "use full reports from the same successful run")
        if observed.status == "MATCH":
            backed[addr] = observed
    if not placed:
        raise progress.ProgressError("linked report does not list any function placements")
    matched = {a: r for a, r in verification.items() if r.status == "MATCH"}
    return Evidence(placed, matched, backed)


def load_pair(directory: Path, windows, hashes):
    links = progress.load_json(directory / "linked_report.json", "raw linked report")
    verify = progress.load_json(directory / "verify_report.json", "raw verifier report")
    return collect(links, verify, windows, hashes)


def print_delta(label, before, after):
    lost, gained = before.keys() - after.keys(), after.keys() - before.keys()
    print(f"{label}: {len(before)} -> {len(after)} ({len(lost)} lost, {len(gained)} added)")
    for action, addresses, rows in (("lost", lost, before), ("added", gained, after)):
        for addr in sorted(addresses):
            row = rows[addr]
            print(f"  {action} 0x{addr:08X} {row.name} ({row.owner})")


def main(argv=None, *, root=progress.REPO):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("base", type=Path, help="directory for the earlier raw report pair")
    parser.add_argument("head", type=Path, help="directory for the candidate raw report pair")
    args = parser.parse_args(argv)
    try:
        windows = progress.load_windows(root / "tools" / "slus21782_functions.json")
        hashes = expected_hashes(progress.load_json(root / "config" / "target.json", "P4 target"))
        suites = []
        for label, directory in (("base", args.base), ("head", args.head)):
            try:
                suites.append(load_pair(directory, windows, hashes))
            except (OSError, ValueError) as exc:
                raise progress.ProgressError(f"{label}: {exc}") from exc
        base, head = suites
    except (OSError, ValueError, KeyError, TypeError) as exc:
        print(f"audit_linked_addresses: {exc}", file=sys.stderr)
        print("Supply both raw reports from each successful run. Current CI is not certified.",
              file=sys.stderr)
        return 2

    print("P4 address comparison (supplied reports only; current CI not certified)")
    print("Both link reports record the configured retail and image hashes.")
    print_delta("Physical placement (includes ASM/SDK)", base.placed, head.placed)
    print_delta("Verifier MATCH", base.matched, head.matched)
    print_delta("Matching C placed from its verifying owner", base.backed, head.backed)
    return 0


if __name__ == "__main__":
    sys.exit(main())
