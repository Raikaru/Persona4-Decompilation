import contextlib
import io
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_pragma_widening as audit
from audit_name_provenance import Blob, GitObjects
from decomp_lint import Source, check_pragma_balance


ROOT = Path(__file__).resolve().parents[1]
PATH = "src/fixture.c"
A, B, C = 0x001DB360, 0x001DB580, 0x001DB5B0
PUSH = "#pragma push\n#pragma opt_loop_invariants on\n"
POP = "#pragma pop\n"
NOMINAL = "#pragma opt_loop_invariants off\n"
REAL_BASE = "9563db3a7914f58aa7c60ba47dd9d1e958cfbe6a"
NARROWING = "5624fd4c9090fea34eae5898bd811969720493d5"


def definition(addr, name, value=1):
    return f"// FUN_{addr:08X}\nint {name}(void)\n{{\n    return {value};\n}}\n"


ANCHOR = definition(A, "anchor")
NEIGHBOR = definition(B, "neighbor")
OUTSIDE = definition(C, "outside")
BASE = PUSH + ANCHOR + POP + NEIGHBOR + OUTSIDE
WIDENED = PUSH + ANCHOR + NEIGHBOR + POP + OUTSIDE


def compare(before, after):
    return list(audit.compare_file(Blob(PATH, before.encode()), Blob(PATH, after.encode()), {A, B, C}))


class ScopeWideningTests(unittest.TestCase):
    def test_reports_only_unchanged_neighbor_of_same_bracket(self):
        row, = compare(BASE, WIDENED)
        self.assertEqual((row.address, row.name, row.anchors), (B, "neighbor", (A,)))
        self.assertEqual(row.changes, (("opt_loop_invariants", None, "on"),))
        self.assertEqual(compare(WIDENED, BASE), [])
        self.assertEqual(compare(BASE, BASE), [])

    def test_reports_different_prior_setting_but_not_redundant_inherited_value(self):
        row, = compare(NOMINAL + BASE, NOMINAL + WIDENED)
        self.assertEqual(row.changes, (("opt_loop_invariants", "off", "on"),))
        inherited_on = "#pragma opt_loop_invariants on\n"
        self.assertEqual(compare(inherited_on + BASE, inherited_on + WIDENED), [])

    def test_anchors_at_the_definition_even_if_marker_precedes_pop(self):
        neighbor_mark, fn = NEIGHBOR.split("\n", 1)
        base = PUSH + ANCHOR + neighbor_mark + "\n" + POP + fn + OUTSIDE
        row, = compare(base, WIDENED)
        self.assertEqual(row.address, B)
        self.assertTrue(WIDENED.splitlines()[row.line - 1].startswith("int neighbor("))

    def test_changed_signature_body_or_anchor_cannot_supply_identity(self):
        for edit in (
            WIDENED.replace("int neighbor", "long neighbor"),
            WIDENED.replace(NEIGHBOR, definition(B, "neighbor", 2)),
            WIDENED.replace(ANCHOR, definition(A, "anchor", 2)),
            WIDENED.replace("pragma opt_loop_invariants on", "pragma opt_loop_invariants off"),
        ):
            with self.subTest(edit=edit):
                self.assertEqual(compare(BASE, edit), [])
        self.assertEqual(compare(BASE.replace(NEIGHBOR, ""), WIDENED), [])

    def test_spliced_body_is_not_mistaken_for_unchanged_bytes(self):
        def splice(value):
            return f"// FUN_{B:08X}\nint neighbor(void) {{ " + "\\\n" + f"return {value}; }}\n"
        before = BASE.replace(NEIGHBOR, splice(1))
        after = WIDENED.replace(NEIGHBOR, splice(2))
        self.assertEqual(compare(before, after), [])

    def test_identical_knobs_in_independent_frames_use_unchanged_anchors(self):
        fourth = definition(0x001DB5E0, "untracked")
        before = BASE + PUSH + fourth + POP
        after = WIDENED + PUSH + fourth + POP
        row, = compare(before, after)
        self.assertEqual((row.address, row.anchors), (B, (A,)))
        before = PUSH + ANCHOR + POP + PUSH + NEIGHBOR + POP + OUTSIDE
        merged = PUSH + ANCHOR + NEIGHBOR + OUTSIDE + POP
        self.assertEqual(compare(before, merged), [])  # two old candidates for one frame

    def test_nested_frames_and_naked_settings_are_not_candidates(self):
        self.assertEqual(compare(PUSH + BASE + POP, PUSH + WIDENED + POP), [])
        self.assertEqual(compare(NOMINAL + ANCHOR + NEIGHBOR, PUSH + ANCHOR + NEIGHBOR + POP), [])

    def test_known_inactive_branch_and_comment_do_not_supply_scopes(self):
        inactive = ("#ifdef NON_MATCHING\n#pragma optimization_level 4\n#pragma pop\n"
                    '#include "inactive.c"\n#endif\n'
                    "/*\n#pragma push\n#pragma unknown on\n*/\n")
        row, = compare(inactive + BASE, inactive + WIDENED)
        self.assertEqual(row.address, B)

    def test_uncertainty_is_not_a_finding(self):
        for excerpt, why in (
            ("#if PLATFORM\n#pragma push\n#endif\n", "unknown preprocessor"),
            ("#define NON_MATCHING 1\n", "unknown preprocessor"),
            ('#include"inner.c"\n', "C-file include"),
            ("#include CPP_PATH\n", "macro"),
            ("#pragma opt_loop_invariants reset\n", "unmodeled pragma"),
            ("#pragma optimization_level 1\n", "unmodeled pragma"),
            ('_Pragma("opt_loop_invariants on")\n', "pragma operator"),
            (POP, "unmatched pragma pop"),
        ):
            with self.subTest(excerpt=excerpt), self.assertRaisesRegex(audit.Unmodeled, why):
                compare(excerpt + BASE, WIDENED)
        inside = BASE.replace("return 1;", "#pragma opt_propagation off\n    return 1;", 1)
        with self.assertRaisesRegex(audit.Unmodeled, "pragma within"):
            compare(inside, WIDENED)

    def test_missing_inactive_and_duplicate_addresses_are_silent(self):
        self.assertEqual(compare(BASE + NEIGHBOR, WIDENED + NEIGHBOR), [])
        asm = f'// FUN_{B:08X}\nINCLUDE_ASM("asm/test", func_{B:08x});\n'
        self.assertEqual(compare(BASE.replace(NEIGHBOR, asm), WIDENED.replace(NEIGHBOR, asm)), [])


class ExactGitFixtureTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory())).resolve()
        self.git("init", "--quiet")
        windows = {f"{address:08x}": 16 for address in (A, B, C)}
        self.write("tools/slus21782_functions.json", json.dumps({"windows": windows}))

    def git(self, *args):
        return subprocess.check_output(
            ["git", "-C", str(self.root), "-c", "user.name=Scope fixture",
             "-c", "user.email=scope@example.invalid", "-c", "commit.gpgsign=false", *args],
            text=True)

    def write(self, rel, content):
        path = self.root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")

    def commit(self, topic):
        self.git("add", "--all")
        self.git("commit", "-qm", topic)
        return self.git("rev-parse", "HEAD").strip()

    def report(self, base, head):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = audit.main([base, head], root=self.root)
        return code, out.getvalue(), err.getvalue()

    def test_exact_refs_ignore_dirty_source_and_report_without_failing(self):
        self.write(PATH, BASE)
        base = self.commit("balanced limited scope")
        self.write(PATH, WIDENED)
        head = self.commit("balanced broader scope")
        self.write(PATH, BASE)
        code, out, err = self.report(base, head)
        self.assertEqual((code, err), (0, ""))
        self.assertIn(f"{base} -> {head}", out)
        self.assertIn("1 unchanged C definition(s) newly covered", out)
        self.assertIn("0x001DB580 neighbor", out)
        self.assertNotIn("0x001DB5B0", out)

    def test_other_translation_unit_duplicate_is_not_unambiguous(self):
        self.write(PATH, BASE)
        self.write("src/another.c", NEIGHBOR)
        base = self.commit("duplicate claim")
        self.write(PATH, WIDENED)
        head = self.commit("widened duplicate claim")
        self.assertIn("0 unchanged C definition(s) newly covered", self.report(base, head)[1])

    def test_invalid_ref_fails_only_as_input_error(self):
        self.write(PATH, BASE)
        head = self.commit("a source fixture")
        code, _, err = self.report("not-a-revision", head)
        self.assertEqual(code, 2)
        self.assertTrue(err)


class HistoricalControls(unittest.TestCase):
    def resolved(self, revision):
        git = GitObjects(ROOT)
        try:
            return git, git.resolve(revision)
        except RuntimeError:
            self.skipTest(f"Git history does not contain {revision}")

    def test_actual_narrowing_and_reverse_replay(self):
        git, narrow = self.resolved(NARROWING)
        _, broad = self.resolved(NARROWING + "^")
        forward, _ = audit.compare(git, broad, narrow)
        reverse, _ = audit.compare(git, narrow, broad)
        self.assertEqual(forward, [])
        self.assertEqual([r.address for r in reverse], [0x0028BEF0, 0x0028C080])
        self.assertTrue(all(r.anchors == (0x0028BFB0,) for r in reverse))
        self.assertTrue(all(r.changes == (("opt_loop_invariants", "off", "on"),) for r in reverse))

    def test_current_in_memory_pop_movement_balanced_but_wider(self):
        git, rev = self.resolved(REAL_BASE)
        path = "src/Battle/btlAICommand.c"
        orig = git.blob(git.tree(rev), path)
        # Move only the pop at line 312, after the adjacent wrapper's closing
        # brace. No function declaration or body byte is changed.
        moved = orig.data.replace(b"#pragma pop\n// FUN_001DB580", b"// FUN_001DB580", 1)
        end = b"return btlAICommandNomalCheck(formation, index, 1);\n}"
        self.assertEqual(moved.count(end), 1)
        moved = moved.replace(end, end + b"\n#pragma pop", 1)
        self.assertNotEqual(orig.data, moved)
        for raw in orig.data, moved:
            self.assertEqual(list(check_pragma_balance(Source(Path(path), raw))), [])
        row, = audit.compare_file(orig, Blob(path, moved), {A, B, C})
        self.assertEqual((row.address, row.anchors), (B, (A,)))
        self.assertEqual(row.changes, (("opt_loop_invariants", None, "on"),
                                       ("opt_propagation", None, "off")))


if __name__ == "__main__":
    unittest.main()
