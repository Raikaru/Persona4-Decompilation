from __future__ import annotations

import importlib.util
import json
import tempfile
import unittest
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from unittest.mock import patch

REPO = Path(__file__).resolve().parents[1]
MODULE_PATH = REPO / "tools" / "apply_symbol_names.py"
SPEC = importlib.util.spec_from_file_location("p4_apply_names", MODULE_PATH)
assert SPEC is not None and SPEC.loader is not None
apply_names = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(apply_names)



def names_file(text: str) -> Path:
    """Write a curated-names file into a scratch directory and return it."""
    scratch = tempfile.TemporaryDirectory(prefix="p4names_")
    unittest.addModuleCleanup(scratch.cleanup)
    path = Path(scratch.name) / "symbol_names.test.txt"
    path.write_text(text, encoding="utf-8")
    return path


def make_root(base: Path) -> Path:
    """A minimal repo-shaped root: canonical windows + empty config/src."""
    root = base / "root"
    (root / "tools").mkdir(parents=True)
    (root / "config").mkdir()
    (root / "src").mkdir()
    (root / "config" / "target.json").write_text(
        json.dumps({"elf": {"entry": "0x00100008"}}), encoding="utf-8"
    )
    windows = {
        "001059e0": 0x60,
        "0028f960": 0x40,
        "002e2080": 0x20,
        "0043f9c8": 0x20,
    }
    (root / "tools" / "slus21782_functions.json").write_text(
        json.dumps({"windows": windows}), encoding="utf-8"
    )
    return root


def write_curated(root: Path, lines: str) -> None:
    (root / "config" / "symbol_names.txt").write_text(lines, encoding="utf-8")
    names = apply_names.load_names([root / "config" / "symbol_names.txt"], CANONICAL)
    (root / "config" / "symbol_addrs.txt").write_text(
        "".join(
            f"{names.get(address, f'func_{address:08x}')} = 0x{address:08X}; // type:func\n"
            for address in sorted(CANONICAL)
        ),
        encoding="utf-8",
    )


CANONICAL = {0x001059E0, 0x0028F960, 0x002E2080, 0x0043F9C8}


class LoadNamesTests(unittest.TestCase):
    def test_accepts_valid_curated_set(self) -> None:
        path = names_file(
            "btlLevelFromExp = 0x001059E0; // type:func  evidence: p3:Foo@0x16d280\n"
            "fclLerp = 0x0028F960; // type:func  evidence: file:mt_evtLoadSave.c\n"
        )
        self.assertEqual(
            apply_names.load_names([path], CANONICAL),
            {0x001059E0: "btlLevelFromExp", 0x0028F960: "fclLerp"},
        )

    def test_comments_and_blank_lines_ignored(self) -> None:
        path = names_file(
            "// evidence-backed Persona 4 names\n"
            "\n"
            "btlLevelFromExp = 0x001059E0; // type:func  evidence: file:g_data.c\n"
        )
        self.assertEqual(apply_names.load_names([path], CANONICAL), {0x001059E0: "btlLevelFromExp"})

    def test_rejects_malformed_line(self) -> None:
        path = names_file("btlLevelFromExp = 0x001059E0\n")  # no `; // type:func`
        with self.assertRaisesRegex(RuntimeError, "expected `name = 0xADDR"):
            apply_names.load_names([path], CANONICAL)

    def test_rejects_missing_evidence(self) -> None:
        path = names_file("btlLevelFromExp = 0x001059E0; // type:func  looks plausible\n")
        with self.assertRaisesRegex(RuntimeError, "no `evidence:` note"):
            apply_names.load_names([path], CANONICAL)

    def test_requires_a_nonempty_evidence_field(self) -> None:
        for text in ("evidence:", "evidence:   ", "nonevidence: fixture", "evidence: inferred:  "):
            with self.subTest(note=text):
                path = names_file(f"btlLevelFromExp = 0x001059E0; // type:func  {text}\n")
                with self.assertRaisesRegex(RuntimeError, "no `evidence:` note"):
                    apply_names.load_names([path], CANONICAL)

    def test_rejects_placeholder_name(self) -> None:
        for bad in ("func_001059e0", "FUN_001059E0", "aéfunc_001059e0"):
            with self.subTest(name=bad):
                path = names_file(
                    f"{bad} = 0x001059E0; // type:func  evidence: file:g_data.c\n"
                )
                with self.assertRaisesRegex(RuntimeError, "is a placeholder"):
                    apply_names.load_names([path], CANONICAL)

    def test_rejects_non_canonical_address(self) -> None:
        path = names_file("mystery = 0x00DEAD00; // type:func  evidence: file:g_data.c\n")
        with self.assertRaisesRegex(RuntimeError, "not a canonical boundary"):
            apply_names.load_names([path], CANONICAL)

    def test_rejects_duplicate_address(self) -> None:
        path = names_file(
            "first = 0x001059E0; // type:func  evidence: file:g_data.c\n"
            "second = 0x001059E0; // type:func  evidence: file:g_data.c\n"
        )
        with self.assertRaisesRegex(RuntimeError, "duplicate address"):
            apply_names.load_names([path], CANONICAL)

    def test_rejects_duplicate_name(self) -> None:
        path = names_file(
            "shared = 0x001059E0; // type:func  evidence: file:g_data.c\n"
            "shared = 0x0028F960; // type:func  evidence: file:mt_evtLoadSave.c\n"
        )
        with self.assertRaisesRegex(RuntimeError, "already used for"):
            apply_names.load_names([path], CANONICAL)



def sample_source() -> str:
    return (
        "/* Source unit: src/g_data_001059e0.c */\n"
        "\n"
        "#include \"type.h\"\n"
        "\n"
        "// FUN_001059E0\n"
        "u8 func_001059e0(s32 exp)  // func_001059e0 trailing comment\n"
        "{\n"
        "    const char* note = \"func_001059e0 string\";\n"
        "    return func_001059e0 ? (u8)func_001059e0(exp) : 0;\n"
        "}\n"
    )


class PlanAndRewriteTests(unittest.TestCase):
    def setUp(self) -> None:
        self.names = {0x001059E0: "btlLevelFromExp"}

    def test_marker_line_survives_byte_for_byte(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "g_data.c"
            original = sample_source().encode("utf-8")
            path.write_bytes(original)
            changes = apply_names.plan_file(path, self.names)
            self.assertEqual(apply_names.rewrite(path, changes), 3)
            lines = path.read_bytes().decode("utf-8").split("\n")
            # marker line untouched, definition renamed
            self.assertEqual(lines[4], "// FUN_001059E0")
            self.assertTrue(lines[5].startswith("u8 btlLevelFromExp(s32 exp)"))
            # trailing comment on the definition line untouched
            self.assertTrue(lines[5].endswith("// func_001059e0 trailing comment"))
            # string literal untouched, code occurrences renamed
            self.assertIn('"func_001059e0 string"', "\n".join(lines))
            self.assertIn("return btlLevelFromExp ? (u8)btlLevelFromExp(exp) : 0;", "\n".join(lines))
            # marker line remains address-form, no guard wrapper remains
            self.assertNotIn("#if defined", "\n".join(lines))

    def test_marker_line_with_nonmatching_suffix_survives(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "mt_evtLoadSave.c"
            path.write_text(
                "// FUN_0028F960 NONMATCHING\n"
                "float func_0028f960(float a)\n"
                "{\n"
                "    return func_0028f960(a) + 1.0f;\n"
                "}\n",
                encoding="utf-8",
            )
            changes = apply_names.plan_file(path, {0x0028F960: "fclLerp"})
            apply_names.rewrite(path, changes)
            self.assertEqual(
                path.read_text(encoding="utf-8"),
                "// FUN_0028F960 NONMATCHING\n"
                "float fclLerp(float a)\n"
                "{\n"
                "    return fclLerp(a) + 1.0f;\n"
                "}\n",
            )

    def test_no_substring_renames(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "boundaries.c"
            path.write_text(
                "u8 func_001059e0(s32 exp);\n"
                "u8 func_001059e01(s32 exp);\n"
                "u8 xfunc_001059e0(s32 exp);\n"
                "u8 func_001059e0_2(s32 exp);\n"
                "u8 func_001059e0x(s32 exp);\n",
                encoding="utf-8",
            )
            changes = apply_names.plan_file(path, self.names)
            self.assertEqual(len(changes), 1)
            apply_names.rewrite(path, changes)
            self.assertEqual(
                path.read_text(encoding="utf-8"),
                "u8 btlLevelFromExp(s32 exp);\n"
                "u8 func_001059e01(s32 exp);\n"
                "u8 xfunc_001059e0(s32 exp);\n"
                "u8 func_001059e0_2(s32 exp);\n"
                "u8 func_001059e0x(s32 exp);\n",
            )

    def test_uppercase_hex_placeholder_renamed_but_uppercase_FUN_not(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "mixed.c"
            path.write_text(
                "extern u8 func_001059E0(s32 exp);\n"
                "extern void FUN_0043f9c8(u32 dest, int value, u32 size);\n"
                "u8 call(void) { return func_001059E0(1); }\n",
                encoding="utf-8",
            )
            changes = apply_names.plan_file(path, {**self.names, 0x0043F9C8: "clearBuffer"})
            self.assertEqual(len(changes), 2)
            apply_names.rewrite(path, changes)
            self.assertEqual(
                path.read_text(encoding="utf-8"),
                "extern u8 btlLevelFromExp(s32 exp);\n"
                "extern void FUN_0043f9c8(u32 dest, int value, u32 size);\n"
                "u8 call(void) { return btlLevelFromExp(1); }\n",
            )

    def test_include_asm_target_is_a_filename_not_a_call(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "fallback.c"
            path.write_text(
                'INCLUDE_ASM("asm/nonmatchings/g_data", func_001059e0);\n'
                "INCLUDE_ASM(\n"
                '    "asm/nonmatchings/g_data",\n'
                "    func_001059e0\n"
                ");\n"
                "u8 caller(void) { return func_001059e0(1); }\n",
                encoding="utf-8",
            )
            changes = apply_names.plan_file(path, self.names)
            self.assertEqual(len(changes), 1)
            self.assertEqual(changes[0][0], 6)

    def test_explicit_macro_linker_alias_keeps_address_form(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "aliases.c"
            path.write_bytes(
                b"#define btlLevelFromExp func_001059e0\n"
                b"#define UNUSED(x) func_001059e0(x)\n"
                b"u8 caller(void) { return func_001059e0(1); }\n"
            )
            changes = apply_names.plan_file(path, self.names)
            self.assertEqual([(line, old) for line, _, _, old, _ in changes],
                             [(3, "func_001059e0")])
            apply_names.rewrite(path, changes)
            self.assertEqual(
                path.read_bytes(),
                b"#define btlLevelFromExp func_001059e0\n"
                b"#define UNUSED(x) func_001059e0(x)\n"
                b"u8 caller(void) { return btlLevelFromExp(1); }\n",
            )

    def test_crlf_line_endings_preserved(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "crlf.c"
            original = (
                "// FUN_001059E0\r\n"
                "u8 func_001059e0(s32 exp)\r\n"
                "{\r\n"
                "    return 0;\r\n"
                "}\r\n"
            ).encode("utf-8")
            path.write_bytes(original)
            changes = apply_names.plan_file(path, self.names)
            apply_names.rewrite(path, changes)
            self.assertEqual(
                path.read_bytes(),
                (
                    "// FUN_001059E0\r\n"
                    "u8 btlLevelFromExp(s32 exp)\r\n"
                    "{\r\n"
                    "    return 0;\r\n"
                    "}\r\n"
                ).encode("utf-8"),
            )

    def test_idempotent(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "g_data.c"
            path.write_bytes(sample_source().encode("utf-8"))
            first = apply_names.plan_file(path, self.names)
            apply_names.rewrite(path, first)
            applied = path.read_bytes()
            self.assertEqual(apply_names.plan_file(path, self.names), [])
            self.assertEqual(path.read_bytes(), applied)

    def test_unmapped_placeholder_untouched(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / "other.c"
            path.write_text("u8 func_002e2080(int* a);\n", encoding="utf-8")
            self.assertEqual(apply_names.plan_file(path, self.names), [])
            self.assertEqual(path.read_text(encoding="utf-8"), "u8 func_002e2080(int* a);\n")


class RunTests(unittest.TestCase):

    def test_whole_tree_scan_finds_pending_renames(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: file:g_data.c\n",
            )
            target = root / "src" / "g_data.c"
            target.write_text("u8 func_001059e0(s32 exp) { return 0; }\n", encoding="utf-8")
            self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertEqual(apply_names.run(root, [], check=False), 0)
            self.assertEqual(apply_names.run(root, [], check=True), 0)

    def test_scoped_run_refuses_out_of_scope_c_callers(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n",
            )
            owner = root / "src" / "owner.c"
            caller = root / "src" / "caller.c"
            owner.write_bytes(b"u8 func_001059e0(void) { return 1; }\n")
            caller.write_bytes(b"u8 caller(void) { return func_001059e0(); }\n")
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, ["src/owner.c"], check=True), 1)
            self.assertIn("[blocked: out-of-scope C: src/caller.c]", report.getvalue())
            with self.assertRaisesRegex(RuntimeError, "src/caller.c"):
                apply_names.run(root, ["src/owner.c"], check=False)
            self.assertEqual(owner.read_bytes(), b"u8 func_001059e0(void) { return 1; }\n")
            self.assertEqual(caller.read_bytes(), b"u8 caller(void) { return func_001059e0(); }\n")

    def test_whole_tree_renames_utf8_c_and_legacy_byte_headers(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n",
            )
            target = root / "src" / "owner.c"
            target.write_bytes(b"u8 func_001059e0(void) { return 1; }\n")
            (root / "src" / "internal.h").write_bytes(b"u8 func_001059e0(void);\n")
            public = root / "include" / "public.h"
            public.parent.mkdir(exist_ok=True)
            public.write_bytes(
                b"// vendor encoding: \x92\n"
                b"static inline u8 call(void) { return func_001059e0(); }\n"
            )
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertIn("include/public.h", report.getvalue())
            self.assertIn("[ready]", report.getvalue())
            self.assertEqual(apply_names.run(root, [], check=False), 0)
            self.assertEqual(target.read_bytes(), b"u8 btlLevelFromExp(void) { return 1; }\n")
            self.assertEqual((root / "src" / "internal.h").read_bytes(), b"u8 btlLevelFromExp(void);\n")
            self.assertEqual(
                public.read_bytes(),
                b"// vendor encoding: \x92\n"
                b"static inline u8 call(void) { return btlLevelFromExp(); }\n",
            )
            self.assertEqual(apply_names.run(root, [], check=True), 0)

    def test_scoped_run_refuses_header_reference(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(root, "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n")
            target = root / "src" / "owner.c"
            target.write_bytes(b"u8 func_001059e0(void) { return 1; }\n")
            header = root / "include" / "public.h"
            header.parent.mkdir()
            header.write_bytes(b"// \x92\nu8 func_001059e0(void);\n")
            with self.assertRaisesRegex(RuntimeError, "header: include/public.h"):
                apply_names.run(root, ["src/owner.c"], check=False)
            self.assertIn(b"func_001059e0", target.read_bytes())
            self.assertIn(b"func_001059e0", header.read_bytes())

    def test_scoped_run_allows_complete_c_scope_without_header_or_asm(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n",
            )
            owner = root / "src" / "owner.c"
            unrelated = root / "src" / "unrelated.c"
            owner.write_text("u8 func_001059e0(void) { return 1; }\n")
            unrelated.write_bytes(b'const char *note = "func_001059e0"; // func_001059e0\n')
            legacy = root / "include" / "legacy.h"
            legacy.parent.mkdir(exist_ok=True)
            legacy.write_bytes(b"// \x92 func_001059e0 occurs only in a comment\n")
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, ["src/owner.c"], check=True), 1)
            self.assertIn("[ready]", report.getvalue())
            self.assertEqual(apply_names.run(root, ["src/owner.c"], check=False), 0)
            self.assertIn("btlLevelFromExp", owner.read_text())
            self.assertEqual(
                unrelated.read_bytes(),
                b'const char *note = "func_001059e0"; // func_001059e0\n',
            )

    def test_assembly_linkage_prevents_partial_rename(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: file:g_data.c\n",
            )
            fallback = root / "src" / "fallback.c"
            caller = root / "src" / "caller.c"
            fallback.write_text('INCLUDE_ASM("asm/nonmatchings/g_data", func_001059e0);\n')
            caller.write_text("u8 caller(void) { return func_001059e0(1); }\n")
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, [str(caller)], check=True), 1)
            self.assertIn("[blocked: assembly-linked]", report.getvalue())
            with self.assertRaisesRegex(RuntimeError, "cannot rename assembly-linked"):
                apply_names.run(root, [str(caller)], check=False)
            self.assertIn("func_001059e0", caller.read_text())
            self.assertIn("func_001059e0", fallback.read_text())

    def test_whole_tree_renames_c_body_with_assembly_caller_unchanged(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: file:g_data.c\n",
            )
            target = root / "src" / "g_data.c"
            target.write_text("u8 func_001059e0(void) { return 0; }\n")
            asm = root / "asm" / "nonmatchings" / "caller.s"
            asm.parent.mkdir(parents=True)
            original = b"# vendor note \x92\njal func_001059e0\n.reloc .L1, R_MIPS_26, func_001059e0\n"
            asm.write_bytes(original)
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertIn("[ready]", report.getvalue())
            self.assertEqual(apply_names.run(root, [], check=False), 0)
            self.assertIn("btlLevelFromExp", target.read_text())
            self.assertEqual(asm.read_bytes(), original)

    def test_non_utf8_assembly_without_target_reference_allows_c_rename(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n",
            )
            target = root / "src" / "g_data.c"
            target.write_text("u8 func_001059e0(void) { return 0; }\n")
            asm = root / "asm" / "nonmatchings" / "unrelated.s"
            asm.parent.mkdir(parents=True)
            original = b"# vendor note \x92\njal func_002e2080\n"
            asm.write_bytes(original)
            self.assertEqual(apply_names.run(root, [], check=False), 0)
            self.assertIn("btlLevelFromExp", target.read_text())
            self.assertEqual(asm.read_bytes(), original)

    def test_whole_tree_checks_headers_without_pending_c_names(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(root, "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n")
            (root / "src" / "owner.c").write_text("u8 btlLevelFromExp(void) { return 0; }\n")
            header = root / "include" / "public.h"
            header.parent.mkdir()
            header.write_bytes(b"// \x92 func_001059e0\nu8 func_001059e0(void);\n")
            self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertEqual(apply_names.run(root, [], check=False), 0)
            self.assertEqual(header.read_bytes(), b"// \x92 func_001059e0\nu8 btlLevelFromExp(void);\n")
            self.assertEqual(apply_names.run(root, [], check=True), 0)

    def test_check_catches_stale_map_after_c_is_already_named(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(root, "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n")
            source = root / "src" / "owner.c"
            source.write_bytes(b"u8 btlLevelFromExp(void) { return 0; }\n")
            symbols = root / "config" / "symbol_addrs.txt"
            original = symbols.read_bytes()
            report = StringIO()
            stale = original.replace(b"btlLevelFromExp", b"oldName")
            symbols.write_bytes(stale)
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertIn("symbol map stale", report.getvalue())
            self.assertIn("0x001059e0: found oldName, expected btlLevelFromExp", report.getvalue())
            self.assertEqual(symbols.read_bytes(), stale)
            self.assertEqual(source.read_bytes(), b"u8 btlLevelFromExp(void) { return 0; }\n")
            symbols.write_bytes(original)
            self.assertEqual(apply_names.run(root, [], check=True), 0)

    def test_check_reports_deleted_producer_and_missing_or_extra_symbols(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(root, "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n")
            (root / "config" / "symbol_names.txt").write_bytes(b"")
            symbols = root / "config" / "symbol_addrs.txt"
            lines = symbols.read_bytes().splitlines(keepends=True)
            symbols.write_bytes(b"".join(lines[:-1]) + b"extra = 0xDEADBEEF; // type:func\n")
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertIn("found btlLevelFromExp, expected func_001059e0", report.getvalue())
            self.assertIn("found <missing>, expected func_0043f9c8", report.getvalue())
            self.assertIn("found extra, expected <no canonical window>", report.getvalue())

    def test_check_uses_retail_entry_name_and_rejects_duplicate_or_malformed_rows(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            (root / "config" / "target.json").write_text(
                json.dumps({"elf": {"entry": 0x001059E0}}), encoding="utf-8"
            )
            write_curated(root, "")
            symbols = root / "config" / "symbol_addrs.txt"
            rows = symbols.read_bytes().replace(b"func_001059e0", b"_start")
            symbols.write_bytes(rows)
            self.assertEqual(apply_names.run(root, [], check=True), 0)
            for bad, reason in ((b"other = 0x001059E0; // type:func\n", "duplicate address"),
                                (b"_start = 0xDEADBEEF; // type:func\n", "duplicate symbol"),
                                (b"malformed\n", "malformed function symbol")):
                with self.subTest(reason=reason):
                    symbols.write_bytes(bad + rows)
                    with self.assertRaisesRegex(RuntimeError, reason):
                        apply_names.run(root, [], check=True)

    def test_alias_report_does_not_rewrite_or_fail_on_a_different_c_spelling(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(root, "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n"
                                "fclLerp = 0x0028F960; // type:func  evidence: fixture\n")
            owner = root / "src" / "owner.c"
            original = (b"// FUN_001059E0\nu8 battleGetLevel(void) { return 0; }\n"
                        b'// FUN_0028F960\nINCLUDE_ASM("asm/nonmatchings", func_0028f960);\n')
            owner.write_bytes(original)
            report = StringIO()
            with patch.object(apply_names, "REPO", root), redirect_stdout(report):
                self.assertEqual(apply_names.main(["--report-aliases"]), 0)
                self.assertEqual(apply_names.main(["--check"]), 0)
            self.assertIn("src/owner.c:1: 0x001059e0: C: battleGetLevel; curated: btlLevelFromExp",
                          report.getvalue())
            self.assertIn("1 C/curated name difference(s)", report.getvalue())
            self.assertNotIn("fclLerp", report.getvalue())
            self.assertEqual(owner.read_bytes(), original)

    def test_stale_symbol_map_refuses_c_and_header_writes(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(root, "btlLevelFromExp = 0x001059E0; // type:func  evidence: fixture\n")
            target = root / "src" / "owner.c"
            target.write_bytes(b"u8 func_001059e0(void) { return 0; }\n")
            header = root / "include" / "public.h"
            header.parent.mkdir()
            header.write_bytes(b"// \x92\nu8 func_001059e0(void);\n")
            (root / "config" / "symbol_addrs.txt").write_text(
                "func_001059e0 = 0x001059E0; // type:func\n"
            )
            report = StringIO()
            with redirect_stdout(report):
                self.assertEqual(apply_names.run(root, [], check=True), 1)
            self.assertIn("symbol map stale", report.getvalue())
            with self.assertRaisesRegex(RuntimeError, "symbol map stale"):
                apply_names.run(root, [], check=False)
            self.assertEqual(target.read_bytes(), b"u8 func_001059e0(void) { return 0; }\n")
            self.assertEqual(header.read_bytes(), b"// \x92\nu8 func_001059e0(void);\n")

    def test_incomplete_generated_assembly_aborts_before_rename(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: file:g_data.c\n",
            )
            target = root / "src" / "g_data.c"
            target.write_text("u8 func_001059e0(void) { return 0; }\n")
            (root / "config" / "generated_asm.json").write_text(json.dumps({
                "generated": [{"path": "asm/nonmatchings/missing.s"}]
            }))
            # A public checkout can report the pending rename without the
            # proprietary assembly files. It still cannot apply that rename.
            with redirect_stdout(StringIO()):
                self.assertEqual(apply_names.run(root, [], check=True), 1)
            with self.assertRaisesRegex(RuntimeError, "assembly inventory incomplete"):
                apply_names.run(root, [], check=False)
            self.assertIn("func_001059e0", target.read_text())

    def test_main_returns_exit_codes(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = make_root(Path(temporary))
            write_curated(
                root,
                "btlLevelFromExp = 0x001059E0; // type:func  evidence: file:g_data.c\n",
            )
            target = root / "src" / "g_data.c"
            target.write_bytes(b"u8 func_001059e0(s32 exp) { return 0; }\n")
            original_repo = apply_names.REPO
            apply_names.REPO = root
            try:
                before = target.read_bytes()
                self.assertEqual(apply_names.main(["--check", str(target)]), 1)
                self.assertEqual(target.read_bytes(), before)
                self.assertEqual(apply_names.main([str(target)]), 0)
                self.assertEqual(target.read_bytes(), b"u8 btlLevelFromExp(s32 exp) { return 0; }\n")
                self.assertEqual(apply_names.main(["--check", str(target)]), 0)
            finally:
                apply_names.REPO = original_repo


if __name__ == "__main__":
    unittest.main()
