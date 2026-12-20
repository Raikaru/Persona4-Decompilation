# First-party cleanup review

This checkpoint tracks source quality against Megami-Decomps/p3fes-decomp
[`8f0f075d`](https://github.com/Megami-Decomps/p3fes-decomp/tree/8f0f075d616733b597ab5577c535fd5c5cb136f7).
The target is maintainable, evidence-backed reconstruction of P4's first-party
C. It is not a claim of equal decompilation completion, an instruction to erase
all raw offsets, or a reason to copy P3FES layouts into P4.

## Verified checkpoint

Review baseline: P4 `124a0ce1`. The integrated P4 checkpoint is
[`aa7e9f44`](https://github.com/Raikaru/Persona4-Decompilation/commit/aa7e9f449c45e6b2218bdc0bf5cc381dca2040af).
Its [protected retail check](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50656648874)
preserves both retail image checksums, 8,104 functions linked from C, and
6,860/6,860 previously matched first-party functions. It does not merge the
review stack into `main`.

- Battle, field, scene, and graphics: corrected packet and RenderWare APIs and
  named proven task, quad, volume, and depth fields. No host-only match was
  used as the retail acceptance decision.
- Event, UI, Camp, and audio: named proven work/packet/stream fields. Shop
  message functions now use the already-curated message names rather than
  misleading sound names.
- Script, data, and kernel: corrected declarations at the caller boundary
  while retaining intentional narrowing and signed address conversions. The
  checked CDVD path and directory acquisition callers use shared prototypes.
- Checks: canonical map and advisory budget, first-party self-cast macro
  gate, existing duplicate-name advisory, and improved pragma-scope advisory
  that abstains when the active state is unknown.

## Gate coverage and finite next checks

| Upstream area | P4 review coverage | Next witness before promotion |
| --- | --- | --- |
| Self-casts and call types | Self-wrapper macro gate and declaration advisory. Not a general callback-cast checker. | Verify a prospective rule against an exact mismatched call and an intentional SDK callback cast so new enforcement only rejects the former. |
| Unions, alias views, integer laundering | Typed/layout proofs for reviewed P4 sites; no equivalent broad gates. | Triage packed records, intentional read/write views, and unsupported integer address conversions separately. Require a positive and a negative fixture from P4 before classifying a rule as enforceable. |
| Compiler pragmas | Existing push/pop/lint checks and conservative source-scope report. Unknown branch or reset history is not treated as compiler truth. | Confirm one suspect active scope with the pinned compiler before any source edit. Keep legitimate override witnesses, exact matching checks and targeted exception notes. |
| RenderWare slots | Ring uses P4's typed near/far slots; draw callback still uses its original ABI and symbol. No repo-wide slot gate. | Establish P4 semantic symbol or typed layout and all required call-site argument types for each slot. Run an isolated retail check before grouping more users. |
| Names and provenance | Canonical symbol map, duplicate-name advisory, evidence-based corrections. Not the complete upstream name-truth/registration gate. | Start with new or changed names only. Record retail address, P4 use and reason. Keep legacy aliases that still need evidence in the review queue, not the failure set. |

For promotion, preserve the original P4 data and pointer widths, show the
changed function or file is still linked from C when it was in the baseline,
and check both retail checksums and the exact first-party count on the actual
review commit. A host comparison helps triage but cannot substitute for
CodeWarrior. Don't edit unmatched or third-party code just to make the
reported counts go up. Record an exception when the evidence does not justify
the source shape; avoid trying the same unverified change repeatedly.
