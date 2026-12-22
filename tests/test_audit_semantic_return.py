"""Synthetic-only return-provenance tests; no retail data is opened."""
import contextlib
import hashlib
import io
import json
import os
from pathlib import Path
import struct
import sys
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_semantic_return as audit

# Synthetic addresses and encoders. Tests never print words/disassembly.
BASE = 0x1000
TARGET = 0x2000
OTHER = 0x3000
NOP = 0


def r(rs=0, rt=0, rd=0, sa=0, fn=0):
    return rs << 21 | rt << 16 | rd << 11 | sa << 6 | fn


def i(op, rs, rt, imm):
    return op << 26 | rs << 21 | rt << 16 | (imm & 0xFFFF)


def j(op, target):
    return op << 26 | ((target >> 2) & 0x03FFFFFF)


RET = r(rs=31, fn=8)


def move(rd, rs):
    return r(rs=rs, rd=rd, fn=0x25)


def const(rd, value):
    return i(9, 0, rd, value)


class ReturnProofTests(unittest.TestCase):
    def check(self, code, expected, helpers=frozenset()):
        self.assertEqual(audit.analyze(tuple(code), BASE, TARGET, helpers), expected)

    def test_tail_forwards_with_delay_slot(self):
        self.check([j(2, TARGET), move(4, 5)], audit.FORWARDS)

    def test_tail_delay_clobbers_caller_return(self):
        self.check([j(2, TARGET), const(31, 0)], audit.UNKNOWN)

    def test_tail_delay_changes_stack(self):
        self.check([j(2, TARGET), i(9, 29, 29, -16)], audit.UNKNOWN)

    def test_direct_call_preserve_ra_then_forward(self):
        self.check([move(16, 31), j(3, TARGET), NOP,
                    move(31, 16), RET, NOP], audit.FORWARDS)

    def test_copy_result_via_saved_register(self):
        self.check([move(16, 31), j(3, TARGET), NOP, move(17, 2),
                    const(2, 0), move(2, 17), move(31, 16), RET, NOP],
                   audit.FORWARDS)

    def test_return_delay_clobbers_result(self):
        self.check([move(16, 31), j(3, TARGET), NOP, move(31, 16),
                    RET, const(2, 0)], audit.DOES_NOT_FORWARD)

    def test_return_delay_restores_result(self):
        self.check([move(16, 31), j(3, TARGET), NOP, move(17, 2),
                    const(2, 0), move(31, 16), RET, move(2, 17)],
                   audit.FORWARDS)

    def test_return_delay_changes_ra_after_target_sampled(self):
        self.check([move(16, 31), j(3, TARGET), NOP, move(31, 16),
                    RET, const(31, 0)], audit.FORWARDS)

    def test_call_delay_clobbers_link(self):
        self.check([move(16, 31), j(3, TARGET), const(31, 0),
                    move(31, 16), RET, NOP], audit.UNKNOWN)

    def test_no_target_forward(self):
        self.check([const(2, 1), RET, NOP], audit.DOES_NOT_FORWARD)

    def test_unknown_instruction(self):
        self.check([0x44000000, RET, NOP], audit.UNKNOWN)

    def test_indirect_call(self):
        self.check([r(rs=25, rd=31, fn=9), NOP, RET, NOP], audit.UNKNOWN)

    def test_unknown_call_target(self):
        self.check([move(16, 31), j(3, OTHER), NOP, j(3, TARGET), NOP,
                    move(31, 16), RET, NOP], audit.UNKNOWN)

    def test_allowlisted_normal_call_before_target(self):
        self.check([move(16, 31), j(3, OTHER), NOP, j(3, TARGET), NOP,
                    move(31, 16), RET, NOP], audit.FORWARDS,
                   frozenset({OTHER}))

    def test_allowlisted_normal_call_clobbers_result(self):
        self.check([move(16, 31), j(3, TARGET), NOP, j(3, OTHER), NOP,
                    move(31, 16), RET, NOP], audit.UNKNOWN,
                   frozenset({OTHER}))

    def test_mixed_unknown_branch(self):
        # Unknown branch may skip the target call. No unsound negative or positive.
        self.check([i(4, 4, 0, 5), NOP, move(16, 31), j(3, TARGET), NOP,
                    move(31, 16), RET, NOP], audit.UNKNOWN)

    def test_both_branch_exits_forward(self):
        self.check([i(4, 4, 0, 3), NOP, j(2, TARGET), NOP,
                    j(2, TARGET), NOP], audit.FORWARDS)

    def test_branch_delay_runs_on_both_paths(self):
        self.check([move(16, 31), j(3, TARGET), NOP,
                    i(4, 4, 0, 2), const(2, 0), NOP,
                    move(31, 16), RET, NOP], audit.DOES_NOT_FORWARD)

    def test_branch_likely_is_unknown(self):
        self.check([i(0x14, 0, 0, 2), NOP, RET, NOP], audit.UNKNOWN)

    def test_control_in_delay_slot_is_unknown(self):
        self.check([j(2, TARGET), RET], audit.UNKNOWN)

    def test_backward_control_flow_unknown(self):
        self.check([j(2, BASE), NOP], audit.UNKNOWN)

    def test_out_of_window_unknown(self):
        self.check([j(2, OTHER), NOP], audit.UNKNOWN)

    def test_missing_delay_word_unknown(self):
        self.check([RET], audit.UNKNOWN)

    def test_lost_ra_unknown(self):
        self.check([j(3, TARGET), NOP, RET, NOP], audit.UNKNOWN)

    def test_stack_ra_spill_not_assumed_surviving_call(self):
        self.check([i(9, 29, 29, -16), i(0x3F, 29, 31, 0),
                    j(3, TARGET), NOP, i(0x37, 29, 31, 0),
                    RET, i(9, 29, 29, 16)], audit.UNKNOWN)

    def test_exact_stack_result_spill_after_call(self):
        self.check([move(16, 31), i(9, 29, 29, -16), j(3, TARGET), NOP,
                    i(0x2B, 29, 2, 0), const(2, 0), i(0x23, 29, 2, 0),
                    move(31, 16), RET, i(9, 29, 29, 16)], audit.FORWARDS)

    def test_released_frame_does_not_supply_stale_proof(self):
        self.check([move(16, 31), i(9, 29, 29, -16), j(3, TARGET), NOP,
                    i(0x2B, 29, 2, 0), i(9, 29, 29, 16),
                    i(9, 29, 29, -16), i(0x23, 29, 2, 0),
                    move(31, 16), RET, i(9, 29, 29, 16)], audit.UNKNOWN)

    def test_misaligned_call_frame_is_unknown(self):
        self.check([move(16, 31), i(9, 29, 29, -4), j(3, TARGET), NOP,
                    move(31, 16), RET, i(9, 29, 29, 4)], audit.UNKNOWN)

    def test_all_unknown_branch_exits_definitely_not_forwarding(self):
        self.check([i(4, 4, 0, 4), NOP, const(2, 0), RET, NOP,
                    const(2, 1), RET, NOP], audit.DOES_NOT_FORWARD)

    def test_unproven_store_invalidates_stack_taint(self):
        self.check([move(16, 31), i(9, 29, 29, -16), j(3, TARGET), NOP,
                    i(0x2B, 29, 2, 0), i(0x2B, 4, 5, 0),
                    i(0x23, 29, 2, 0), move(31, 16), RET,
                    i(9, 29, 29, 16)], audit.UNKNOWN)

    def test_overlapping_stack_store_invalidates(self):
        self.check([move(16, 31), i(9, 29, 29, -16), j(3, TARGET), NOP,
                    i(0x2B, 29, 2, 0), i(0x28, 29, 0, 1),
                    i(0x23, 29, 2, 0), move(31, 16), RET,
                    i(9, 29, 29, 16)], audit.UNKNOWN)

    def test_unaligned_quadword_store_is_not_tracked(self):
        self.check([move(16, 31), i(9, 29, 29, -16), j(3, TARGET), NOP,
                    i(0x1F, 29, 2, 1), i(0x1E, 29, 2, 0),
                    move(31, 16), RET, i(9, 29, 29, 16)], audit.UNKNOWN)

    def test_abi_word_copy(self):
        self.check([move(16, 31), j(3, TARGET), NOP, r(rt=2, rd=17),
                    const(2, 0), move(2, 17), move(31, 16), RET, NOP],
                   audit.FORWARDS)

    def test_transform_result_is_unknown(self):
        self.check([move(16, 31), j(3, TARGET), NOP, i(9, 2, 2, 1),
                    move(31, 16), RET, NOP], audit.UNKNOWN)

    def test_bound(self):
        self.check([NOP] * (audit.MAX_WORDS + 1), audit.UNKNOWN)


class OutputTests(unittest.TestCase):
    def test_no_input_prints_categories_only(self):
        out = io.StringIO()
        with mock.patch.dict(os.environ, {}, clear=True), mock.patch.object(sys, "argv", ["audit"]), contextlib.redirect_stdout(out):
            audit.main()
        self.assertEqual(out.getvalue(), "mdlEffectIsActive UNKNOWN\nfclCombineEventSceneCreate UNKNOWN\n")

    def test_bounded_helper_fetches_only_fixed_windows(self):
        # Synthetic verifier and in-memory metadata, no filesystem ELF read.
        target = json.dumps({"elf": {"sha1": audit.RETAIL_SHA1}}).encode()
        windows = json.dumps({"program": "SLUS_217.82", "sha1": audit.RETAIL_SHA1,
                              "windows": {f"{addr:08x}": n
                                          for _, addr, n, _, _ in audit.OWNERS}}).encode()
        fake = mock.Mock()
        fake.TARGET = "synthetic-target"
        fake.FUNCTION_WINDOWS = "synthetic-catalog"
        seen = []
        def read_metadata(path):
            if str(path) == fake.TARGET:
                return target
            if str(path) == fake.FUNCTION_WINDOWS:
                return windows
            raise AssertionError("unexpected metadata request")
        def bytes_at(addr, size):
            seen.append((addr, size))
            expected = next((callee for _, own, n, callee, _ in audit.OWNERS
                             if (own, n) == (addr, size)), None)
            if expected is None:
                raise AssertionError("unexpected owner window")
            code = [j(2, expected), NOP] + [NOP] * (size // 4 - 2)
            return struct.pack(f"<{len(code)}I", *code)
        fake.RetailElf.return_value.bytes_at.side_effect = bytes_at
        with mock.patch.dict(os.environ, {"P4_RETAIL_ELF": "synthetic"}, clear=True), mock.patch.object(sys, "argv", ["audit"]), mock.patch.dict(sys.modules, {"verify": fake}), mock.patch.object(Path, "read_bytes", read_metadata), mock.patch.object(audit, "TARGET_SHA256", hashlib.sha256(target).hexdigest()), mock.patch.object(audit, "WINDOWS_SHA256", hashlib.sha256(windows).hexdigest()):
            out = io.StringIO()
            err = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                audit.main()
        self.assertEqual(seen, [(addr, n) for _, addr, n, _, _ in audit.OWNERS])
        self.assertEqual(out.getvalue(), "mdlEffectIsActive FORWARDS_CALLEE_RESULT\nfclCombineEventSceneCreate FORWARDS_CALLEE_RESULT\n")
        self.assertEqual(err.getvalue(), "")
        fake.RetailElf.assert_called_once()

    def test_helper_system_exit_is_suppressed(self):
        target = json.dumps({"elf": {"sha1": audit.RETAIL_SHA1}}).encode()
        windows = json.dumps({"program": "SLUS_217.82", "sha1": audit.RETAIL_SHA1,
                              "windows": {}}).encode()
        fake = mock.Mock()
        fake.TARGET = "synthetic-target"
        fake.FUNCTION_WINDOWS = "synthetic-catalog"
        fake.RetailElf.side_effect = SystemExit("UNSAFE_PRIVATE_DETAIL")
        def read_metadata(path):
            return target if str(path) == fake.TARGET else windows
        with mock.patch.dict(os.environ, {"P4_RETAIL_ELF": "synthetic"}, clear=True), mock.patch.object(sys, "argv", ["audit"]), mock.patch.dict(sys.modules, {"verify": fake}), mock.patch.object(Path, "read_bytes", read_metadata), mock.patch.object(audit, "TARGET_SHA256", hashlib.sha256(target).hexdigest()), mock.patch.object(audit, "WINDOWS_SHA256", hashlib.sha256(windows).hexdigest()):
            out = io.StringIO()
            err = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                audit.main()
        self.assertEqual(out.getvalue(), "mdlEffectIsActive UNKNOWN\nfclCombineEventSceneCreate UNKNOWN\n")
        self.assertEqual(err.getvalue(), "")

    def test_helper_failure_does_not_leak_exception(self):
        # Fake the verifier module; no protected path is opened.
        fake = mock.Mock()
        fake.TARGET = mock.Mock()
        fake.FUNCTION_WINDOWS = mock.Mock()
        with mock.patch.dict(os.environ, {"P4_RETAIL_ELF": "synthetic"}, clear=True), mock.patch.object(sys, "argv", ["audit"]), mock.patch.dict(sys.modules, {"verify": fake}), mock.patch.object(audit.Path, "read_bytes", side_effect=OSError("UNSAFE_PRIVATE_DETAIL")):
            out = io.StringIO()
            err = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                audit.main()
        self.assertEqual(out.getvalue(), "mdlEffectIsActive UNKNOWN\nfclCombineEventSceneCreate UNKNOWN\n")
        self.assertEqual(err.getvalue(), "")


if __name__ == "__main__":
    unittest.main()
