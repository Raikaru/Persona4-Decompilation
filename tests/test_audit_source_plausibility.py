import contextlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from audit_source_plausibility import findings, gate_self_cast_macros, main, self_cast_macros
from decomp_lint import Source


class PlausibilityAuditTests(unittest.TestCase):
    def test_reports_only_literal_byte_offsets_in_marked_first_party_c(self):
        fixtures = """// FUN_00194FF0
void live(void *record) {
    const char *s = "*(u32 *)((u8 *)record + 8)";
    // *(u32 *)((u8 *)record + 8);
    *(u32 *)((u8 *)record + 0) = 1;
    *(u32 *)((u8 *)record + offset) = 1;
    *(u32 *)((u8 *)record + 0x18) = 1;
    *((u16 *) (record + 0x20)) = 1;
}
void unmarked(void *record) { *(u32 *)((u8 *)record + 8) = 1; }
// FUN_00195010 NONMATCHING
void near(void *record) { *(u32 *)((u8 *)record + 8) = 1; }
"""
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "unit.c"
            path.write_text(fixtures, encoding="utf-8")
            self.assertEqual(list(findings(path, "src/unit.c")),
                             [(7, 0x00194FF0, "live", "*(u32 *)((u8 *)record + 0x18)"),
                              (8, 0x00194FF0, "live", "*((u16 *) (record + 0x20))")])
            self.assertEqual(list(findings(path, "src/cri/unit.c")), [])


class SelfCastMacroTests(unittest.TestCase):
    def macro_hits(self, text):
        source = Source(Path("fixture.c"), text.encode("utf-8"))
        return list(self_cast_macros(source))

    def test_direct_calls_with_cast_arguments(self):
        hits = self.macro_hits(
            "#define Normalize(o, i) Normalize((RwV3d *)(o), i)\n"
            "#define Signed(x) (Signed((s32)(x)))\n"
            "#define Const(x) Const((((const struct T * const)(x))))\n"
            '#define Literal() Literal((const char *)"name")\n'
            "#define Nested(a, b) Nested(f(a, b), (u32)(b))\n"
        )
        self.assertEqual([(line, name) for line, name, _ in hits],
                         [(1, "Normalize"), (2, "Signed"), (3, "Const"),
                          (4, "Literal"), (5, "Nested")])

    def test_function_pointer_self_casts_and_line_splicing(self):
        hits = self.macro_hits(
            "#define Thunk(...) \\\n"
            "  ((s32 (*)(void *, s32))Thunk)(__VA_ARGS__)\n"
            "#define Addr(x) (*((void *(*)(int))&Addr))(x)\n"
            "#define CastNext(x) CastNext((u32)(x))\n"
        )
        self.assertEqual(hits, [
            (1, "Thunk", "calls itself through a function-pointer cast"),
            (3, "Addr", "calls itself through a function-pointer cast"),
            (4, "CastNext", "casts arguments to itself"),
        ])

    def test_unrelated_casts_forwarding_and_macros_that_are_not_calls(self):
        self.assertEqual(self.macro_hits(
            "#define Plain(x) Plain(x)\n"
            "#define F(x) Forward((Thing *)(x))\n"
            "#define F(x) OtherF((Thing *)(x))\n"
            "#define F(x) ((s32 (*)(void *))Other)(x)\n"
            "#define F(x) (F(x), Other((Thing *)x))\n"
            "#define F(x) F(Other((Thing *)x))\n"
            "#define F(x) ((Thing *)F(x))\n"
            "#define F(x) (object.F((Thing *)x) + p->F((Thing *)x))\n"
            "#define F(F, x) F((Thing *)x)\n"
            "#define F (x) F((Thing *)(x))\n"
            "#define F(x) F((a * b) + (x))\n"
            "#define F(x) F(x) /* F((Ptr *)x) */\n"
            '#define F(x) "F((Ptr *)x)"\n'
            "/* #define F(x) F((Ptr *)x) */\n"
            "#define F(x) F(x) // \\\n"
            "#define Backslash(x) Backslash((Ptr *)x)\n"
        ), [])

    def test_whole_tree_gate_excludes_vendor_and_generated_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            for rel in ("src/cri/vendor.c", "include/rw/vendor.h",
                        "include/cri/cri/vendor.h", "include/cri/recvx-decomp-cri/vendor.h",
                        "src/.scratch.c", "src/output.match.c", "include/cri/ps2/shim.h"):
                path = root / rel
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text("#define F(x) F((s32)(x))\n", encoding="utf-8")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(gate_self_cast_macros(root), 1)
            self.assertIn("include/cri/ps2/shim.h:1: F: casts arguments to itself", out.getvalue())
            self.assertIn("1 finding(s) in 1 first-party files", out.getvalue())
            (root / "include/cri/ps2/shim.h").write_text("#define T(x) T(x)\n", encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(gate_self_cast_macros(root), 0)

    def test_missing_or_empty_tree_fails_closed(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            with contextlib.redirect_stderr(io.StringIO()) as err:
                self.assertEqual(gate_self_cast_macros(root), 2)
            self.assertIn("No such file", err.getvalue())
            (root / "src").mkdir()
            (root / "include").mkdir()
            with contextlib.redirect_stderr(io.StringIO()) as err:
                self.assertEqual(gate_self_cast_macros(root), 2)
            self.assertIn("no first-party source files scanned", err.getvalue())

    def test_unreadable_file_fails_closed(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "src").mkdir()
            (root / "include").mkdir()
            (root / "src/example.c").touch()
            with mock.patch.object(Path, "read_bytes", side_effect=PermissionError("fixture")):
                with contextlib.redirect_stderr(io.StringIO()) as err:
                    self.assertEqual(gate_self_cast_macros(root), 2)
            self.assertIn("cannot read src/example.c", err.getvalue())

    def test_scoped_gate_cli_is_rejected(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
            main(["--gate-self-cast-macros", "src/file.c"])
        self.assertEqual(stop.exception.code, 2)
