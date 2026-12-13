#!/usr/bin/env python3
"""Report same-name, different-address claims in marked first-party C.

The verifier's markers and origin classifier define the scope. Local or
conditional definitions can make a repeated spelling legitimate, so this is
an advisory report, not a build failure or an automatic rename plan.
"""
from __future__ import annotations

from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path

import verify


@dataclass(frozen=True, order=True)
class Claim:
    name: str
    address: int
    file: str
    line: int


def collect(root: Path) -> list[Claim]:
    claims = []
    for path in sorted((root / "src").rglob("*.c")):
        if verify.is_generated(path):
            continue
        file = path.relative_to(root).as_posix()
        for marker in verify.scan_markers(path):
            address = marker["addr"]
            if (marker["name"] and not marker.get("asm") and not marker["stub"]
                    and not marker["nonmatching"]
                    and verify.code_origin(file, address) == "main"):
                claims.append(Claim(marker["name"], address, file, marker["line"]))
    return claims


def collisions(claims: list[Claim]) -> dict[str, list[Claim]]:
    by_name = defaultdict(list)
    for claim in sorted(claims):
        by_name[claim.name].append(claim)
    return {name: group for name, group in by_name.items()
            if len({claim.address for claim in group}) > 1}


def main() -> int:
    claims = collect(verify.REPO)
    duplicates = collisions(claims)
    print(f"{len(claims)} first-party C claims; {len(duplicates)} names at multiple addresses")
    for name, group in duplicates.items():
        print(f"{name}:")
        for claim in group:
            print(f"  0x{claim.address:08X}  {claim.file}:{claim.line}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
