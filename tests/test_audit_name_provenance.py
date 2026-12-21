import contextlib
import io
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_name_provenance as audit


SHOP = 0x002CDF80
STAT = 0x0052D9A0
PAD = 0x00453310
NEW = 0x0045F0B0
VENDOR = 0x0038F990


def definition(addr, name, value=0):
    return f"// FUN_{addr:08X}\nint {name}(void) {{ return {value}; }}\n"


def evidence(addr, name):
    return f"{name} = 0x{addr:08X}; // type:func evidence: inferred: fixture behavior\n"


class NameEvidenceDeltaTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory())).resolve()
        self.git("init", "--quiet")
        windows = {f"{x:08X}": 16 for x in (SHOP, STAT, PAD, NEW, VENDOR)}
        self.write("tools/slus21782_functions.json", json.dumps({"windows": windows}))
        self.write("config/target.json", '{"elf":{"entry":"0x00100008"}}\n')
        self.write("config/symbol_names.inferred.txt", "// test records\n")

    def git(self, *args):
        return subprocess.check_output(
            ["git", "-C", str(self.root), "-c", "user.name=Delta fixture", "-c",
             "user.email=delta@example.invalid", "-c", "commit.gpgsign=false", *args], text=True)

    def write(self, relative, text):
        file = self.root / relative
        file.parent.mkdir(parents=True, exist_ok=True)
        file.write_text(text, encoding="utf-8")
        return file

    def commit(self, title):
        self.git("add", "--all")
        self.git("commit", "-qm", title)
        return self.git("rev-parse", "HEAD").strip()

    def run_report(self, base, head, *flags):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            result = audit.main([base, head, *flags], root=self.root)
        return result, out.getvalue(), err.getvalue()

    def test_existing_shop_evidence_distinct_from_missing_and_different(self):
        self.write("src/shop.c", definition(SHOP, "fclShopDrawBuyList"))
        self.write("src/stats.c", definition(STAT, "StatAccum52Add"))
        self.write("src/pad.c", definition(PAD, "func_00453310"))
        self.write("config/symbol_names.inferred.txt",
                   evidence(SHOP, "fclShopDrawSellList") + evidence(STAT, "effMiscAddRunningStatSample"))
        base = self.commit("before descriptive migration")
        self.write("src/shop.c", definition(SHOP, "fclShopDrawSellList"))
        self.write("src/stats.c", definition(STAT, "RunningStatAdd"))
        self.write("src/pad.c", definition(PAD, "sdkPadRepeatButtonDispatch"))
        head = self.commit("rename at existing FUN addresses")

        status, out, _ = self.run_report(base, head)
        self.assertEqual(status, 0)
        self.assertIn("0x002CDF80 evidenced: fclShopDrawBuyList -> fclShopDrawSellList", out)
        self.assertIn("0x00453310 missing-curated-evidence:", out)
        self.assertIn("0x0052D9A0 different-curated-name:", out)
        self.assertIn("curated effMiscAddRunningStatSample (config/symbol_names.inferred.txt:2)", out)
        self.assertEqual(self.run_report(base, head, "--check")[0], 1)

    def test_move_and_body_edit_keep_the_same_identity_and_ignore_worktree(self):
        old = self.write("src/old.c", definition(PAD, "sdkPadRepeatButtonDispatch"))
        self.write("src/stats.c", definition(STAT, "RunningStatAdd"))
        self.write("config/symbol_names.inferred.txt", evidence(STAT, "effMiscAddRunningStatSample"))
        base = self.commit("known legacy differences")
        old.unlink()
        self.write("src/new.c", definition(PAD, "sdkPadRepeatButtonDispatch", value=1))
        self.write("src/stats.c", definition(STAT, "RunningStatAdd", value=2))
        head = self.commit("move owner and edit bodies")

        self.write("src/new.c", definition(PAD, "dirtyUnsourcedRename"))
        self.write("config/symbol_names.inferred.txt", "dirty malformed producer\n")
        status, out, err = self.run_report(base, head, "--check")
        self.assertEqual((status, err), (0, ""))
        self.assertIn(f"{base} -> {head}", out)
        self.assertIn("0 new/changed named C claims", out)
        self.assertNotIn("dirty", out)

    def test_asm_to_new_c_name_requires_record_at_same_address(self):
        self.write("src/new.c", '// FUN_0045F0B0\nINCLUDE_ASM("asm/test", func_0045f0b0);\n')
        base = self.commit("retail fallback")
        self.write("src/new.c", definition(NEW, "primQuad3D"))
        self.write("config/symbol_names.inferred.txt", evidence(NEW, "primQuad3D"))
        head = self.commit("named recovery")
        status, out, _ = self.run_report(base, head, "--check")
        self.assertEqual(status, 0)
        self.assertIn("0x0045F0B0 evidenced: <no C claim> -> primQuad3D", out)

    def test_ambiguous_owners_and_unknown_branches_are_unresolved_not_renames(self):
        self.write("src/one.c", definition(STAT, "oldStat"))
        self.write("src/two.c", definition(STAT, "oldStatAlias"))
        self.write("src/guard.c", "#ifdef PLATFORM\n" + definition(PAD, "oldPad") + "#endif\n")
        base = self.commit("ambiguous/conditional claims")
        self.write("src/two.c", definition(STAT, "changedAlias"))
        self.write("src/guard.c", "#ifdef PLATFORM\n" + definition(PAD, "newPad") + "#endif\n")
        head = self.commit("change uncertain candidates")
        status, out, _ = self.run_report(base, head, "--check")
        self.assertEqual(status, 0)
        self.assertIn("0x0052D9A0 unresolved", out)
        self.assertIn("0x00453310 unresolved", out)
        self.assertIn("2 unresolved", out)

    def test_nonmatching_vendor_generated_and_fake_markers_do_not_supply_claims(self):
        def sources(which):
            self.write("src/nonmatching.c", "// FUN_00453310 NONMATCHING\n"
                       f"#ifdef NON_MATCHING\nint {which}Variant(void) {{ return 0; }}\n"
                       '#else\nINCLUDE_ASM("asm/test", func_00453310);\n#endif\n')
            self.write("src/mixed.c", definition(VENDOR, which + "Mixed"))
            self.write("src/cri/vendor.c", definition(PAD, which + "Vendor"))
            self.write("src/.probe.c", definition(PAD, which + "Scratch"))
            self.write("src/generated/early.c", definition(PAD, which + "Generated"))
            self.write("src/m2c_source.c", definition(PAD, which + "Candidate").replace(
                "// FUN_00453310", "// FUN_00453310 M2C_CANDIDATE"))
            self.write("src/comment.c", "/*\n// FUN_00453310\n*/\n"
                       f"int {which}Unmarked(void) {{ return 0; }}\n")
        sources("old")
        base = self.commit("excluded owners")
        sources("new")
        head = self.commit("edit excluded owners")
        status, out, _ = self.run_report(base, head, "--check")
        self.assertEqual(status, 0)
        self.assertIn("0 new/changed named C claims", out)

    def test_new_sdk_provenance_and_placeholder_do_not_demand_game_evidence(self):
        self.write("src/sdk.c", definition(PAD, "oldSonyClaim"))
        self.write("src/stat.c", definition(STAT, "oldLocalName"))
        base = self.commit("unattributed code")
        self.write("src/sdk.c", definition(PAD, "sdkClaim"))
        self.write("config/sdk_symbol_provenance.txt", "sdkClaim = 0x00453310; // "
                   "archive:sony.a:sdk.o; size:16; canonical_sha256:" + "a"*64 + "\n")
        self.write("src/stat.c", definition(STAT, "func_0052d9a0"))
        head = self.commit("classify SDK and withdraw a local name")
        status, out, _ = self.run_report(base, head, "--check")
        self.assertEqual(status, 0)
        self.assertIn("0 new/changed named C claims", out)

    def test_invalid_revision_is_not_a_pass(self):
        head = self.commit("repo state")
        status, _, error = self.run_report("no-such-ref", head)
        # An invalid revision gets the separate scan-error exit code.
        self.assertEqual(status, 2)
        self.assertTrue(error)


if __name__ == "__main__":
    unittest.main()
