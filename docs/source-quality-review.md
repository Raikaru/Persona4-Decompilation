# First-party cleanup review

Megami-Decomps/p3fes-decomp [`8f0f075d`](https://github.com/Megami-Decomps/p3fes-decomp/tree/8f0f075d616733b597ab5577c535fd5c5cb136f7)
is the source-quality benchmark, not an instruction to reuse P3FES layouts,
compiler assumptions or project-wide completion numbers.

## Verified source checkpoint

The review stack changes **140 C files and 24 headers** relative to unchanged
`main` at [`124a0ce1`](https://github.com/Raikaru/Persona4-Decompilation/commit/124a0ce167084e106588bdfce8c41844fd7b8916).
The December 21 checkpoint was [`0a681b17`](https://github.com/Raikaru/Persona4-Decompilation/commit/0a681b17da9080d964d9e7bb962e30d9cc1ff13c).
Its [protected build](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50721803169)
preserved both retail checksums, 8,104 functions linked from C, and all 6,860
previously byte-exact first-party functions. The December 22 continuation
combines the separately verified components listed below. Its own protected
build must preserve those same results before this combined revision is
accepted. Nothing was merged into `main`.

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

## December 22 continuation

- [Source continuation](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51066724354):
  corrected the shadow restore declaration and scheduler state/work contracts;
  used the verified 256-byte primitive vertex buffer and typed state rows;
  shared SDK RenderWare enums; named 20 direct callback calls and three far
  depth reads; named the two packet condition reads and 20 message-window
  embedded boundaries.
- [Event/depth continuation](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51069329984):
  shared the proven 0x40 polygon-movie reader layout and three curated
  allocator names; named the remaining two direct near-depth reads and
  the paired far-depth read. The public name-evidence audit accepted all
  three allocator names. The directory names and word representations
  are intentionally retained.
- [Scheduler membership/name](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51069124269),
  [destroy callers](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51070660441)
  and [task pointer width](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51070465507):
  applied the genuine scheduler owner signatures to callers while preserving
  guest-word casts. The last trial uses a task pointer rather than a
  target-width `long` for name lookup and destruction.
- [CDVD handles](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51069629217):
  corrected 31 calls in seven C files to use existing owner declarations
  for load completion and destruction. No owner behavior changed.
- [Narrow render/packet recovery](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51070327275):
  typed the existing 64-byte vertex and 8-byte point rows, preserving
  relocation spelling, and used the named packet callback store while
  retaining its explicit ABI bridge and the original callback bodies.

Every linked component above passed both retail hashes, retained all 6,860
byte-exact first-party functions, 8,104 C placements and the same literal
eligible object list. Compared with the December 21 checkpoint, this
combined source tree changes 52 C files and six headers, reduces H011
declaration warnings from 2,226 to 2,176 (50 fewer), and reduces counted
raw direct render-device callback sites from 181 to 161. Counted raw direct
depth reads are 32, all far-depth. The census has other raw references and
is not an exhaustive pointer/dataflow audit.

## What runs automatically

Public CI runs canonical symbol validation, the first-party self-cast
macro check, source lint with its per-file/rule advisory budget, and the
test and config checks. On pull requests only, it also checks changed
first-party function names by comparing the exact target base to the
PR test merge. Local shallow-history cases accepted two evidenced
renames and an unchanged-name source-file move, and rejected an
unevidenced rename and a raw topic checkout. No live PR run has
verified the check yet. This is not a general callback or layout gate. Protected CI still checks retail image hashes, the linked-C count floor
and selected required functions. The build now reports public source
identifiers and a static first rejection reason when the count floor fails;
it does not change selection or print private compiled bytes. During this review, each accepted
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
   contracts. The two previously blocked direct near-depth sites now pass
   protected verification after the enum-header compatibility work.
   Remaining raw render-device sites are leads, not blanket replacements.
   In particular, the broad common-base rewrites of the primitive helpers
   still fail the exact CodeWarrior check; preserve the original slot
   relocations until a measured source spelling succeeds.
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

- **Broad render callback and packet-signature trials:** The unchanged-floor
  [diagnostic reproduction](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51068849214)
  identified 21 differing bytes in each of `PrimDrawRectangle` (0045DB40)
  and `PrimDrawFlatRectangle` (0045D6E0), and a four-byte oversize
  `btlColorBlendPacketUpdate` (001BA0E0). Those broad rewrites remain
  excluded; the narrower typed row and callback-store changes above
  passed separately. A host-only match did not establish target matching.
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
