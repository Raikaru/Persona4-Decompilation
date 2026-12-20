# First-party cleanup review

This review uses Megami-Decomps/p3fes-decomp [`8f0f075d`](https://github.com/Megami-Decomps/p3fes-decomp/tree/8f0f075d616733b597ab5577c535fd5c5cb136f7)
as a source-quality benchmark. It does not claim equal decompilation progress,
or that P3FES layouts and compiler assumptions can be copied into P4.

## Verified source checkpoint

The review branch changes **79 C files and 12 headers** relative to P4
[`124a0ce1`](https://github.com/Raikaru/Persona4-Decompilation/commit/124a0ce167084e106588bdfce8c41844fd7b8916).
The verified source tip is [`d6f18bd9`](https://github.com/Raikaru/Persona4-Decompilation/commit/d6f18bd9891f03f8e37b66232bf48d4b8b94fa7d).
[Retail CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50665673231)
preserved both image checksums, 8,104 C-linked functions, and all 6,860
previously byte-exact first-party functions. Nothing was merged into `main`.

- **Battle, field, and graphics:** Corrected packet and RenderWare declarations,
  named verified task, quad, volume, and depth fields, and typed both atomic
  field raycast callbacks without changing the producers or dispatch.
- **Event, UI, and audio:** Named event and movie fields only where P4 usage
  establishes their meaning, aligned Shop message names with the curated
  symbols, and corrected the owner declarations for Battle/Shuffle Time
  message windows and Battle/notice audio.
- **Script, kernel, and saves:** Corrected caller types and CDVD declarations;
  named scheduler fields and shared the memory-card preview layout and handoff
  signature. No real saves were used.
- **Checks:** Canonical symbol validation and an advisory budget, a first-party
  self-cast macro gate, an advisory duplicate-name audit, and a pragma scope
  advisory that abstains on unknown preprocessor state. Source-quality checked
  1,004 first-party files with zero errors; 2,448 findings remain advisory.

## Remaining gaps against P3FES

| Area | What is not covered yet | Next concrete check |
| --- | --- | --- |
| Self-casts and call types | The macro gate is not a general call or callback checker. | Test an evidenced mismatched call alongside a legitimate SDK callback cast before adding enforcement. |
| Union and layout casts | `make source-layout-cast-audit` is opt-in and checks the evidenced field raycast pattern only; it is not a union or integer-address gate. | The old atomic casts report; the typed atomic reads and tagged sphere-bit copy do not. Establish independent layout evidence and retail equivalence before extending the rule or changing other casts. |
| Compiler pragmas | The scope advisory does not simulate the compiler. | Confirm a candidate's active pragmas with the pinned compiler before changing source. Retain exact-match witnesses for intentional overrides. |
| RenderWare slots | The ring has typed P4 near/far fields, but no repo-wide slot gate; its draw callback keeps the original ABI. | Establish each slot's P4 layout or symbol and its callers' argument types before changing it. |
| Name provenance | Canonical map and duplicate-name advisory are narrower than the upstream name-truth/registration checks. | Audit new or changed names first. Attach the retail address and P4 evidence, and leave ambiguous legacy aliases advisory. |

The layout advisory reports a first-statement `RpIntersection *` to
`const RwV3d *` cast only when the same file defines the equivalent
two-vector `t.line` member and the cast is used for a matching whole-line
snapshot. The sector raycast is a review lead, not a confirmed defect or
a promise that substituting the named member will preserve retail code.

## Deferred source changes

- **Rank-up sparkles:** The [typed-coordinate trial](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50662017224)
  dropped five functions from C linkage in `comuTimerSequence_inferred_00250ad0.c`
  and is excluded. Require a scoped CodeWarrior mismatch or placement report
  before trying another source spelling.
- **Fishing position:** The [isolated trial](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/49144654226)
  differed by seven bytes after relocation normalization. Capture the exact
  function-level differences with the pinned compiler before another edit.
- **Field raycast producers:** The two typed readers are verified. Keep the
  broader embedded-query rewrite separate; it changed additional host output.
- **Izanagi:** No downstream pin changed. Regenerate mirror contracts against
  the exact P4 and Izanagi heads and verify anchors and native tests before
  any downstream promotion.

For future source changes, verify both retail hashes, the first-party exact
count, and the actual list of eligible C objects. The count alone does not
identify a fallback. Host assembly checks help triage but do not replace
CodeWarrior.
