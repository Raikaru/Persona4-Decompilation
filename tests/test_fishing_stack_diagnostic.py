from __future__ import annotations

import json
import sys
import tempfile
import unittest
from unittest import mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import fishing_stack_diagnostic as diagnostic
import verify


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
        actual = diagnostic.fishing_stack_layout_diagnostic(body, [], target)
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
        actual = diagnostic.fishing_stack_layout_diagnostic(body, [], target)
        self.assertTrue(actual["repeated_stack_address"])
        self.assertFalse(actual["all_second_argument_addresses"])
        self.assertTrue(actual["uniform_address_delta"])
        self.assertFalse(actual["address_delta_matches_frame_growth"])
        self.assertTrue(actual["address_delta_opposes_frame_growth"])

    def test_nonuniform_delta_and_noninverse_frame(self):
        body, target = self.fixture(unequal=True)
        actual = diagnostic.fishing_stack_layout_diagnostic(body, [], target)
        self.assertFalse(actual["uniform_address_delta"])
        self.assertFalse(actual["address_delta_matches_frame_growth"])
        body, target = self.fixture(inverse=False)
        actual = diagnostic.fishing_stack_layout_diagnostic(body, [], target)
        self.assertFalse(actual["inverse_frame_adjustments"])
        self.assertNotIn("uniform_address_delta", actual)

    def test_other_instruction_form_is_not_a_stack_adjust(self):
        body, target = self.fixture(middle_op=13, frame_op=13)
        actual = diagnostic.fishing_stack_layout_diagnostic(body, [], target)
        self.assertTrue(actual["same_instruction_forms"])
        self.assertFalse(actual["frame_adjust_pair"])
        self.assertFalse(actual["repeated_stack_address"])
        self.assertNotIn("frame_grew", actual)

    def test_preconditions_fail_closed(self):
        body, target = self.fixture()
        unavailable = {"available": False}
        self.assertEqual(diagnostic.fishing_stack_layout_diagnostic(body[:-4], [], target), unavailable)
        self.assertEqual(diagnostic.fishing_stack_layout_diagnostic(body, [], target[:-4]), unavailable)
        bad_tail = bytearray(target)
        bad_tail[-1] = 1
        self.assertEqual(diagnostic.fishing_stack_layout_diagnostic(body, [], bad_tail), unavailable)
        wrong_offset = bytearray(body)
        wrong_offset[4] = 1
        self.assertEqual(diagnostic.fishing_stack_layout_diagnostic(wrong_offset, [], target), unavailable)
        # Low mismatch byte can still be unmasked while another byte of the word
        # carries a relocation. Such a word cannot be classified safely.
        for rel in ({"r_type": 5, "offset": 2}, {"r_type": 999, "offset": 2}):
            self.assertEqual(diagnostic.fishing_stack_layout_diagnostic(body, [rel], target), unavailable)
        self.assertEqual(diagnostic.fishing_stack_layout_diagnostic(target[:828], [], target), unavailable)


    def test_driver_refuses_to_compile_without_exact_scoped_report(self):
        with tempfile.TemporaryDirectory() as d:
            report = Path(d) / "report.json"
            report.write_text(json.dumps({"results": [
                {"name": "cmmScriptSpawnHandle", "addr": "0024bb00",
                 "file": "src/cmmScript.c", "status": "MATCH", "object_size": 828,
                 "window": 832, "normalized_diff": 0, "first_diffs": []}
            ]}))
            with mock.patch.object(verify, "compile_object") as compile_object:
                self.assertEqual(diagnostic.diagnose(report), {"available": False})
                compile_object.assert_not_called()

    def test_driver_rechecks_independent_compilation(self):
        body, target = self.fixture()
        with tempfile.TemporaryDirectory() as d:
            report = Path(d) / "report.json"
            report.write_text(json.dumps({"results": [
                {"name": "cmmScriptSpawnHandle", "addr": "0024bb00",
                 "file": "src/cmmScript.c", "status": "MISMATCH", "object_size": 828,
                 "window": 832, "normalized_diff": 7, "first_diffs": list(self.offsets)}
            ]}))
            obj = mock.Mock()
            obj.function.return_value = body, []
            retail = mock.Mock()
            retail.bytes_at.return_value = target
            with mock.patch.object(verify, "load_config", return_value={"retail_elf": "unused"}), \
                 mock.patch.object(verify, "_read_json", side_effect=[
                     {"elf": {"sha1": "synthetic"}}, {"program": "SLUS_217.82", "sha1": "synthetic"}]), \
                 mock.patch.object(verify, "RetailElf", return_value=retail), \
                 mock.patch.object(verify, "compile_object", return_value=(obj, "unprinted")) as compile_object:
                actual = diagnostic.diagnose(report)
                self.assertTrue(actual["available"])
                self.assertTrue(actual["address_delta_matches_frame_growth"])
                compile_object.assert_called_once()
                obj.function.assert_called_once_with("cmmScriptSpawnHandle")
                retail.bytes_at.assert_called_once_with(0x24BB00, 832)


if __name__ == "__main__":
    unittest.main()
