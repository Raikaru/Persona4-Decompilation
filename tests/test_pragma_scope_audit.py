import importlib.util
import os
import tempfile
import unittest
from pathlib import Path

_SPEC = importlib.util.spec_from_file_location(
    'pragma_scope_audit', os.path.join(os.path.dirname(__file__), '..', 'tools',
                                       'pragma_scope_audit.py'))
psa = importlib.util.module_from_spec(_SPEC)
_SPEC.loader.exec_module(psa)


def scopes(text):
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / 'unit.c'
        p.write_text(text, encoding='utf-8')
        src = psa.lint.Source(p, p.read_bytes())
        return psa.scopes_for(src)


class ScopeTracking(unittest.TestCase):
    def test_a_function_outside_any_pragma_is_clean(self):
        got = scopes('// FUN_00100000\nvoid func_00100000(void) {}\n')
        self.assertEqual(got['00100000'][1], {})

    def test_an_open_scope_reaches_the_next_function(self):
        # This is the whole point: the pragma was opened for the first function
        # and the second one inherits it.
        got = scopes('#pragma optimization_level 3\n'
                     '// FUN_00100000\n'
                     'void func_00100000(void) {}\n'
                     '// FUN_00100010\n'
                     'void func_00100010(void) {}\n')
        self.assertEqual(got['00100010'][1], {'optimization_level': '3'})

    def test_closing_the_scope_stops_it(self):
        got = scopes('#pragma optimization_level 3\n'
                     '// FUN_00100000\n'
                     'void func_00100000(void) {}\n'
                     '#pragma optimization_level 2\n'
                     '// FUN_00100010\n'
                     'void func_00100010(void) {}\n')
        self.assertEqual(got['00100010'][1], {})


    def test_a_pragma_quoted_in_a_comment_is_not_a_directive(self):
        got = scopes('/* measured: removing\n'
                     '#pragma schedule on\n'
                     '   costs 4 words. */\n'
                     '// FUN_00100000\n'
                     'void func_00100000(void) {}\n')
        self.assertEqual(got['00100000'][1], {})

    def test_several_knobs_accumulate(self):
        got = scopes('#pragma schedule on\n'
                     '#pragma no_branch_likely on\n'
                     '// FUN_00100000\n'
                     'void func_00100000(void) {}\n')
        self.assertEqual(got['00100000'][1],
                         {'schedule': 'on', 'no_branch_likely': 'on'})

    def test_untracked_pragmas_are_ignored(self):
        got = scopes('#pragma push\n'
                     '#pragma warn_illpragma on\n'
                     '// FUN_00100000\n'
                     'void func_00100000(void) {}\n')
        self.assertEqual(got['00100000'][1], {})

    def test_reported_line_is_the_marker_line(self):
        got = scopes('#pragma schedule on\n'
                     '// FUN_00100000\n'
                     'void func_00100000(void) {}\n')
        self.assertEqual(got['00100000'][0], 2)





def audit(text):
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / 'unit.c'
        p.write_text(text, encoding='utf-8')
        src = psa.lint.Source(p, p.read_bytes())
        return src


class NonMatchingArm(unittest.TestCase):
    """The reference arm is preprocessed out, so pragmas in it cannot leak."""

    def test_a_pragma_inside_the_arm_does_not_reach_the_next_function(self):
        got = scopes('// FUN_00100000\n'
                     '#ifdef NON_MATCHING\n'
                     '#pragma optimization_level 3\n'
                     'void func_00100000(void) {}\n'
                     '#else\n'
                     'INCLUDE_ASM("asm", func_00100000);\n'
                     '#endif\n'
                     '// FUN_00100010\n'
                     'void func_00100010(void) {}\n')
        self.assertEqual(got['00100010'][1], {})

    def test_a_pragma_outside_the_arm_still_reaches_it(self):
        got = scopes('#pragma optimization_level 3\n'
                     '// FUN_00100000\n'
                     '#ifdef NON_MATCHING\n'
                     'void func_00100000(void) {}\n'
                     '#else\n'
                     'INCLUDE_ASM("asm", func_00100000);\n'
                     '#endif\n'
                     '// FUN_00100010\n'
                     'void func_00100010(void) {}\n')
        self.assertEqual(got['00100010'][1], {'optimization_level': '3'})

    def test_the_arm_ends_at_the_else(self):
        src = audit('#ifdef NON_MATCHING\nA\n#else\nB\n#endif\nC\n')
        skip = psa.non_matching(src)
        self.assertIn(1, skip)          # A
        self.assertNotIn(3, skip)       # B is the compiled arm
        self.assertNotIn(5, skip)       # C is after the block


class SplitPairs(unittest.TestCase):
    """An open/close pair straddling the arm is balanced in text, not in the build."""

    def test_off_inside_and_on_outside_is_reported(self):
        src = audit('#ifdef NON_MATCHING\n'
                    '#pragma schedule off\n'
                    'void f(void) {}\n'
                    '#else\n'
                    'INCLUDE_ASM("asm", f);\n'
                    '#endif\n'
                    '#pragma schedule on\n')
        self.assertIn('schedule', psa.split_pairs(src))

    def test_a_pair_wholly_inside_the_arm_is_fine(self):
        src = audit('#ifdef NON_MATCHING\n'
                    '#pragma schedule off\n'
                    'void f(void) {}\n'
                    '#pragma schedule on\n'
                    '#else\n'
                    'INCLUDE_ASM("asm", f);\n'
                    '#endif\n')
        self.assertEqual(psa.split_pairs(src), {})

    def test_a_pair_wholly_outside_the_arm_is_fine(self):
        src = audit('#pragma schedule on\n'
                    'void f(void) {}\n'
                    '#pragma schedule off\n')
        self.assertEqual(psa.split_pairs(src), {})
        self.assertEqual(psa.split_pairs(audit('#pragma schedule on\nvoid f(void) {}\n')), {})

    def test_an_even_number_outside_does_not_trip_it(self):
        # Two outside directives close each other; only an odd count leaks.
        src = audit('#ifdef NON_MATCHING\n'
                    '#pragma schedule off\n'
                    '#else\n'
                    '#endif\n'
                    '#pragma schedule on\n'
                    '#pragma schedule off\n')
        self.assertEqual(psa.split_pairs(src), {})


class StructuralScope(unittest.TestCase):
    def test_nested_snapshots_restore_the_outer_state(self):
        got = scopes('''#pragma schedule on
#pragma push
#pragma opt_propagation off
# pragma push
#pragma schedule off
// FUN_00100000
#pragma pop
// FUN_00100010
# pragma pop // restore the file-level setting
// FUN_00100020
''')
        self.assertEqual(got['00100000'][1], {'opt_propagation': 'off'})
        self.assertEqual(got['00100010'][1], {'schedule': 'on', 'opt_propagation': 'off'})
        self.assertEqual(got['00100020'][1], {'schedule': 'on'})

    def test_unmodeled_resets_and_level_changes_do_not_claim_old_values(self):
        src = audit('''#pragma opt_propagation off
#pragma opt_loop_invariants on
#pragma opt_loop_invariants reset
// FUN_00100000
#pragma optimization_level 3
// FUN_00100010
#pragma opt_loop_invariants on
#pragma opt_propagation on
// FUN_00100020
''')
        uncertain = set()
        got = psa.scopes_for(src, uncertain=uncertain)
        self.assertEqual(got['00100000'][1], {'opt_propagation': 'off'})
        self.assertEqual(got['00100010'][1], {'optimization_level': '3'})
        self.assertEqual(got['00100020'][1],
                         {'optimization_level': '3', 'opt_loop_invariants': 'on'})
        self.assertEqual(uncertain, {4, 6})

    def test_unsupported_pragma_argument_withdraws_the_old_setting(self):
        src = audit('#pragma schedule on\n'
                    '#pragma schedule PLATFORM_MODE(1)\n'
                    '// FUN_00100000\n')
        uncertain = set()
        got = psa.scopes_for(src, uncertain=uncertain)
        self.assertEqual(got['00100000'][1], {})
        self.assertEqual(uncertain, {3})

    def test_unknown_knob_change_does_not_launder_the_other_branch(self):
        src = audit('''#pragma no_branch_likely on
#pragma schedule on
#if PLATFORM
#pragma schedule off
// FUN_00100000
#else
// FUN_00100010
#endif
// FUN_00100020
#pragma schedule on
// FUN_00100030
''')
        uncertain = set()
        got = psa.scopes_for(src, uncertain=uncertain)
        self.assertNotIn('00100000', got)
        self.assertNotIn('00100010', got)
        self.assertEqual(got['00100020'][1], {'no_branch_likely': 'on'})
        self.assertEqual(got['00100030'][1], {'no_branch_likely': 'on', 'schedule': 'on'})
        self.assertEqual(uncertain, {5, 7, 9})

    def test_unknown_stack_cannot_restore_stale_snapshot(self):
        src = audit('''#pragma schedule on
#pragma push
#pragma schedule off
#if PLATFORM
#pragma push
#endif
#pragma pop
// FUN_00100000
#pragma schedule on
#pragma push
#pragma schedule off
#pragma pop
// FUN_00100010
''')
        uncertain = set()
        got = psa.scopes_for(src, uncertain=uncertain)
        self.assertEqual(got['00100000'][1], {})
        self.assertEqual(got['00100010'][1], {'schedule': 'on'})
        self.assertEqual(uncertain, {8, 13})   # other flags have not been reset explicitly


class StructuralConditionals(unittest.TestCase):
    def test_no_else_guard_ends_on_its_endif(self):
        # Like the fclMisc digit-color typedef guard; its closing #endif
        # must not suppress later scoped production pragmas.
        src = audit('''#ifdef NON_MATCHING
#pragma schedule on
#endif
#pragma opt_propagation off
// FUN_00100000
''')
        self.assertEqual(psa.scopes_for(src)['00100000'][1], {'opt_propagation': 'off'})
        self.assertNotIn(3, psa.non_matching(src))

    def test_inner_else_does_not_wake_an_inactive_outer_arm(self):
        src = audit('''#if (defined(NON_MATCHING))
#if PLATFORM
#pragma schedule on
#else
#pragma opt_propagation off
// FUN_00100000
#endif
#else
// FUN_00100010
#endif
// FUN_00100020
''')
        self.assertIn(4, psa.non_matching(src))
        got = psa.scopes_for(src)
        self.assertNotIn('00100000', got)
        self.assertEqual(got['00100010'][1], {})
        self.assertEqual(got['00100020'][1], {})

    def test_taken_elif_shuts_out_later_unknown_arms(self):
        src = audit('''#if NON_MATCHING
#pragma opt_propagation off
#elif !(defined(NON_MATCHING))
#pragma schedule on
#elif PLATFORM
#pragma schedule off
#else
#pragma opt_propagation off
#endif
#ifndef NON_MATCHING
// FUN_00100000
#else
#pragma schedule off
#endif
// FUN_00100010
''')
        got = psa.scopes_for(src)
        self.assertEqual(got['00100000'][1], {'schedule': 'on'})
        self.assertEqual(got['00100010'][1], {'schedule': 'on'})

    def test_unknown_elif_after_known_false_does_not_publish_a_guess(self):
        src = audit('''#if NON_MATCHING
#pragma schedule off
#elif PLATFORM
#pragma schedule on
#else
#pragma schedule off
#endif
// FUN_00100000
''')
        uncertain = set()
        got = psa.scopes_for(src, uncertain=uncertain)
        self.assertEqual(got['00100000'][1], {})
        self.assertEqual(uncertain, {8})
        self.assertEqual(psa.split_pairs(src), {})

    def test_directives_and_markers_quoted_in_block_comment_are_ignored(self):
        got = scopes('''/*
#ifdef NON_MATCHING
// FUN_00100000
*/
#pragma schedule on
// FUN_00100010
''')
        self.assertNotIn('00100000', got)
        self.assertEqual(got['00100010'][1], {'schedule': 'on'})


if __name__ == '__main__':
    unittest.main()
