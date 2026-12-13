from __future__ import annotations

import contextlib
import importlib.util
import io
import json
import os
import tempfile
import unittest
from pathlib import Path
from unittest import mock

REPO = Path(__file__).resolve().parents[1]

SPEC = importlib.util.spec_from_file_location("p4_decomp_lint", REPO / "tools" / "decomp_lint.py")
assert SPEC is not None and SPEC.loader is not None
lint = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(lint)


def codes(findings):
    return sorted(f.code for f in findings)


def lint_text(text: str, name: str = "unit.c"):
    """Lint a crafted source string in a temp file; return the findings."""
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / name
        path.write_text(text, encoding="utf-8")
        src = lint.Source(path, path.read_bytes())
        return lint.lint_source(src)


class VolatileTests(unittest.TestCase):
    def test_fires_on_non_hardware_volatile(self) -> None:
        findings = lint_text("""// FUN_00100000
void func_00100000(void)
{
    volatile int x;
    x = 1;
}
""")
        self.assertIn("H001", codes(findings))
        self.assertEqual(next(f.severity for f in findings if f.code == "H001"), "warn")

    def test_silent_on_hardware_mmio_address(self) -> None:
        findings = lint_text("""void func_00100000(void)
{
    *(volatile u32 *)0x1F801000 = 1;
}
""")
        self.assertNotIn("H001", codes(findings))

    def test_scalar_hardware_value_does_not_establish_mmio_context(self) -> None:
        self.assertIn("H001", codes(lint_text("volatile int x = 0x10000000;\n")))

    def test_silent_on_volatile_inside_comment(self) -> None:
        findings = lint_text("""/* volatile on purpose, but this is only a comment */
void func_00100000(void) { }
""")
        self.assertNotIn("H001", codes(findings))


class PragmaAdvisoryTests(unittest.TestCase):
    def test_nonstandard_optimization_and_steering_are_advisory(self) -> None:
        for form in ("optimization_level 4", "schedule off", "opt_common_subs off",
                     "opt_loop_invariants on"):
            with self.subTest(pragma=form):
                findings = lint_text(f"#pragma {form}\nvoid f(void) {{ }}\n")
                self.assertEqual([(f.code, f.severity) for f in findings], [("H003", "warn")])

    def test_ordinary_optimization_setting_is_clean(self) -> None:
        self.assertEqual(lint_text("#pragma optimization_level 2\nvoid f(void) { }\n"), [])
    def test_annotation_does_not_cross_other_function_markers(self) -> None:
        text = ('// measured: schedule off was needed for the first function.\n'
                '// FUN_00100000\n'
                'INCLUDE_ASM("asm/nonmatchings/x", func_00100000);\n'
                '// FUN_00200010\n'
                '#pragma schedule off\n'
                'void func_00200010(void) { }\n')
        self.assertIn("H003", codes(lint_text(text)))


class DeadStoreTests(unittest.TestCase):
    def test_fires_on_assigned_never_read_local(self) -> None:
        findings = lint_text("""void func_00100000(void)
{
    int x;
    x = 5;
}
""")
        self.assertIn("H007", codes(findings))

    def test_silent_when_local_is_read_later(self) -> None:
        findings = lint_text("""void func_00100000(void)
{
    int x;
    x = 5;
    return x;
}
""")
        self.assertNotIn("H007", codes(findings))

    def test_silent_when_local_is_never_assigned(self) -> None:
        findings = lint_text("""void func_00100000(void)
{
    int x;
    return 0;
}
""")
        self.assertNotIn("H007", codes(findings))


class AsmBarrierTests(unittest.TestCase):
    """H002: an empty asm template emits nothing."""

    def test_fires_on_empty_template_with_operand(self) -> None:
        findings = lint_text("""void func_00100000(void)
{
    asm ("" : "+r"(width));
}
""")
        self.assertIn("H002", codes(findings))
        self.assertNotIn("H009", codes(findings))

    def test_pure_compiler_memory_barrier_is_legitimate(self) -> None:
        findings = lint_text('void f(void) { asm volatile ("" ::: "memory"); }\n')
        self.assertNotIn("H002", codes(findings))
        self.assertNotIn("H009", codes(findings))

    def test_memory_clobber_does_not_legitimize_operand_barrier(self) -> None:
        findings = lint_text(r'void f(void) { asm ("\n\t" : "+r"(x) :: "memory"); }')
        self.assertIn("H002", codes(findings))

    def test_silent_on_template_with_a_real_instruction(self) -> None:
        findings = lint_text("""void func_00100000(void)
{
    asm ("sync");
}
""")
        self.assertNotIn("H002", codes(findings))
        self.assertNotIn("H009", codes(findings))

    def test_silent_when_asm_only_appears_in_a_comment(self) -> None:
        findings = lint_text("""/* asm ("" : "+r"(x)) would be cheating, but this is a comment */
void func_00100000(void) { }
""")
        self.assertNotIn("H002", codes(findings))


class InlineAsmTests(unittest.TestCase):
    """H009: inline asm forcing codegen for ordinary computation."""

    def test_fires_on_fpu_arithmetic_template(self) -> None:
        # The exact k_vpad.c shape: adjacent string literals, \n\t separators.
        findings = lint_text(r"""void func_00100000(f32 a, f32 b)
{
    __asm__ volatile (
        "add.s $f2, %2, %3\n\t"
        "mtc1 $zero, $f1\n\t"
        "lw $v0, 0(%1)\n\t"
        :
        : "r"(a), "r"(b)
    );
}
""")
        self.assertIn("H009", codes(findings))
        self.assertNotIn("H002", codes(findings))

    def test_fires_on_load_shift_template(self) -> None:
        findings = lint_text(r"""void func_00100000(void)
{
    __asm__ volatile ("lw %1, 4(%2)\n\tsll %0, %3, 3"
                      : "=r"(offset), "=r"(request)
                      : "r"(work), "r"(i)
                      : "memory");
}
""")
        self.assertIn("H009", codes(findings))

    def test_fires_on_single_line_plain_asm(self) -> None:
        findings = lint_text("""void func_00100000(f32 a, f32 b)
{
    asm ("mul.s $f2, %0, %1" : : "f"(a), "f"(b));
}
""")
        self.assertIn("H009", codes(findings))

    def test_silent_on_privileged_sync_ei(self) -> None:
        findings = lint_text(r"""void func_00100000(void)
{
    __asm__ volatile (
        ".set noreorder\n"
        "sync\n"
        "ei\n"
        ".set reorder"
        :
        :
        : "memory"
    );
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_syscall_trampoline(self) -> None:
        findings = lint_text(r"""void func_00100000(void)
{
    asm volatile (
        "addiu $v1, $zero, 0x41\n"
        "syscall"
    );
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_cop2_moves(self) -> None:
        findings = lint_text(r"""void func_00100000(void)
{
    asm volatile (
        "qmtc2 $v0, $vf1\n"
        "qmfc2 $v1, $vf2"
    );
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_vu_ops(self) -> None:
        findings = lint_text(r"""void func_00100000(void)
{
    asm volatile (
        "vmul.xyzw vf2, vf10, vf11\n"
        "vopmula.xyz ACC, vf10, vf11\n"
        "vadd.xyzw vf10, vf10, vf12"
    );
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_cop2_statement_with_gpr_plumbing(self) -> None:
        # mdlEffect.c shape: addiu address setup feeding lqc2/sqc2 is part
        # of the COP2 idiom, not ordinary computation.
        findings = lint_text(r"""void func_00100000(void)
{
    asm volatile (
        "addiu $v1, $sp, 0x40\n"
        "lqc2 $vf11, 0x0($v1)\n"
        "sqc2 $vf10, 0x0($a2)"
    );
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_qmfc2_statement_with_extract_plumbing(self) -> None:
        # effMisc.c shape: pextuw/sq unwrap a qmfc2 result; the statement is
        # a VU0 extraction idiom.
        findings = lint_text(r"""void func_00100000(void)
{
    asm volatile (
        "qmfc2.ni $5, $vf0\n"
        "pextuw $4, $0, $5\n"
        "sq $4, 32(%0)"
        :
        : "r" (matrix)
        : "$4", "$5", "memory"
    );
}
""")
        self.assertNotIn("H009", codes(findings))


    def test_silent_on_whole_function_asm_body(self) -> None:
        # Privileged whole-function bodies are legitimate hardware operations.
        findings = lint_text("""// FUN_004222B0
asm u32 QueryIntrContext(void)
{
    .set noreorder
    mfc0 $v0, $12
}
""")
        self.assertNotIn("H009", codes(findings))
        self.assertNotIn("H002", codes(findings))

    def test_silent_when_asm_only_appears_in_a_comment(self) -> None:
        findings = lint_text("""/* asm ("add.s $f2, %0, %1") quoted in prose, not real */
void func_00100000(void) { }
""")
        self.assertNotIn("H009", codes(findings))


class MarkerHygieneTests(unittest.TestCase):
    def test_fires_on_malformed_address(self) -> None:
        for marker in ("// FUN_00123", "// FUN_", "// FUN_001234567", "// FUN_00123456junk"):
            with self.subTest(marker=marker):
                findings = lint_text(f"{marker}\nvoid func_00100000(void) {{ }}\n")
                self.assertIn("M001", codes(findings))

    def test_silent_on_well_formed_marker(self) -> None:
        for suffix in (" MATCH size=32", ". Describe this function."):
            with self.subTest(suffix=suffix):
                findings = lint_text(f"// FUN_00123456{suffix}\nvoid func_00123456(void) {{ }}\n")
                self.assertNotIn("M001", codes(findings))

    def test_fires_on_duplicate_address_in_one_file(self) -> None:
        findings = lint_text("""// FUN_00123456
void func_00123456(void) { }
// FUN_00123456
void func_00123457(void) { }
""")
        self.assertEqual(codes(findings), ["M001"])


class PragmaBalanceTests(unittest.TestCase):
    def test_on_off_are_settings_not_a_stack(self) -> None:
        findings = lint_text("#pragma schedule on\n#pragma schedule off\n#pragma schedule off\n")
        self.assertNotIn("P001", codes(findings))

    def test_balanced_push_pop(self) -> None:
        self.assertNotIn("P001", codes(lint_text("#pragma push\n#pragma push\n#pragma pop\n#pragma pop\n")))

    def test_unclosed_push(self) -> None:
        self.assertIn("P001", codes(lint_text("#pragma push\n")))

    def test_pop_before_push_is_not_cancelled_by_later_push(self) -> None:
        findings = lint_text("#pragma pop\n#pragma push\n")
        self.assertEqual([f.line for f in findings if f.code == "P001"], [1, 2])


class WaiverTests(unittest.TestCase):
    def test_measured_comment_above_site_suppresses(self) -> None:
        findings = lint_text("""// measured: removing this loses FUN_00123456.
#pragma schedule off
void func_00123456(void) { }
""")
        self.assertNotIn("H003", codes(findings))

    def test_lint_allow_suppresses_specific_code(self) -> None:
        findings = lint_text("""// lint: allow H003
#pragma schedule off
void func_00123456(void) { }
""")
        self.assertNotIn("H003", codes(findings))

    def test_one_waiver_covers_a_run_of_pragma_settings(self) -> None:
        findings = lint_text("""#pragma push
// measured: retail reloads the count and hoists the loop bound.
#pragma opt_propagation off
#pragma opt_lifetimes on
#pragma opt_loop_invariants on
void func_00123456(void) { }
#pragma pop
""")
        self.assertNotIn("H003", codes(findings))

    def test_a_pragma_run_waiver_stops_at_code(self) -> None:
        findings = lint_text("""// measured: retail reloads the count.
#pragma opt_propagation off
int counter;
#pragma opt_loop_invariants on
void func_00123456(void) { }
""")
        self.assertEqual([f.line for f in findings if f.code == "H003"], [4])

    def test_lint_allow_other_code_leaves_volatile_firing(self) -> None:
        findings = lint_text("""void func_00123456(void)
{
    // lint: allow H003
    volatile int x;
    x = 1;
}
""")
        self.assertIn("H001", codes(findings))

    def test_measured_above_enclosing_marker_suppresses_function_site(self) -> None:
        findings = lint_text("""// measured nd 28: volatile is load-bearing here.
// FUN_00123456
void func_00123456(void)
{
    volatile int x;
    x = 1;
}
""")
        self.assertNotIn("H001", codes(findings))

    def test_waiver_must_be_a_comment_not_code(self) -> None:
        findings = lint_text("""int measured = 0;
#pragma schedule off
void func_00123456(void) { }
""")
        self.assertIn("H003", codes(findings))

    def test_measured_comment_does_not_suppress_h002(self) -> None:
        findings = lint_text("""void func_00463740(void)
{
    // measured: removing this barrier loses FUN_00463740 (nd10).
    asm ("" : "+r"(width));
}
""")
        self.assertIn("H002", codes(findings))

    def test_lint_allow_suppresses_h009(self) -> None:
        findings = lint_text("""void func_00123456(f32 a, f32 b)
{
    // lint: allow H009 -- unsupported hardware wrapper
    asm ("add.s $f2, %0, %1" : : "f"(a), "f"(b));
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_lint_allow_other_code_leaves_h009_firing(self) -> None:
        findings = lint_text("""void func_00123456(f32 a, f32 b)
{
    // lint: allow H002
    asm ("add.s $f2, %0, %1" : : "f"(a), "f"(b));
}
""")
        self.assertIn("H009", codes(findings))

    def test_measured_above_marker_does_not_suppress_h009(self) -> None:
        findings = lint_text(r"""// measured nd 5: the lw/sll pair is load-bearing here.
// FUN_004B5800
void Vpad_RefreshSelection(void)
{
    asm ("lw %0, 4(%1)\n\tsll %2, %3, 3" : : "r"(a), "r"(b), "r"(c), "r"(d));
}
""")
        self.assertIn("H009", codes(findings))


class ThirdPartyScopeTests(unittest.TestCase):
    """Default runs are first-party-only; third-party middleware (rw/, cri/,
    sce/, C runtime) is linted only with --include-third-party and never
    drives the exit code."""

    def _write_tree(self, root: Path) -> None:
        third = root / "src" / "rw"
        third.mkdir(parents=True)
        (third / "rwcore.c").write_text(
            'void rwcore(void) { asm ("addu $v0, $a0, $a1"); }\n', encoding="utf-8")
        first = root / "src" / "Battle"
        first.mkdir(parents=True)
        (first / "btlMain.c").write_text(
            'void btlMain(void) { asm ("addu $v0, $a0, $a1"); }\n', encoding="utf-8")

    def test_default_mode_excludes_third_party_path(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            old_root = lint.ROOT
            lint.ROOT = Path(directory)
            try:
                root = Path(directory)
                self._write_tree(root)
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    self.assertEqual(lint.main([str(root / "src")]), 1)
                text = out.getvalue()
                self.assertIn("[H009]", text)
                self.assertIn("btlMain.c", text)   # first-party finding reported
                self.assertNotIn("rwcore.c", text)  # third-party finding absent
            finally:
                lint.ROOT = old_root

    def test_include_third_party_includes_it(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            old_root = lint.ROOT
            lint.ROOT = Path(directory)
            try:
                root = Path(directory)
                self._write_tree(root)
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    # First-party error is still present, so the run still fails.
                    self.assertEqual(lint.main(["--include-third-party", str(root / "src")]), 1)
                text = out.getvalue()
                self.assertIn("btlMain.c", text)
                self.assertIn("rwcore.c", text)     # now visible on request
            finally:
                lint.ROOT = old_root

    def test_exit_code_ignores_third_party_errors_in_default_mode(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            old_root = lint.ROOT
            lint.ROOT = Path(directory)
            try:
                root = Path(directory)
                third = root / "src" / "rw"
                third.mkdir(parents=True)
                (third / "rwcore.c").write_text(
                    'void rwcore(void) { asm ("addu $v0, $a0, $a1"); }\n', encoding="utf-8")
                clean = root / "src" / "game.c"
                clean.write_text("void game(void) { }\n", encoding="utf-8")
                with contextlib.redirect_stdout(io.StringIO()):
                    self.assertEqual(lint.main([str(root / "src")]), 0)
                # Even with --include-third-party the exit code stays
                # first-party-driven: middleware errors are reported, not fatal.
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    self.assertEqual(lint.main(["--include-third-party", str(root / "src")]), 0)
                self.assertIn("rwcore.c", out.getvalue())
            finally:
                lint.ROOT = old_root



class AdvisoryBaselineTests(unittest.TestCase):
    def setUp(self) -> None:
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        for folder in ("src", "include"):
            (self.root / folder).mkdir()
        self.owner = self.root / "src" / "owner.c"
        self.owner.write_text("#pragma schedule off\n", encoding="utf-8")
        self.path = self.root / "baseline.json"
        self.check = ["--advisory-baseline", str(self.path)]
        self.write = ["--write-advisory-baseline", str(self.path)]
        # Do not populate the linter's process-wide ABI caches with fixtures.
        for patch in (mock.patch.object(lint, "ROOT", self.root),
                      mock.patch.object(lint, "_global_typedefs", return_value={}),
                      mock.patch.object(lint, "_definition_index", return_value={})):
            patch.start()
            self.addCleanup(patch.stop)

    def run_gate(self, args, expected=0):
        output = io.StringIO()
        with contextlib.redirect_stdout(output), contextlib.redirect_stderr(output):
            self.assertEqual(lint.main(["--summary", *args]), expected, output.getvalue())
        return output.getvalue()

    def test_snapshot_matches_then_requires_recording_reductions(self) -> None:
        self.run_gate(self.write)
        self.assertEqual(json.loads(self.path.read_text()), {"src/owner.c": {"H003": 1}})
        self.run_gate(self.check)
        self.owner.write_text("void f(void) {}\n")
        self.assertIn("--write-advisory-baseline", self.run_gate(self.check, 1))
        self.run_gate(self.write)
        self.assertEqual(json.loads(self.path.read_text()), {})
        self.run_gate(self.check)

    def test_no_transfers_between_files_or_rules_and_no_inflation_on_write(self) -> None:
        self.run_gate(self.write)
        before = self.path.read_bytes()
        self.owner.write_text("volatile int x;\n")
        (self.root / "include" / "new.h").write_text("#pragma schedule off\n")
        for args in (self.check, self.write):
            out = self.run_gate(args, 1)
            self.assertIn("include/new.h: H003", out)
            self.assertIn("src/owner.c: H001", out)
            self.assertEqual(self.path.read_bytes(), before)

    def test_pr_cannot_raise_a_committed_budget_to_fit_the_code(self) -> None:
        base = self.root / "base.json"
        self.run_gate(["--write-advisory-baseline", str(base)])
        self.owner.write_text("#pragma schedule off\n" * 2)
        self.run_gate(self.write)
        self.run_gate(self.check)
        out = self.run_gate([*self.check, "--advisory-base", str(base)], 1)
        self.assertIn("src/owner.c: H003 advisory budget exceeded (1 -> 2)", out)
        self.owner.write_text("void f(void) {}\n")
        self.run_gate(self.write)
        self.run_gate([*self.check, "--advisory-base", str(base)])

    def test_ignores_vendored_headers_but_includes_ps2_shims(self) -> None:
        for rel in ("include/cri/cri/mwlib/adx.h", "include/cri/recvx-decomp-cri/cri/adx.h",
                    "include/cri/ps2/eekernel.h", "include/rw/core.h"):
            path = self.root / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text("#pragma schedule off\n")
        self.run_gate(self.write)
        self.assertEqual(json.loads(self.path.read_text()),
                         {"src/owner.c": {"H003": 1}, "include/cri/ps2/eekernel.h": {"H003": 1}})

    def test_failed_scan_or_integrity_error_cannot_rewrite_snapshot(self) -> None:
        self.run_gate(self.write)
        before = self.path.read_bytes()
        self.owner.write_text("// FUN_bad\nvoid f(void) {}\n")
        for args in (self.check, self.write):
            self.assertIn("M001", self.run_gate(args, 1))
        self.owner.unlink()
        self.assertIn("empty first-party scan", self.run_gate(self.write, 1))
        self.owner.write_text("void f(void) {}\n")
        (self.root / "include").rmdir()
        for args in (self.check, self.write):
            self.assertIn("include", self.run_gate(args, 1))
        self.assertEqual(self.path.read_bytes(), before)

    def test_rejects_partial_or_conflicting_inputs(self) -> None:
        self.run_gate(self.write)
        for options in (["--errors-only"], ["--select", "H003"], ["--ignore", "H003"],
                        ["--exclude", "src"], ["--include-third-party"], ["--list"],
                        [str(self.owner)], ["--json", str(self.path)]):
            with self.subTest(options=options), self.assertRaises(SystemExit) as exc:
                self.run_gate([*self.write, *options])
            self.assertEqual(exc.exception.code, 2)
        self.run_gate(self.check)

    def test_rejects_missing_or_invalid_snapshots(self) -> None:
        with self.assertRaises(SystemExit):
            self.run_gate(self.check)
        for raw in ('[]', '{"src/a.c": {}}', '{"src/../x.c": {"H001": 1}}',
                    '{"src/a.c": {"H003": true}}', '{"src/a.c": {"H003": 0}}',
                    '{"src/a.c": {"M001": 2}}', '{"src/a.c": {"H999": 1}}',
                    '{"src/a.c": {"H003": 1, "H003": 2}}'):
            self.path.write_text(raw)
            with self.subTest(raw=raw), self.assertRaises(SystemExit):
                self.run_gate(self.write)
            self.assertEqual(self.path.read_text(), raw)


class CliTests(unittest.TestCase):
    def test_exit_codes_and_errors_only(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            old_root = lint.ROOT
            lint.ROOT = Path(directory)
            try:
                root = Path(directory)
                err = root / "err.c"
                err.write_text("// FUN_bad\nvoid f(void) { }\n", encoding="utf-8")
                warn = root / "warn.c"
                warn.write_text("""void f(void)
{
    int x;
    x = 5;
}
""", encoding="utf-8")
                clean = root / "clean.c"
                clean.write_text("void f(void) { }\n", encoding="utf-8")

                # Plain mode lists everything; exit 1 iff an error remains.
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    self.assertEqual(lint.main([str(err)]), 1)
                self.assertIn("[M001]", out.getvalue())

                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    self.assertEqual(lint.main([str(warn)]), 0)   # warnings do not fail
                self.assertIn("[H007]", out.getvalue())

                with contextlib.redirect_stdout(io.StringIO()):
                    self.assertEqual(lint.main([str(clean)]), 0)

                # --errors-only hides warnings and still fails on errors.
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    self.assertEqual(lint.main(["--errors-only", str(warn)]), 0)
                self.assertNotIn("H007", out.getvalue())

                with contextlib.redirect_stdout(io.StringIO()):
                    self.assertEqual(lint.main(["--errors-only", str(err)]), 1)
            finally:
                lint.ROOT = old_root




class WholeFunctionAsmTests(unittest.TestCase):
    """H009 for MWCC's `asm void f(void) { ... }` form.

    A body of `.word` literals copied from the retail bytes matches
    byte-for-byte by construction, so nothing else in the campaign can tell it
    from a real result. Decompilers emit exactly that shape for functions they cannot
    lift.
    """

    def test_fires_on_a_word_blob_of_ordinary_instructions(self) -> None:
        findings = lint_text("""// FUN_003C54A0
asm void func_003c54a0(void)
{
    .set noreorder
    .word 0x3C020003 /* lui */
    .word 0x8C4273E8 /* lw */
    .word 0x03E00008 /* jr $ra */
    .word 0x00000000 /* nop */
}
""")
        self.assertIn("H009", codes(findings))

    def test_silent_on_a_syscall_trampoline(self) -> None:
        # No C expression exists for `syscall`, and MWCC's assembler rejects
        # the mnemonic, so the .word form is the honest representation.
        findings = lint_text("""// FUN_004213C0
asm void func_004213c0(void)
{
    .set noreorder
    .word 0x24030000 /* addiu $v1, $zero, 0 */
    .word 0x0000000C /* syscall */
    .word 0x03E00008 /* jr $ra */
    .word 0x00000000 /* nop */
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_a_cop2_blob(self) -> None:
        findings = lint_text("""// FUN_00100000
asm void func_00100000(void)
{
    .word 0x4A000000 /* COP2 */
    .word 0x03E00008
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_silent_on_ordinary_c(self) -> None:
        findings = lint_text("""// FUN_00100000
s32 func_00100000(s32 arg0)
{
    return arg0 + 1;
}
""")
        self.assertNotIn("H009", codes(findings))

    def test_fires_on_mnemonic_form_without_word_directives(self) -> None:
        findings = lint_text("""// FUN_00100000
asm void func_00100000(void)
{
    lw $v0, 0x40($a0)
    jr $ra
    nop
}
""")
        self.assertIn("H009", codes(findings))

    def test_fires_when_a_lone_privileged_op_fronts_a_bulk_transcription(self) -> None:
        # Regression: presence of any hardware op used to whitelist the whole
        # body, so a 130-word transcription of `_start` -- register clears
        # wrapped around a real syscall/ei/sync.p -- linted clean and scored
        # MATCH by construction. The exemption is proportional now.
        clears = "\n".join("    .word 0x%08X" % (0x70001428 + i * 8)
                           for i in range(130))
        findings = lint_text("""// FUN_00100008
asm void func_00100008(void)
{
    .set noat
    syscall
    sync.p
    ei
%s
}
""" % clears)
        self.assertIn("H009", codes(findings))





class NonMatchingBlockTests(unittest.TestCase):
    """`#ifdef NON_MATCHING` holds preserved reference C that never compiles.

    Skipping it must not blind the linter to the `#else` arm, which DOES build,
    or to anything after the `#endif`.
    """

    BODY = (
        "// FUN_00200010 NONMATCHING\n"
        "#ifdef NON_MATCHING\n"
        "s32 func_00200010(void)\n"
        "{\n"
        "    s32 unused;\n"
        "    unused = compute();\n"
        "    return 0;\n"
        "}\n"
        "#else\n"
        'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
        "#endif\n"
    )

    def test_dead_store_in_reference_block_is_not_reported(self) -> None:
        self.assertNotIn("H007", codes(lint_text(self.BODY)))
        active = self.BODY.replace("#ifdef NON_MATCHING", "#if 1")
        self.assertIn("H007", codes(lint_text(active)))

    def test_violation_in_the_else_arm_is_still_reported(self) -> None:
        """The #else arm is what actually compiles, so it stays linted."""
        text = self.BODY.replace(
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);',
            "#pragma optimization_level 3\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);',
        )
        self.assertIn("H003", codes(lint_text(text)))

    def test_violation_after_the_endif_is_still_reported(self) -> None:
        text = self.BODY + (
            "\n// FUN_00200020\n"
            "void func_00200020(void)\n"
            "{\n"
            '    asm ("addu $v0, $a0, $a1");\n'
            "}\n"
        )
        self.assertIn("H009", codes(lint_text(text)))

    def test_nested_ifdef_inside_the_block_does_not_leak(self) -> None:
        """A nested #if must not end the skip early at its own #endif."""
        text = (
            "// FUN_00200010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00200010(void)\n"
            "{\n"
            "#if 1\n"
            "    compute();\n"
            "#endif\n"
            "    s32 unused;\n"
            "    unused = compute();\n"
            "    return 0;\n"
            "}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
            "#endif\n"
            "\n// FUN_00200020\n"
            "void func_00200020(void)\n"
            "{\n"
            '    asm ("addu $v0, $a0, $a1");\n'
            "}\n"
        )
        found = codes(lint_text(text))
        self.assertNotIn("H007", found)
        self.assertIn("H009", found, "the function after #endif must still be linted")
        active = text.replace("#ifdef NON_MATCHING", "#if 1")
        self.assertIn("H007", codes(lint_text(active)))


class AssemblyParsingTests(unittest.TestCase):
    def forms(self, body):
        yield 'void f(void) { asm (' + json.dumps(body) + '); }\n'
        yield 'asm void f(void) {\n' + body + '\n}\n'

    def test_same_line_labels_do_not_hide_computation(self) -> None:
        for source in self.forms("entry: addu $v0, $a0, $a1"):
            with self.subTest(source=source):
                self.assertIn("H009", codes(lint_text(source)))

    def test_encoded_instructions_obey_hardware_policy_in_both_forms(self) -> None:
        for body, prohibited in (("entry: .word 0x8C420040", True),
                                 ("entry: .word 0x0000000C", False)):
            for source in self.forms(body):
                with self.subTest(source=source):
                    self.assertEqual("H009" in codes(lint_text(source)), prohibited)

    def test_hardware_plumbing_is_bounded_in_both_forms(self) -> None:
        bodies = (
            ("sync\n" + "addu $v0, $a0, $a1\n" * 16, False),
            ("sync\n" + "addu $v0, $a0, $a1\n" * 17, True),
            ("sync\n" * 3 + "addu $v0, $a0, $a1\n" * 24, False),
            ("sync\n" * 3 + "addu $v0, $a0, $a1\n" * 25, True),
        )
        for body, prohibited in bodies:
            for source in self.forms(body):
                with self.subTest(source=source):
                    self.assertEqual("H009" in codes(lint_text(source)), prohibited)

    def test_comments_between_string_fragments_are_not_template_boundaries(self) -> None:
        findings = lint_text(r'''void f(void) {
    asm (/* start */ "" /* continue */ "addu $v0, $a0, $a1");
}''')
        self.assertIn("H009", codes(findings))
        self.assertNotIn("H002", codes(findings))

    def test_commented_template_barrier_is_still_detected(self) -> None:
        self.assertIn("H002", codes(lint_text(
            'void f(void) { asm (/* template */ "" /* operands */ : "+r"(x)); }')))


    def test_unparsed_templates_are_not_silently_accepted(self) -> None:
        self.assertIn("H009", codes(lint_text("void f(void) { asm (ASM_TEMPLATE); }")))
        for source in self.forms(".word UNKNOWN_ENCODING"):
            with self.subTest(source=source):
                self.assertIn("H009", codes(lint_text(source)))


class WaiverBoundaryTests(unittest.TestCase):
    def test_measured_comment_can_waive_dead_store_advisory(self) -> None:
        findings = lint_text("void f(void) {\nint x;\n"
                             "// measured: retail retains the dead store\nx = 5;\n}\n")
        self.assertNotIn("H007", codes(findings))

    def test_integrity_waivers_require_specific_rule_and_nonempty_reason(self) -> None:
        for annotation in ("// lint: allow H009", "// lint: allow H009 --",
                           "// lint: allow H009:", "// lint: allow H002 -- justified"):
            with self.subTest(annotation=annotation):
                source = 'void f(void) {\n' + annotation + '\nasm ("addu $v0, $a0, $a1");\n}'
                self.assertIn("H009", codes(lint_text(source)))

    def test_reasoned_integrity_waiver_allows_allocation_barrier(self) -> None:
        findings = lint_text('void f(void) {\n// lint: allow H002: documented exception\n'
                             'asm ("" : "+r"(x));\n}')
        self.assertNotIn("H002", codes(findings))

    def test_string_contents_cannot_supply_waivers(self) -> None:
        findings = lint_text('void f(void) {\n'
                             'const char *s = "// lint: allow H009 -- exception";\n'
                             'asm ("addu $v0, $a0, $a1");\n}')
        self.assertIn("H009", codes(findings))
        findings = lint_text('volatile const char *label = "measured";\n')
        self.assertIn("H001", codes(findings))

    def test_waivers_do_not_cross_unmarked_function_boundaries(self) -> None:
        findings = lint_text('void first(void) {\n// measured: evidence for first\n}\n'
                             'void second(void) {\nvolatile int x;\nuse(&x);\n}\n')
        self.assertIn("H001", codes(findings))

    def test_comment_after_string_is_recognized_lexically(self) -> None:
        findings = lint_text('void f(void) {\nconst char *s = "text"; // lint: allow H009 -- exception\n'
                             'asm ("addu $v0, $a0, $a1");\n}')
        self.assertNotIn("H009", codes(findings))

    def test_marker_waiver_ends_at_assembly_fallback(self) -> None:
        findings = lint_text('// lint: allow H009 -- hardware fallback exception\n'
                             '// FUN_00100000\n'
                             'INCLUDE_ASM("asm/nonmatchings/x", func_00100000);\n'
                             'void second(void) { asm("addu $v0, $a0, $a1"); }\n')
        self.assertIn("H009", codes(findings))


class PreprocessorRegressionTests(unittest.TestCase):
    def test_elif_restores_active_analysis(self) -> None:
        findings = lint_text('#ifdef NON_MATCHING\n#pragma schedule off\n'
                             '#elif defined(OTHER_MODE)\n#pragma optimization_level 4\n'
                             '#else\n#pragma opt_common_subs off\n#endif\n')
        self.assertEqual([f.line for f in findings if f.code == "H003"], [4, 6])

    def test_nonmatching_macro_prefix_is_not_reference_code(self) -> None:
        self.assertIn("H003", codes(lint_text(
            "#ifdef NON_MATCHING_EXTRA\n#pragma schedule off\n#endif\n")))

    def test_commented_directives_do_not_change_reference_state(self) -> None:
        findings = lint_text('/*\n#ifdef NON_MATCHING\n*/\n#pragma schedule off\n')
        self.assertEqual([f.line for f in findings if f.code == "H003"], [4])

    def test_continued_comments_preserve_physical_line_numbers(self) -> None:
        findings = lint_text('// continued \\\n#pragma schedule off\n#pragma optimization_level 4\n')
        self.assertEqual([f.line for f in findings if f.code == "H003"], [3])
        findings = lint_text('// continued \\\n#ifdef NON_MATCHING\n#pragma schedule off\n')
        self.assertEqual([f.line for f in findings if f.code == "H003"], [3])

    def test_inactive_pragmas_neither_leak_nor_cancel_active_stack(self) -> None:
        findings = lint_text('#ifdef NON_MATCHING\n#pragma push\n#pragma schedule off\n#endif\n')
        self.assertEqual(findings, [])
        findings = lint_text('#pragma push\n#ifdef NON_MATCHING\n#pragma pop\n#endif\n')
        self.assertEqual([f.line for f in findings if f.code == "P001"], [1])


class ScanFailureTests(unittest.TestCase):
    def test_missing_input_remains_fatal_under_filters_and_json(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            missing = Path(directory) / "missing.c"
            report = Path(directory) / "report.json"
            for options in ([], ["--select", "H001", "--errors-only"], ["--json", str(report)]):
                with self.subTest(options=options):
                    out, err = io.StringIO(), io.StringIO()
                    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                        status = lint.main([str(missing), *options])
                    self.assertNotEqual(status, 0)
                    self.assertIn("missing.c", out.getvalue() + err.getvalue())
                    if "--json" in options:
                        self.assertTrue(json.loads(report.read_text())["scan_errors"])

    def test_unreadable_requested_file_is_visible_and_fatal(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "unreadable.c"
            path.write_text("void f(void) {}\n", encoding="utf-8")
            original = Path.read_bytes

            def read_bytes(candidate):
                if candidate.resolve() == path.resolve():
                    raise PermissionError("fixture access denied")
                return original(candidate)

            out, err = io.StringIO(), io.StringIO()
            with mock.patch.object(Path, "read_bytes", read_bytes):
                with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                    status = lint.main([str(path), "--select", "H001", "--errors-only"])
            self.assertNotEqual(status, 0)
            self.assertIn("unreadable.c", out.getvalue() + err.getvalue())

    def test_relative_paths_keep_third_party_ownership(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            path = root / "src" / "rw" / "candidate.c"
            path.parent.mkdir(parents=True)
            path.write_text("// FUN_bad\nvoid f(void) {}\n", encoding="utf-8")
            old_root, old_cwd = lint.ROOT, Path.cwd()
            lint.ROOT = root
            try:
                os.chdir(root / "src")
                for spelling in (str(path), "rw/candidate.c", "../src/rw/candidate.c"):
                    with self.subTest(path=spelling):
                        out = io.StringIO()
                        with contextlib.redirect_stdout(out):
                            self.assertEqual(lint.main([spelling]), 0)
                        self.assertNotIn("[M001]", out.getvalue())
                        out = io.StringIO()
                        with contextlib.redirect_stdout(out):
                            self.assertEqual(lint.main([spelling, "--include-third-party"]), 0)
                        self.assertIn("[M001]", out.getvalue())
            finally:
                os.chdir(old_cwd)
                lint.ROOT = old_root


class GuardTagged(unittest.TestCase):
    """M003: a guarded body whose marker lost its NONMATCHING tag.

    Nothing in the build breaks, which is why it needs a rule: the floor
    simply stops being findable by every audit that ranks unfinished work.
    """

    GUARDED = (
        "// FUN_00200010 NONMATCHING\n"
        "#ifdef NON_MATCHING\n"
        "s32 func_00200010(void)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "#else\n"
        'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
        "#endif\n"
    )

    def test_tagged_guard_is_clean(self) -> None:
        self.assertNotIn("M003", codes(lint_text(self.GUARDED)))

    def test_untagged_guard_is_reported(self) -> None:
        text = self.GUARDED.replace("// FUN_00200010 NONMATCHING",
                                    "// FUN_00200010")
        self.assertIn("M003", codes(lint_text(text)))

    def test_untagged_skip_asm_guard_is_reported(self) -> None:
        """The older `#ifdef SKIP_ASM` spelling hides a body just as well."""
        text = self.GUARDED.replace("// FUN_00200010 NONMATCHING",
                                    "// FUN_00200010").replace(
            "#ifdef NON_MATCHING", "#ifdef SKIP_ASM")
        self.assertIn("M003", codes(lint_text(text)))

    def test_promoted_function_without_a_guard_is_clean(self) -> None:
        """Dropping the guard at zero words is the goal, not a violation."""
        text = (
            "// FUN_00200010\n"
            "s32 func_00200010(void)\n"
            "{\n"
            "    return 0;\n"
            "}\n"
        )
        self.assertNotIn("M003", codes(lint_text(text)))

    def test_tag_belongs_to_the_nearest_marker_above(self) -> None:
        """A tagged neighbour must not excuse the untagged one below it."""
        text = self.GUARDED + (
            "// FUN_00200020\n"
            "#ifdef NON_MATCHING\n"
            "void func_00200020(void) {}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200020);\n'
            "#endif\n"
        )
        findings = [f for f in lint_text(text) if f.code == "M003"]
        self.assertEqual([f.line for f in findings], [10])


class CommentTerminated(unittest.TestCase):
    """C001: one missing `*/` turns a whole unit into COMPILE_ERROR silently.

    The image still hashes, because an ineligible unit falls back to retail
    bytes, so nothing else in the pipeline notices.
    """

    GUARDED = (
        "/* measured: a note. */\n"
        "// FUN_00200010 NONMATCHING\n"
        "#ifdef NON_MATCHING\n"
        "s32 func_00200010(void) { return 0; }\n"
        "#else\n"
        'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
        "#endif\n"
    )

    def test_closed_comment_is_clean(self) -> None:
        self.assertNotIn("C001", codes(lint_text(self.GUARDED)))

    def test_unterminated_comment_is_reported(self) -> None:
        text = self.GUARDED.replace("/* measured: a note. */", "/* measured: a note.")
        self.assertIn("C001", codes(lint_text(text)))

    def test_block_comments_do_not_nest(self) -> None:
        """A note containing `/*` in its prose must not be read as a second open."""
        text = self.GUARDED.replace(
            "/* measured: a note. */",
            "/* measured: the first attempt wrote /* by mistake and it closes here. */")
        self.assertNotIn("C001", codes(lint_text(text)))

    def test_consecutive_notes_are_clean(self) -> None:
        text = ("/* first note. */\n/* second note. */\n") + self.GUARDED
        self.assertNotIn("C001", codes(lint_text(text)))


class MarkerAdjacency(unittest.TestCase):
    """M004: a note between a marker and its INCLUDE_ASM breaks ownership."""

    BARE = (
        "// FUN_00200010\n"
        'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
    )

    def test_marker_followed_by_include_asm_is_clean(self) -> None:
        self.assertNotIn("M004", codes(lint_text(self.BARE)))

    def test_note_above_the_marker_is_clean(self) -> None:
        self.assertNotIn("M004", codes(lint_text("/* note */\n" + self.BARE)))

    def test_note_between_marker_and_include_asm_is_reported(self) -> None:
        text = ("// FUN_00200010\n/* note */\n"
                'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n')
        self.assertIn("M004", codes(lint_text(text)))

    def test_comment_before_a_guarded_body_is_not_reported(self) -> None:
        """A note inside the guard is normal and does not break ownership."""
        text = (
            "// FUN_00200010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "/* measured: something */\n"
            "s32 func_00200010(void) { return 0; }\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
            "#endif\n"
        )
        self.assertNotIn("M004", codes(lint_text(text)))


class GuardedSchedule(unittest.TestCase):
    """H010: retail's first-party build fills no delay slots, so the pragma
    inside a guard can only be deleting nops to shrink the count."""

    GUARDED = (
        "// FUN_00200010 NONMATCHING\n"
        "#ifdef NON_MATCHING\n"
        "{pragma}"
        "s32 func_00200010(void) {{ return 0; }}\n"
        "#else\n"
        'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
        "#endif\n"
    )

    def test_fires_inside_a_guard(self) -> None:
        text = self.GUARDED.format(pragma="#pragma schedule on\n")
        self.assertIn("H010", codes(lint_text(text)))

    def test_clean_without_the_pragma(self) -> None:
        self.assertNotIn("H010", codes(lint_text(self.GUARDED.format(pragma=""))))

    def test_file_level_pragma_is_left_alone(self) -> None:
        """Several third-party units really are built with scheduling on."""
        text = (
            "#pragma schedule on\n"
            "// FUN_00200010\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
        )
        self.assertNotIn("H010", codes(lint_text(text)))

    def test_pragma_in_the_include_asm_arm_is_left_alone(self) -> None:
        """Only the `#ifdef NON_MATCHING` arm compiles the C body."""
        text = (
            "// FUN_00200010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00200010(void) { return 0; }\n"
            "#else\n"
            "#pragma schedule on\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
            "#endif\n"
        )
        self.assertNotIn("H010", codes(lint_text(text)))

    def test_nested_conditional_does_not_end_the_guard_early(self) -> None:
        text = (
            "// FUN_00200010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "#if 1\n"
            "s32 helper(void) { return 0; }\n"
            "#endif\n"
            "#pragma schedule on\n"
            "s32 func_00200010(void) { return helper(); }\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
            "#endif\n"
        )
        self.assertIn("H010", codes(lint_text(text)))


    def test_third_party_body_is_left_alone(self) -> None:
        """The vendor middleware really was built with scheduling on: its 39
        guarded bodies sit on retail windows with 183 of 260 delay slots
        filled, against zero of 2909 in first-party code."""
        text = (
            "// FUN_003C1BD0 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "#pragma schedule on\n"
            "s32 func_003c1bd0(void) { return 0; }\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_003c1bd0);\n'
            "#endif\n"
        )
        self.assertNotIn("H010", codes(lint_text(text)))



class TagWithoutBody(unittest.TestCase):
    """M005: a ` NONMATCHING` tag over a bare INCLUDE_ASM claims work that
    does not exist, and every floor audit believes it."""

    def test_tag_with_no_guard_is_reported(self) -> None:
        text = ("// FUN_00200010 NONMATCHING\n"
                'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n')
        self.assertIn("M005", codes(lint_text(text)))

    def test_tag_with_a_guard_is_clean(self) -> None:
        text = ("// FUN_00200010 NONMATCHING\n"
                "#ifdef NON_MATCHING\n"
                "s32 func_00200010(void) { return 0; }\n"
                "#else\n"
                'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
                "#endif\n")
        self.assertNotIn("M005", codes(lint_text(text)))

    def test_untagged_bare_include_is_clean(self) -> None:
        """A function nobody has attempted is the normal state."""
        text = ("// FUN_00200010\n"
                'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n')
        self.assertNotIn("M005", codes(lint_text(text)))

    def test_the_older_skip_asm_guard_counts(self) -> None:
        text = ("// FUN_00200010 NONMATCHING\n"
                "#ifdef SKIP_ASM\n"
                "s32 func_00200010(void) { return 0; }\n"
                "#else\n"
                'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
                "#endif\n")
        self.assertNotIn("M005", codes(lint_text(text)))



class DeclarationContractTests(unittest.TestCase):
    """H011 compares declarations with the function's active definition."""

    def run_with_defs(self, text, defs):
        index = {name: [("src/def.c", 1, ret, params)] for name, (ret, params) in defs.items()}
        with mock.patch.object(lint, "_definition_index", lambda: index):
            return codes(lint_text(text))

    def test_fires_on_narrower_local_extern(self) -> None:
        text = ("void f(void) {\n"
                "    extern void func_00310a10(u8 *, u16);\n"
                "    func_00310a10(0, 1);\n"
                "}\n")
        self.assertIn("H011", self.run_with_defs(text, {"func_00310a10": ("void", ("ptr", "s32"))}))

    def test_fires_on_struct_return_against_out_pointer_definition(self) -> None:
        text = "typedef struct { f32 x, y; } FclVec2;\nextern FclVec2 func_002b2970(f32, f32);\n"
        self.assertIn("H011", self.run_with_defs(text, {"func_002b2970": ("void", ("ptr", "f32", "f32"))}))

    def test_fires_on_renamed_function(self) -> None:
        text = "extern s8 fclMiscHandleState(s32 slot);\n"
        self.assertIn("H011", self.run_with_defs(text, {"fclMiscHandleState": ("s32", ("s32",))}))

    def test_control_keywords_are_not_declarations(self) -> None:
        text = ("void f(s32 x) {\n"
                "    if (x);\n"
                "    while (x);\n"
                "}\n")
        defs = {name: ("void", ()) for name in ("if", "while")}
        self.assertNotIn("H011", self.run_with_defs(text, defs))

    def test_type_spellings_are_not_reported(self) -> None:
        text = ("typedef struct { f32 x, y; } f2;\n"
                "extern int func_00100000(char *name, float scale, f2 pos);\n")
        self.assertNotIn("H011", self.run_with_defs(text, {"func_00100000": ("s32", ("ptr", "f32", "agg"))}))

    def test_unprototyped_declaration_is_not_compared(self) -> None:
        text = "extern s32 func_00100000();\n"
        self.assertNotIn("H011", self.run_with_defs(text, {"func_00100000": ("s32", ("s16",))}))

    def test_calls_and_definitions_are_not_declarations(self) -> None:
        text = ("s32 func_00100000(s16 id) {\n"
                "    return func_00100000(id);\n"
                "}\n")
        self.assertNotIn("H011", self.run_with_defs(text, {"func_00100000": ("s32", ("s32",))}))

    def test_guarded_reference_declarations_are_ignored(self) -> None:
        text = ("// FUN_00200010 NONMATCHING\n"
                "#ifdef NON_MATCHING\n"
                "void func_00200010(void) {\n"
                "    extern void func_00310a10(u8 *, u16);\n"
                "}\n"
                "#else\n"
                'INCLUDE_ASM("asm/nonmatchings/thing", func_00200010);\n'
                "#endif\n")
        self.assertNotIn("H011", self.run_with_defs(text, {"func_00310a10": ("void", ("ptr", "s32"))}))



if __name__ == "__main__":
    unittest.main()
