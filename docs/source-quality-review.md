# First-party cleanup review

Megami-Decomps/p3fes-decomp [`8f0f075d`](https://github.com/Megami-Decomps/p3fes-decomp/tree/8f0f075d616733b597ab5577c535fd5c5cb136f7)
is the source-quality benchmark, not an instruction to reuse P3FES layouts,
compiler assumptions or project-wide completion numbers.

## Verified source checkpoint

The review stack changes **95 C files and 17 headers** relative to P4
[`124a0ce1`](https://github.com/Raikaru/Persona4-Decompilation/commit/124a0ce167084e106588bdfce8c41844fd7b8916).
The verified source tip is [`ff6d94f5`](https://github.com/Raikaru/Persona4-Decompilation/commit/ff6d94f5bf6a8a1ee31a6205becc39c8c4749ecd).
[Retail CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50715553745)
preserved both retail checksums, 8,104 functions linked from C, and all 6,860
previously byte-exact first-party functions. Nothing was merged into `main`.

- **Battle, field and rendering:** Named P4 RenderWare depth and callback
  slots in the ring, axis, line and quad renderers. Typed the atomic and
  sector raycast line reads without rewriting producer dispatch. Named the
  map drawing and scroll-position fields. Corrected Battle task-destroy
  and status- and movement-query prototypes while preserving call arguments and widths.
- **Event, UI and audio:** Named only event and movie fields backed by use.
  Aligned Shop and texture-stream names with their curated symbols.
  Named six message-window row offsets and corrected owner declarations
  for Battle/Shuffle Time message windows and Battle/notice audio.
- **Script, kernel and saves:** Corrected CDVD declarations and other
  caller types. Named scheduler fields and shared memory-card preview
  layouts and signatures. Reused the existing named-list headers and
  typed the unlink call. No real saves were used.

## What runs automatically

Public CI runs canonical symbol validation, the first-party self-cast
macro check, source lint with its per-file/rule advisory budget, and the
test and config checks. These are not a general callback, layout, or
name-evidence gate. Protected CI separately checks retail image hashes,
the linked-C count floor and selected required functions. During this
review, each accepted source batch also kept the same eligible C object
list as its verified parent.

## Optional review checks

| Area | Command | Meaning and limit |
| --- | --- | --- |
| Layout casts | `make source-layout-cast-audit` | The exact tagged line-payload pattern only. Both old atomic casts report in historical source; the typed reads and intentional sphere-bit copy do not. The named sector read resolved the last current hit without rewriting dispatch. Zero findings does not mean no raw layout casts remain. |
| RenderWare slots | `python tools/audit_rw_slots.py --details` | Five evidenced P4 device fields. Counts named direct calls, raw direct calls, depth reads, declarations and other refs separately. No macro expansion or indirect dataflow proof. |
| Name evidence | `python tools/audit_name_provenance.py BASE HEAD` | New/changed marked names keyed by address. Unchanged aliases and source-file moves stay quiet. `--check` is opt-in; it does not run by default in CI. |
| Pragma reach | `python tools/audit_pragma_widening.py BASE HEAD` | Reports unchanged function bodies newly covered by a matched balanced bracket. Abstains on unsupported pragmas or ambiguous scope. Historical reverse of `5624fd4c9` reports two functions; forward narrowing reports none. The local full-history test is distinct from a shallow CI run. |
| Function identity | `python tools/audit_linked_addresses.py BASE_REPORT_DIR HEAD_REPORT_DIR` | Compares placement, verifier matches, and same-owner matching C linkage separately. Synthetic equal-count swaps exercise the check. Supply the two raw reports from each successful build; the usual aggregate CI artifact is not a substitute. No default CI enforcement or additional upload. |

## Remaining P3FES-style work

1. **Concrete source batches:** Keep using proven P4 layouts and real caller
   contracts. Remaining raw render-device sites are leads, not blanket
   replacements. The two raw near-depth uses need different evidence:
   `effParticle.c` conflicts with the game device enum header, while
   `hFadeTaskUpdate` uses an absolute reference and measured argument
   evaluation order. Prove header compatibility and scoped relocation/
   generated-code equivalence before rewriting either.
2. **Narrow review enforcement:** If graduating a report into CI, start
   with exact base/head name-evidence checks on changed spellings only.
   Require a legitimate source-file move to pass and an injected
   unregistered rename to fail. Keep layout, RenderWare and pragma rules
   advisory where precision has not been proved. Real callback casts need
   both an evidenced mismatch and a legitimate SDK negative control.
3. **Retail identity check:** Compare exact previously matched and C-linked
   function address sets when paired raw reports are available. A raw
   placement alone can be ASM fallback, and a count can hide a swap.
   Record scope and any allowed loss explicitly rather than lowering the
   floor to hide a regression.

## Deferred source changes

- **Rank-up sparkles:** The [typed-coordinate trial](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50662017224)
  dropped five functions from C linkage in `comuTimerSequence_inferred_00250ad0.c`
  and is excluded. Require a scoped CodeWarrior mismatch or placement report
  before trying another source spelling.
- **Fishing position:** The [isolated trial](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/49144654226)
  differed by seven bytes after relocation normalization. Capture the exact
  function-level differences with the pinned compiler before another edit.
- **Field raycast producers:** The atomic and sector readers are verified. Keep the
  broader embedded-query rewrite separate; it changed additional host output.
- **Izanagi:** No downstream pin changed. Regenerate mirror contracts against
  the exact P4 and Izanagi heads and verify anchors and native tests before
  any downstream promotion.

Use the pinned CodeWarrior build for retail conclusions. Host assembly
comparisons are triage, not a substitute for both retail hashes and the
actual linked and byte-exact results.
