#!/usr/bin/env python3
"""Historical fishing probe classification; no target or object bytes leave this process."""
import json
import struct
import sys
import tempfile
from pathlib import Path

import verify


def fishing_stack_layout_diagnostic(body: bytes, relocations: list[dict], retail: bytes) -> dict:
    """One historical probe; report only categorical comparisons, never instruction values."""
    offsets = (0, 328, 420, 512, 604, 720, 816)
    if len(body) != 828 or len(retail) != 832 or any(retail[len(body):]):
        return {"available": False}
    if verify.compare(body, relocations, retail) != (len(offsets), list(offsets)):
        return {"available": False}
    mask = verify.mask_bytes(len(body), relocations)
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


def diagnose(scoped_report: Path) -> dict:
    # Refuse to compile unless the preceding ordinary verifier reproduced this
    # exact historical probe. The separate compile uses the same verifier helper.
    rows = json.loads(scoped_report.read_text())["results"]
    selected = [row for row in rows if row.get("name") == "cmmScriptSpawnHandle"
                and row.get("addr") == "0024bb00" and row.get("file") == "src/cmmScript.c"]
    if len(selected) != 1:
        return {"available": False}
    row = selected[0]
    if (row.get("status"), row.get("object_size"), row.get("window"),
            row.get("normalized_diff"), row.get("first_diffs")) != (
                "MISMATCH", 828, 832, 7, [0, 328, 420, 512, 604, 720, 816]):
        return {"available": False}
    cpath = verify.REPO / "src/cmmScript.c"
    markers = [m for m in verify.scan_markers(cpath)
               if m["addr"] == 0x24BB00 and m["name"] == "cmmScriptSpawnHandle"]
    if len(markers) != 1 or markers[0].get("asm") or markers[0]["stub"] or markers[0]["nonmatching"]:
        return {"available": False}
    cfg, target, windows = (verify.load_config(), verify._read_json(verify.TARGET),
                            verify._read_json(verify.FUNCTION_WINDOWS))
    if windows.get("program") != "SLUS_217.82" or windows.get("sha1") != target["elf"]["sha1"]:
        return {"available": False}
    retail = verify.RetailElf(cfg["retail_elf"], target, windows["sha1"])
    with tempfile.TemporaryDirectory(prefix="p4-fishing-stack-") as directory:
        obj, _ = verify.compile_object(cpath, cfg, Path(directory))
        if obj is None:
            return {"available": False}
        body, relocations = obj.function("cmmScriptSpawnHandle")
        return fishing_stack_layout_diagnostic(body, relocations, retail.bytes_at(0x24BB00, 832))


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit(2)
    try:
        result = diagnose(Path(sys.argv[1]))
    except (OSError, ValueError, KeyError, TypeError, SystemExit):
        result = {"available": False}
    print(json.dumps(result))
