"""Marker parsing rules that decide how a function is SCORED.

These shapes drive the progress metric, so a parsing slip does not just
mislabel a row -- it silently inflates or deflates the match count. The
`#ifdef NON_MATCHING` / `INCLUDE_ASM` shape is the subtle one: the object gets
the exact retail bytes from the assembly fallback, so a byte comparison always
succeeds. Without explicit handling such a row reads as MATCH (or as
STALE_NONMATCHING, inviting someone to remove a tag that is still true).
"""

from __future__ import annotations

import importlib.util
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("p4_verify_markers", REPO / "tools" / "verify.py")
assert SPEC is not None and SPEC.loader is not None
verify = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(verify)


def markers_for(source: str) -> list[dict]:
    with tempfile.TemporaryDirectory() as temporary:
        path = Path(temporary) / "unit.c"
        path.write_bytes(source.encode("utf-8"))
        return verify.scan_markers(path)


class MarkerScanTests(unittest.TestCase):
    def test_plain_function_is_not_an_assembly_fallback(self) -> None:
        markers = markers_for(
            "// FUN_00100010\n"
            "void func_00100010(void)\n{\n}\n"
        )
        self.assertEqual(len(markers), 1)
        self.assertEqual(markers[0]["name"], "func_00100010")
        self.assertFalse(markers[0].get("asm"))
        self.assertFalse(markers[0]["nonmatching"])

    def test_named_definition_after_externs_owns_its_marker(self) -> None:
        markers = markers_for(
            "// FUN_00100010\n"
            "extern void unrelated(s32 arg);\n"
            "extern void another(s32 arg);\n"
            "#pragma schedule on\n"
            "s32 recoveredName(u8 *arg0) {\n"
            "    unrelated(*arg0);\n"
            "    return 0;\n"
            "}\n"
        )
        self.assertEqual([(marker["addr"], marker["name"]) for marker in markers],
                         [(0x00100010, "recoveredName")])

    def test_single_line_definition_keeps_name_after_body_semicolon(self) -> None:
        markers = markers_for(
            "// FUN_00100010\n"
            "extern void unrelated(void);\n"
            "void compact(void) { unrelated(); }\n"
        )
        self.assertEqual([(marker["addr"], marker["name"]) for marker in markers],
                         [(0x00100010, "compact")])

    def test_old_style_definition_keeps_signature_across_parameter_declarations(self) -> None:
        markers = markers_for(
            "// FUN_00100010\n"
            "s32 func_00100010(s32 arg);\n"
            "s32 named(arg, other)\n"
            "u16 arg;\n"
            "s32 other;\n"
            "{ return arg + other; }\n"
            "// FUN_00100020\n"
            "s32 func_00100020(value)\n"
            "s32 value;\n"
            "{ return value; }\n"
        )
        self.assertEqual([(marker["addr"], marker["name"]) for marker in markers],
                         [(0x00100010, "named"), (0x00100020, "func_00100020")])

    def test_long_notes_preserve_function_and_marker_ownership(self) -> None:
        notes = "/*\n" + " * Measured decoy(void) { return 0; }\n" * 20 + " */\n"
        markers = markers_for(
            "// FUN_00100010\n"
            + notes
            + "#pragma push\n"
            "#pragma opt_propagation off\n"
            "void threshold(void)\n{\n}\n"
            "#pragma pop\n"
            "// FUN_00100020\n"
            + notes
            + "// FUN_00100030\n"
            "void following(void)\n{\n}\n"
        )
        self.assertEqual(
            [(marker["addr"], marker["name"]) for marker in markers],
            [(0x00100010, "threshold"), (0x00100020, None), (0x00100030, "following")],
        )

    def test_bare_include_asm_directly_under_the_marker(self) -> None:
        markers = markers_for(
            '// FUN_00100010\n'
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
        )
        self.assertEqual(len(markers), 1)
        self.assertTrue(markers[0].get("asm"))
        self.assertEqual(markers[0]["name"], "func_00100010")

    def test_non_matching_fallback_shape_is_an_assembly_fallback(self) -> None:
        markers = markers_for(
            "// FUN_00100010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00100010(void)\n{\n    return 1;\n}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
            "#endif\n"
        )
        self.assertEqual(len(markers), 1)
        self.assertTrue(markers[0].get("asm"), "fallback must not be scored as decompiled C")
        self.assertTrue(markers[0]["nonmatching"])

    def test_line_comment_between_marker_and_ifdef_is_skipped(self) -> None:
        """Floor explanations live between the marker and the #ifdef."""
        markers = markers_for(
            "// FUN_00100010 NONMATCHING\n"
            "// Measured floor nd=19: retail keeps a dead addiu.\n"
            "// Probed if/else, goto and pragma shapes -- all nd>=19.\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00100010(void)\n{\n    return 1;\n}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
            "#endif\n"
        )
        self.assertTrue(markers[0].get("asm"))

    def test_block_comment_between_marker_and_ifdef_is_skipped(self) -> None:
        """The other comment style must work too; cldScheduler.c uses it."""
        markers = markers_for(
            "// FUN_00100010 NONMATCHING\n"
            "/* Floor: b210 allocates the day-of-week temp ahead of the\n"
            "   copy-loop counter, swapping two registers. */\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00100010(void)\n{\n    return 1;\n}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
            "#endif\n"
        )
        self.assertTrue(markers[0].get("asm"))

    def test_long_preserved_body_still_finds_the_fallback(self) -> None:
        """One real body is 435 lines; a fixed lookahead window would miss it."""
        body = "\n".join(f"    total += {n};" for n in range(500))
        markers = markers_for(
            "// FUN_00100010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            f"s32 func_00100010(void)\n{{\n    s32 total = 0;\n{body}\n    return total;\n}}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
            "#endif\n"
        )
        self.assertEqual(len(markers), 1)
        self.assertTrue(markers[0].get("asm"))

    def test_ifdef_without_a_fallback_is_not_treated_as_assembly(self) -> None:
        """A guard that never reaches INCLUDE_ASM must fall through to normal parsing."""
        for guard in ("SOMETHING_ELSE", "NON_MATCHING"):
            with self.subTest(guard=guard):
                markers = markers_for(
                    "// FUN_00100010\n"
                    f"#ifdef {guard}\n"
                    "s32 func_00100010(void)\n{\n    return 1;\n}\n"
                    "#endif\n"
                )
                self.assertEqual(len(markers), 1)
                self.assertFalse(markers[0].get("asm"))
                self.assertEqual(markers[0]["name"], "func_00100010")

    def test_following_marker_is_still_found_after_a_fallback(self) -> None:
        """The scanner must resume after the #endif, not swallow the next function."""
        markers = markers_for(
            "// FUN_00100010 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00100010(void)\n{\n    return 1;\n}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
            "#endif\n"
            "\n"
            "// FUN_00100020\n"
            "void func_00100020(void)\n{\n}\n"
        )
        self.assertEqual([m["addr"] for m in markers], [0x00100010, 0x00100020])
        self.assertTrue(markers[0].get("asm"))
        self.assertFalse(markers[1].get("asm"))

    def test_scoped_pragma_between_marker_and_ifdef_is_skipped(self) -> None:
        """A pragma scoped to the function may sit above its #ifdef."""
        markers = markers_for(
            "// FUN_00100010 NONMATCHING\n"
            "// Measured floor nd=2 with the pragma, nd=18 without.\n"
            "#pragma schedule on\n"
            "#ifdef NON_MATCHING\n"
            "s32 func_00100010(void)\n{\n    return 1;\n}\n"
            "#else\n"
            'INCLUDE_ASM("asm/nonmatchings/thing", func_00100010);\n'
            "#endif\n"
        )
        self.assertTrue(markers[0].get("asm"))


class GeneratedPaths(unittest.TestCase):
    """`is_generated` decides which files are SCORED at all.

    Agent scratch staged under `src/` is a second owner for every marker in
    its unit, so it lands in the report as a first-party MISMATCH against a
    path that is about to be deleted.  Two such rows appeared this session
    from `.tmp_manual_fndiff.c` and `.keepobj_tmp.c`.
    """

    def test_dot_prefixed_scratch_is_not_scored(self) -> None:
        for name in (".tmp_manual_fndiff.c", ".keepobj_tmp.c",
                     ".permute_thing.c", ".code1_0020.probe_abc.c"):
            self.assertTrue(verify.is_generated(REPO / "src" / name), name)

    def test_tracked_source_is_scored(self) -> None:
        for name in ("evtMain.c", "k_fldAI.c", "code1_0021.c"):
            self.assertFalse(verify.is_generated(REPO / "src" / name), name)



class FishingStackLayoutDiagnosticTests(unittest.TestCase):
    """Synthetic comparison fixtures, not bytes from any game or compiler output."""

    offsets = (0, 328, 420, 512, 604, 720, 816)

    @staticmethod
    def word(opcode, source, dest, immediate):
        return ((opcode << 26) | (source << 21) | (dest << 16)
                | (immediate & 0xFFFF)).to_bytes(4, "little")

    def fixture(self, dest=5, middle_op=9, unequal=False, inverse=True,
                opposite=False, frame_op=9):
        target = bytearray(832)
        body = bytearray(828)
        for offset in self.offsets:
            if offset == 0:
                old = self.word(frame_op, 29, 29, -80)
                new = self.word(frame_op, 29, 29, -96)
            elif offset == self.offsets[-1]:
                old = self.word(frame_op, 29, 29, 80)
                new = self.word(frame_op, 29, 29, 96 if inverse else 88)
            else:
                old = self.word(middle_op, 29, dest, 48)
                new = self.word(middle_op, 29, dest,
                                32 if opposite else 56 if unequal and offset == 328 else 64)
            target[offset:offset + 4] = old
            body[offset:offset + 4] = new
        self.assertEqual(verify.compare(body, [], target),
                         (7, list(self.offsets)))
        return body, target

    def test_positive_exact_roles_and_uniform_delta(self):
        body, target = self.fixture()
        actual = verify.fishing_stack_layout_diagnostic(body, [], target)
        self.assertEqual(actual, {
            "available": True,
            "same_instruction_forms": True,
            "frame_adjust_pair": True,
            "repeated_stack_address": True,
            "all_second_argument_addresses": True,
            "inverse_frame_adjustments": True,
            "frame_grew": True,
            "uniform_address_delta": True,
            "address_delta_matches_frame_growth": True,
            "address_delta_opposes_frame_growth": False,
        })
        self.assertTrue(all(type(value) is bool for value in actual.values()))

    def test_distinguishes_opposite_delta_and_non_second_argument(self):
        body, target = self.fixture(dest=4, opposite=True)
        actual = verify.fishing_stack_layout_diagnostic(body, [], target)
        self.assertTrue(actual["repeated_stack_address"])
        self.assertFalse(actual["all_second_argument_addresses"])
        self.assertTrue(actual["uniform_address_delta"])
        self.assertFalse(actual["address_delta_matches_frame_growth"])
        self.assertTrue(actual["address_delta_opposes_frame_growth"])

    def test_nonuniform_delta_and_noninverse_frame(self):
        body, target = self.fixture(unequal=True)
        actual = verify.fishing_stack_layout_diagnostic(body, [], target)
        self.assertFalse(actual["uniform_address_delta"])
        self.assertFalse(actual["address_delta_matches_frame_growth"])
        body, target = self.fixture(inverse=False)
        actual = verify.fishing_stack_layout_diagnostic(body, [], target)
        self.assertFalse(actual["inverse_frame_adjustments"])
        self.assertNotIn("uniform_address_delta", actual)

    def test_other_instruction_form_is_not_a_stack_adjust(self):
        body, target = self.fixture(middle_op=13, frame_op=13)
        actual = verify.fishing_stack_layout_diagnostic(body, [], target)
        self.assertTrue(actual["same_instruction_forms"])
        self.assertFalse(actual["frame_adjust_pair"])
        self.assertFalse(actual["repeated_stack_address"])
        self.assertNotIn("frame_grew", actual)

    def test_preconditions_fail_closed(self):
        body, target = self.fixture()
        unavailable = {"available": False}
        self.assertEqual(verify.fishing_stack_layout_diagnostic(body[:-4], [], target), unavailable)
        self.assertEqual(verify.fishing_stack_layout_diagnostic(body, [], target[:-4]), unavailable)
        bad_tail = bytearray(target)
        bad_tail[-1] = 1
        self.assertEqual(verify.fishing_stack_layout_diagnostic(body, [], bad_tail), unavailable)
        wrong_offset = bytearray(body)
        wrong_offset[4] = 1
        self.assertEqual(verify.fishing_stack_layout_diagnostic(wrong_offset, [], target), unavailable)
        # Low mismatch byte can still be unmasked while another byte of the word
        # carries a relocation. Such a word cannot be classified safely.
        for rel in ({"r_type": 5, "offset": 2}, {"r_type": 999, "offset": 2}):
            self.assertEqual(verify.fishing_stack_layout_diagnostic(body, [rel], target), unavailable)
        self.assertEqual(verify.fishing_stack_layout_diagnostic(target[:828], [], target), unavailable)


if __name__ == "__main__":
    unittest.main()
