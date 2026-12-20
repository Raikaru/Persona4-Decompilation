#!/usr/bin/env python3
"""Report observable file-local pragma settings at function markers.

This is a source advisory, not the compiler's effective flags. In the normal
build NON_MATCHING is undefined. Its simple tests and nested branch structure
are understood; other conditions can be either active or inactive. The report
omits uncertain marker positions and affected settings instead of simulating
an arbitrary preprocessor branch, includes, or per-pragma reset histories.

The state is a snapshot of observed settings. An active pragma push/pop
saves/restores that snapshot. The nominal defaults below are comparison
values only; the report does not establish actual per-unit compiler flags.

Usage:
  python tools/pragma_scope_audit.py build/verify.json
  python tools/pragma_scope_audit.py build/verify.json --all   # matched too
"""
import importlib.util
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, 'tools')
import verify

_SPEC = importlib.util.spec_from_file_location(
    'p4_decomp_lint', Path(__file__).resolve().parent / 'decomp_lint.py')
lint = importlib.util.module_from_spec(_SPEC)
_SPEC.loader.exec_module(lint)

MARK = re.compile(r'^\s*//\s*FUN_([0-9A-Fa-f]{8})\b')
PRAGMA = re.compile(r'^\s*#\s*pragma\s+(\w+)\b(.*)$')
CONDITIONAL = re.compile(r'^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$')

# Conventional comparison values, not discovered compiler command-line flags.
DEFAULTS = {
    'optimization_level': '2',
    'schedule': 'off',
    'no_branch_likely': 'off',
    'opt_loop_invariants': 'off',
    'opt_common_subs': 'on',
    'opt_propagation': 'on',
    'opt_dead_code': 'on',
    'opt_strength_reduction': 'on',
    'peephole': 'on',
}


def _and(left, right):
    """Three-valued conjunction: None means a condition is not modeled."""
    if left is False or right is False:
        return False
    if left is True and right is True:
        return True
    return None


def _not(value):
    return None if value is None else not value


def _condition(directive, expression):
    """Adapt the lint's exact NON_MATCHING predicates to active build arms."""
    expr = expression.strip()
    negated = False
    if directive in ('if', 'elif'):
        # Allow extra grouping and unary negation around the same predicate.
        # Other tokens still have to pass the lint's exact match.
        while expr.startswith('!') or (expr.startswith('(') and expr.endswith(')')):
            if expr.startswith('!'):
                negated = not negated
                expr = expr[1:].strip()
            else:
                expr = expr[1:-1].strip()
    reference = lint._reference_condition(directive, expr)
    active = _not(reference)
    return _not(active) if negated else active


def _branch_activity(src):
    """Yield True/False/None for lines known active/inactive/undetermined.

    Track eligibility for each subsequent arm. An unknown #elif cannot have
    run if an earlier arm ran, and an unknown nested condition cannot make
    an inactive parent active. Evaluate only simple tests of NON_MATCHING.
    """
    active, stack = True, []
    for line in src.code:
        match = CONDITIONAL.match(line)
        if match:
            directive, expression = match.groups()
            condition = _condition(directive, expression)
            if directive in ('if', 'ifdef', 'ifndef'):
                stack.append((active, _not(condition)))
                active = _and(active, condition)
            elif directive == 'elif' and stack:
                parent, remaining = stack[-1]
                active = _and(parent, _and(remaining, condition))
                stack[-1] = parent, _and(remaining, _not(condition))
            elif directive == 'else' and stack:
                parent, remaining = stack[-1]
                active = _and(parent, remaining)
                stack[-1] = parent, False
            elif directive == 'endif' and stack:
                active, _ = stack.pop()
        yield active


def non_matching(src):
    """Line indices excluded by known NON_MATCHING tests."""
    return {i for i, active in enumerate(_branch_activity(src)) if active is False}


def scopes_for(src, *, activity=None, uncertain=None):
    """Map each known-active marker to its observed, non-nominal settings.

    Collect marker line numbers in UNCERTAIN when a conditional or an
    unmodeled state transition prevents a complete observation. Lines are not
    byte-match claims, and empty settings are not proof of a clean scope.
    """
    activity = _branch_activity(src) if activity is None else activity
    # Only store settings seen in the source. A None value records lost
    # knowledge; an absent key means no local observation of that knob.
    state, snapshots, out = {}, [], {}
    for i, (stripped, active) in enumerate(zip(src.code, activity)):
        if active is False:
            continue
        pragma = PRAGMA.match(stripped)
        if pragma:
            knob, argument = pragma.groups()
            value = argument.strip()
            if knob == 'push' and not value:
                if active is None:
                    snapshots.clear()    # an uncertain push invalidates stack depth only
                else:
                    snapshots.append(state.copy())
            elif knob == 'pop' and not value:
                if active is None or not snapshots:
                    snapshots.clear()
                    state = dict.fromkeys(DEFAULTS)
                else:
                    state = snapshots.pop()
            else:
                if knob == 'reset':
                    knob, value = value, 'reset'
                if knob not in DEFAULTS:
                    continue
                if knob == 'optimization_level':
                    # A level change can reset previously-set knobs. Do not
                    # guess which defaults get reapplied by a given compiler.
                    state = dict.fromkeys(state)
                    supported = value in ('0', '1', '2', '3', '4')
                else:
                    supported = value in ('on', 'off')
                if not supported:
                    state[knob] = None    # including type-specific reset history
                elif active is True:
                    state[knob] = value
                elif state.get(knob) != value:
                    state[knob] = None
            continue
        marker = MARK.match(src.line_comments[i])
        if not marker:
            continue
        if uncertain is not None and (active is None or None in state.values()):
            uncertain.add(i + 1)
        if active is True:
            observed = {k: v for k, v in state.items() if v is not None and v != DEFAULTS[k]}
            out[marker[1].lower()] = (i + 1, observed)
    return out


def split_pairs(src, *, activity=None):
    """Pragmas whose open and close land on opposite sides of a NON_MATCHING arm.

    A setting inside the reference arm is not compiled, while a setting after
    the #endif may affect the rest of the file. This is a scope-review
    heuristic, not decomp_lint's structural push/pop check. Do not report a
    knob if an unknown conditional could change its observed parity.
    """
    activity = _branch_activity(src) if activity is None else activity
    counts, uncertain = {}, set()
    for i, (stripped, active) in enumerate(zip(src.code, activity)):
        m = PRAGMA.match(stripped)
        if not m:
            continue
        knob = m[2].strip() if m[1] == 'reset' else m[1]
        if knob not in DEFAULTS:
            continue
        if active is None:
            uncertain.add(knob)
            continue
        c = counts.setdefault(knob, {'in': 0, 'out': 0, 'line': i + 1})
        c['out' if active else 'in'] += 1
    return {k: v for k, v in counts.items() if k not in uncertain and v['in'] and v['out'] % 2}


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    show_all = '--all' in sys.argv
    report = json.loads(Path(args[0]).read_text())
    status = {}
    for r in report['results']:
        if r['name'].startswith('func_'):
            status[r['name'][len('func_'):].lower()] = (r['status'], r['file'])

    rows = []
    splits = []
    uncertainty = {}
    for path in sorted(Path('src').rglob('*.c')):
        rel = str(path).replace('/', '\\')
        if verify.is_generated(path) or verify.is_third_party(rel):
            continue
        src = lint.Source(path, path.read_bytes())
        activity, uncertain = list(_branch_activity(src)), set()
        scopes = scopes_for(src, activity=activity, uncertain=uncertain)
        if uncertain:
            uncertainty[rel] = len(uncertain)
        for knob, info in split_pairs(src, activity=activity).items():
            splits.append({'file': rel, 'knob': knob, 'line': info['line'],
                           'inside': info['in'], 'outside': info['out']})
        for addr, (line, active) in scopes.items():
            if not active or verify.code_origin(rel, addr) != "main":
                continue
            st, _ = status.get(addr, ('UNSCANNED', ''))
            if st != 'ASM' and not show_all:
                continue
            rows.append({'addr': addr, 'file': rel, 'line': line,
                         'status': st, 'active': active})

    rows.sort(key=lambda r: (r['file'], r['line']))
    print(f'function markers with observed non-nominal file-local pragma settings: {len(rows)}')
    if uncertainty:
        print(f'unknown branches or unmodeled state at {sum(uncertainty.values())} marker(s) '
              f'in {len(uncertainty)} file(s); uncertain settings or markers omitted')
    for r in rows[:40]:
        knobs = ', '.join(f'{k} {v}' for k, v in sorted(r['active'].items()))
        print(f"  {r['addr']} {r['status']:10} {r['file'].split(chr(92))[-1]}:"
              f"{r['line']:<5} {knobs}")
    if splits:
        print(f'\npragma pairs split across a NON_MATCHING arm: {len(splits)}')
        print('  (odd-count review candidates, not proof of a leaked setting)')
        for s in splits:
            print(f"  {s['file'].split(chr(92))[-1]}:{s['line']:<5} {s['knob']}"
                  f"  {s['inside']} inside / {s['outside']} outside")
    Path('build/pragma_scopes.json').write_text(
        json.dumps({'scopes': rows, 'split_pairs': splits}, indent=1))
    print('wrote build/pragma_scopes.json')


if __name__ == '__main__':
    main()
