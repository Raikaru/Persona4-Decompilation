import contextlib
from collections import Counter
from copy import deepcopy
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_linked_addresses as audit
from progress import ProgressError


# Genuine canonical address spellings, deliberately synthetic reports.
A, B, C = 0x001DB580, 0x001DB5B0, 0x00266690
WINDOWS = {A: 16, B: 16, C: 16}
HASHES = "1" * 40, "2" * 40
OWNERS = {
    A: ("btlCond_MYNOMAL", "src/Battle/btlAICommand.c"),
    B: ("btlAICommandNomalCheckNoGate", "src/Battle/btlAICommand.c"),
    C: ("func_00266690", "src/cldDayChange.c"),
}


def reports(placed=(A, B), *, owners=None, statuses=None):
    owners = owners if owners is not None else OWNERS
    funcs = [
        {"address": f"{a:08x}", "name": owners[a][0], "file": owners[a][1], "origin": "main"}
        for a in placed
    ]
    results = [
        {"addr": f"{a:08x}", "name": name, "file": file,
         "status": (statuses or {}).get(a, "MATCH")}
        for a, (name, file) in owners.items()
    ]
    return {
        "schema_version": 1, "build_succeeded": True, "image_sha1": HASHES[0],
        "retail_sha1": HASHES[1], "function_total": len(WINDOWS),
        "linked_tu_count": len({r["file"] for r in funcs}),
        "linked_function_count": len(funcs), "linked_functions": funcs,
    }, {"results": results, "summary": dict(Counter(r["status"] for r in results))}


def evidence(*args, **kwargs):
    return audit.collect(*reports(*args, **kwargs), WINDOWS, HASHES)


class AddressEvidenceTests(unittest.TestCase):
    def test_same_count_swap_hides_a_c_placement_loss_even_with_all_matches(self):
        base, head = evidence((A, B)), evidence((B, C))
        self.assertEqual(set(base.matched), set(head.matched))
        self.assertEqual(len(base.placed), len(head.placed))
        self.assertEqual(len(base.backed), len(head.backed))
        self.assertEqual(base.backed.keys() - head.backed.keys(), {A})
        self.assertEqual(head.backed.keys() - base.backed.keys(), {C})

    def test_owner_move_and_rename_preserve_the_address_across_runs(self):
        moved = {**OWNERS, B: ("newStableName", "src/Battle/btlAICommandMoved.c")}
        base, head = evidence(), evidence(owners=moved)
        self.assertNotEqual(base.backed[B], head.backed[B])
        self.assertEqual(base.backed.keys(), head.backed.keys())
        self.assertEqual(base.matched.keys(), head.matched.keys())

    def test_mixed_object_asm_can_remain_physically_linked_without_c_credit(self):
        base, head = evidence(), evidence(statuses={A: "ASM"})
        self.assertEqual(base.placed.keys(), head.placed.keys())
        self.assertEqual(base.matched.keys() - head.matched.keys(), {A})
        self.assertEqual(base.backed.keys() - head.backed.keys(), {A})
        self.assertIn(B, head.backed)  # Other matching C in this mixed TU remains C-backed.

    def test_black_box_sdk_placement_does_not_validate_matching_c_elsewhere(self):
        link, verify = reports((A, C))
        link["linked_functions"][1].update(
            file="build/obj/sony_sdk/example_00266690.o", origin="sony_sdk")
        head = audit.collect(link, verify, WINDOWS, HASHES)
        self.assertIn(C, head.placed)
        self.assertIn(C, head.matched)
        self.assertNotIn(C, head.backed)

    def test_normalizes_verifier_paths_and_canonical_address_format(self):
        link, verify = reports()
        verify["results"][0]["file"] = r"src\Battle\btlAICommand.c"
        verify["results"][0]["addr"] = A
        head = audit.collect(link, verify, WINDOWS, HASHES)
        self.assertEqual(head.backed[A].owner, OWNERS[A][1])

    def test_rejects_inconsistently_paired_linkage(self):
        link, verify = reports()
        for key, value in (("file", "src/somewhere_else.c"), ("name", "differentName")):
            changed = deepcopy(verify)
            changed["results"][0][key] = value
            with self.subTest(key=key), self.assertRaisesRegex(ProgressError, "disagree at 0x001DB580"):
                audit.collect(link, changed, WINDOWS, HASHES)
        link, verify = reports(statuses={A: "NONMATCHING"})
        with self.assertRaisesRegex(ProgressError, "expected the same C source"):
            audit.collect(link, verify, WINDOWS, HASHES)

    def test_rejects_missing_duplicate_invalid_and_failed_verifier_rows(self):
        link, verify = reports()
        for results, why in (
            (verify["results"][:-1], "full verifier report required"),
            (verify["results"] + verify["results"][:1], "duplicate verifier address"),
            ([{**verify["results"][0], "addr": "00266691"}, *verify["results"][1:]],
             "noncanonical verifier address"),
            ([{**verify["results"][0], "status": "COMPILE_ERROR"}, *verify["results"][1:]],
             "unsuccessful verifier status"),
            ([{**verify["results"][0], "file": "../outside.c"}, *verify["results"][1:]],
             "invalid repository-relative owner"),
        ):
            with self.subTest(why=why), self.assertRaisesRegex(ProgressError, why):
                audit.collect(link, {**verify, "results": results}, WINDOWS, HASHES)
        with self.assertRaisesRegex(ProgressError, "summary does not agree"):
            audit.collect(link, {**verify, "summary": {"MATCH": 2}}, WINDOWS, HASHES)

    def test_link_schema_metadata_counts_and_hashes_are_validated(self):
        link, verify = reports()
        for field, value, why in (
            ("schema_version", True, "schema_version must be an integer"),
            ("build_succeeded", False, "build_succeeded is not true"),
            ("image_sha1", "3" * 40, "image_sha1 does not match"),
            ("retail_sha1", "3" * 40, "retail_sha1 does not match"),
            ("function_total", len(WINDOWS) - 1, "does not match function metadata"),
            ("linked_tu_count", True, "linked_tu_count must be an integer"),
            ("linked_function_count", 1, "does not agree with linked_functions"),
            ("linked_functions", link["linked_functions"][:1] * 2, "duplicate linked address"),
        ):
            with self.subTest(field=field), self.assertRaisesRegex(ProgressError, why):
                audit.collect({**link, field: value}, verify, WINDOWS, HASHES)


class CommandTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.write("tools/slus21782_functions.json", {
            "windows": {f"{a:08x}": size for a, size in WINDOWS.items()},
        })
        self.write("config/target.json", {"image": {"sha1": HASHES[0]}, "elf": {"sha1": HASHES[1]}})
        self.write_pair("base", (A, B))
        self.write_pair("head", (B, C))

    def write(self, path, payload):
        output = self.root / path
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(json.dumps(payload), encoding="utf-8")

    def write_pair(self, directory, placed):
        link, verify = reports(placed)
        self.write(directory + "/linked_report.json", link)
        self.write(directory + "/verify_report.json", verify)

    def run_cli(self, head="head"):
        out, err = io.StringIO(), io.StringIO()
        args = [str(self.root / "base"), str(self.root / head)]
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            rc = audit.main(args, root=self.root)
        return rc, out.getvalue(), err.getvalue()

    def test_same_count_delta_reports_addresses_without_setting_a_gate(self):
        rc, out, err = self.run_cli()
        self.assertEqual((rc, err), (0, ""))
        self.assertIn("current CI not certified", out)
        self.assertIn("Physical placement (includes ASM/SDK): 2 -> 2 (1 lost, 1 added)", out)
        self.assertIn("Verifier MATCH: 3 -> 3 (0 lost, 0 added)", out)
        backed = out.split("Matching C placed from its verifying owner")[1]
        self.assertIn("2 -> 2 (1 lost, 1 added)", backed)
        self.assertIn("lost 0x001DB580", backed)
        self.assertIn("added 0x00266690", backed)

    def test_aggregate_artifact_is_not_a_substitute_for_raw_reports(self):
        self.write("aggregate/report.json", {"measures": {"complete_units": 2}})
        rc, out, err = self.run_cli("aggregate")
        self.assertEqual((rc, out), (2, ""))
        self.assertIn("head: raw linked report is missing", err)
        self.assertIn("Current CI is not certified", err)


if __name__ == "__main__":
    unittest.main()
