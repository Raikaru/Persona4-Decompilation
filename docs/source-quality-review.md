# First-party cleanup review

Megami-Decomps/p3fes-decomp [`8f0f075d`](https://github.com/Megami-Decomps/p3fes-decomp/tree/8f0f075d616733b597ab5577c535fd5c5cb136f7)
is the source-quality benchmark, not an instruction to reuse P3FES layouts,
compiler assumptions or project-wide completion numbers.

## Verified source checkpoint

The review stack changes **98 C files and 19 headers** relative to unchanged
`main` at [`124a0ce1`](https://github.com/Raikaru/Persona4-Decompilation/commit/124a0ce167084e106588bdfce8c41844fd7b8916).
The verified source tip is [`de00ff37`](https://github.com/Raikaru/Persona4-Decompilation/commit/de00ff371bb93420a57c24591690e50445706af8).
Its [protected build](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50720929314)
preserved both retail checksums, 8,104 functions linked from C, and all 6,860
previously byte-exact first-party functions. All 14 field-shadow functions
still match and link from C. The public report changed only at the two
curated callback names. Nothing was merged into `main`.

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
- **PAK and CDVD archives:** Shared the P4 request and reader layouts
  between the PAK and movie loaders
  ([`bcb00f11`](https://github.com/Raikaru/Persona4-Decompilation/commit/bcb00f11cd3fee3a7b750f905dcb478f8c695a0c)).
  Shared the existing per-entry archive header and registrar declaration
  ([`a9719f9f`](https://github.com/Raikaru/Persona4-Decompilation/commit/a9719f9fde8fc39efb588ff303d3bd3ea6149fff)).
  Named the registrar's filename width, size-word offset and payload
  start, and the movie loader's header skip. Left the parser body,
  ADXF and directory reloads, and signed size and alignment arithmetic
  unchanged.
- **Field shadow naming:** Adopted the curated `fldShadowSaveLightFlags`
  and `fldShadowRestoreLightFlags` names for addresses `0x0017BB50` and
  `0x0017BBE0` and their queue references. Callback bodies, erased
  signatures, casts and dispatch are unchanged.

## What runs automatically

Public CI runs canonical symbol validation, the first-party self-cast
macro check, source lint with its per-file/rule advisory budget, and the
test and config checks. On pull requests only, it also checks changed
first-party function names by comparing the exact target base to the
PR test merge. Local shallow-history cases accepted two evidenced
renames and an unchanged-name source-file move, and rejected an
unevidenced rename and a raw topic checkout. No live PR run has
verified the check yet. This is not a general callback or layout gate. Protected CI
is unchanged: it checks retail image hashes, the linked-C count floor
and selected required functions. During this review, each accepted
source batch also kept the same eligible C object list as its verified
parent.

## Optional review checks

| Area | Command | Meaning and limit |
| --- | --- | --- |
| Layout casts | `make source-layout-cast-audit` | The exact tagged line-payload pattern only. Both old atomic casts report in historical source; the typed reads and intentional sphere-bit copy do not. The named sector read resolved the last current hit without rewriting dispatch. Zero findings does not mean no raw layout casts remain. |
| RenderWare slots | `python tools/audit_rw_slots.py --details` | Five evidenced P4 device fields. Counts named direct calls, raw direct calls, depth reads, declarations and other refs separately. No macro expansion or indirect dataflow proof. |
| Name evidence | `python tools/audit_name_provenance.py BASE HEAD` | New/changed marked names keyed by address. Unchanged aliases and source-file moves stay quiet. The workflow uses `--check` only on pull requests; the report is still available locally. |
| Pragma reach | `python tools/audit_pragma_widening.py BASE HEAD` | Reports unchanged function bodies newly covered by a matched balanced bracket. Abstains on unsupported pragmas or ambiguous scope. Historical reverse of `5624fd4c9` reports two functions; forward narrowing reports none. The local full-history test is distinct from a shallow CI run. |
| Function identity | `python tools/audit_linked_addresses.py BASE_REPORT_DIR HEAD_REPORT_DIR` | Compares placement, verifier matches, and same-owner matching C linkage separately. Synthetic equal-count swaps exercise the check. Supply the two raw reports from each successful build; the usual aggregate CI artifact is not a substitute. No default CI enforcement or additional upload. |

## Review stop criteria and remaining work

This is a review checkpoint, not a claim that every P4 file meets every
P3FES source check. Keep a source change only when P4 evidence identifies
the exact contract, public checks pass, and the protected build preserves
the retail hashes and covered C functions without hiding regressions
behind aggregate counts. Use scoped function reports for changes that
could alter code generation or linkage. If the field, ABI or address is
still uncertain, or the scoped code differs without explanation, leave
the site unchanged and record what would prove it.

1. **Concrete source batches:** Keep using proven P4 layouts and real caller
   contracts. Remaining raw render-device sites are leads, not blanket
   replacements. The two raw near-depth uses need different evidence:
   `effParticle.c` conflicts with the game device enum header, while
   `hFadeTaskUpdate` uses an absolute reference and measured argument
   evaluation order. Prove header compatibility and scoped relocation/
   generated-code equivalence before rewriting either.
2. **Narrow review enforcement:** Keep layout, RenderWare and pragma
   checks advisory beyond their evidenced patterns. The tagged-line
   audit is not a general union-pun or pointer-type-laundering check.
   Before gating broader ABI or cast cases, require a proven mismatch
   and a legitimate SDK negative control. The PR name check still
   needs a live workflow run before treating local shallow-history
   coverage as CI verification.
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
