# First-party cleanup review

Megami-Decomps/p3fes-decomp [`8f0f075d`](https://github.com/Megami-Decomps/p3fes-decomp/tree/8f0f075d616733b597ab5577c535fd5c5cb136f7)
is the source-quality benchmark, not an instruction to reuse P3FES layouts,
compiler assumptions or project-wide completion numbers.

## Verified source checkpoint

The review stack changes **606 C files and 489 headers** relative to unchanged
`main` at [`124a0ce1`](https://github.com/Raikaru/Persona4-Decompilation/commit/124a0ce167084e106588bdfce8c41844fd7b8916).
The December 21 checkpoint was [`0a681b17`](https://github.com/Raikaru/Persona4-Decompilation/commit/0a681b17da9080d964d9e7bb962e30d9cc1ff13c).
Its [protected build](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50721803169)
preserved both retail checksums, 8,104 functions linked from C, and all 6,860
previously byte-exact first-party functions. The December 22 [140-C-file, 24-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/7879312d08c8ea128769dcc80bd9ad04c639a9f3)
passed the [combined protected build](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51073223658)
with the same hashes, placements and matches. The subsequent [156-C-file, 26-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/56cf62cff71dea21e6c537f7edeb0e208d133d1f) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51076296561) with those same results. The [173-C-file, 30-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/1163c21024e7c9a17bf8d9b5e71a883268a99cf4) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51081055504), all 8,104 C placements and all 6,860 matches. The [174-C-file, 30-header script/map checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/2c98aa0c1c06e6a13b025c6c977e95897704a6a6) also passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51083582807) with the same results. The [190-C-file, 36-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/80a3e9a58409ba607905615eb7ed21ee243b1164) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51087655292) with the same results. The [198-C-file, 41-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/1a48aba6b68d630a96ad7da32c40314466915659) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51090131638) with the same retail results. The [210-C-file, 43-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/5d001079bd821ec239d792e7eb2ab1a3c3f3d267) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51094577921) with the same hashes, placements and matches. The [221-C-file, 46-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/0dbd6e31bbe149cedaf34023931213cd0d502400) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51096394458) with the same retail results. The [230-C-file, 48-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/fb9a6eafb6e73f0fc747d537efcefe2129e962fe) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51098750218) with the same retail results. The [246-C-file, 54-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/a5308c93807b246a05b64d1ef60a442e2f9156e3) also passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51102482398) with the same retail results. The [252-C-file, 57-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/5c82131bba4765ba6c11317850261db1df44b9aa) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51107038817) with the same retail results. The final owner-contract integration requires its own exact protected build before acceptance. Nothing was merged into `main`.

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
  three allocator names. The particle unit's public report retains its
  17 matching functions but remains incomplete/unlinked; the unchanged
  aggregate placement count does not prove an individual relocation. The directory names and word representations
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
eligible object list. Compared with the December 21 checkpoint, the verified 7879312
source tree changes 52 C files and six headers, reduces H011
declaration warnings from 2,226 to 2,176 (50 fewer), and reduces counted
raw direct render-device callback sites from 181 to 161. Counted raw direct
depth reads are 32, all far-depth. The census has other raw references and
is not an exhaustive pointer/dataflow audit.

### Additional continuation beyond the 140-file checkpoint

- [CDVD-II](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51072592656):
  seven more caller translation units reuse the existing load/destroy
  owner declarations, preserving 19 original call arguments and guest-word
  conversions. The movie-reader adaptation retains the already verified
  section-role declarations.
- [Field/render/directory](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51073649213):
  named six existing Camp/minimap reads and two isolated movie/list-box
  callbacks; repaired the 256-byte screen packet extent; aligned two
  curated boss sequence names; shared the directory and signed-word
  request lookup interfaces at 12 caller sites without changing the
  sentinel or result width.
- [Scene/path and fade](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51074172590):
  uses existing path count and three-point stride definitions at six
  sites, with two curated animation/sampling names and shared sampler
  declaration. The fade owner and seven callers use its authoritative
  transition signatures; callers still discard the results, and the
  status-query declarations remain untouched.

The verified 56cf62c tree changes 73 C files and nine headers from the December 21 review. Its H011 budget decreased from 2,176 to 2,156 (-20), with no other rule increase. Its raw callback census was 159 (35 named); directly counted raw depth reads were 32 far and no near. The scene/path and field/boss names were backed by provenance.

### Additional source contracts

- [Camp and render](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51076449568): names existing Persona menu grids and motion boundaries and the Skill record slots, IDs and cost bits; retains four isolated direct callback substitutions and one named far-depth read.
- [Audio transitions](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51077264446) and [audio playback](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51077644867): owner declarations and narrowly shared source/channel contracts; retain the exact legacy mt_misc.c translation unit after its rejected signature change. The initial trial lost seven C placements; mtMiscStopSoundChannel (00298190) had 38 normalized differing bytes. Do not silently substitute a new signed-halfword conversion at this site.
- [Queue and interrupt callbacks](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51078377688): type the actual text-list three-argument dispatcher and INTC handler; keep queue draw/release order and ignored interrupt channel. The public report is byte-identical to the 56cf62c report across all 1,309 units: itfMesManager remains complete/linked 85/85; field k_shadow remains incomplete/unlinked 2/2 matched. The opt-in callback-cast advisory now reports 15 leads across four functions in two files, not a defect or enforcement claim.


- [Field and flag queries](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51078821579): use the actual position-distance and material-user-data predicates and the existing datGetFlag signed-key/unsigned-result signature in predicate-only callers, preserving all tested conditions and casts.

The verified 1163c21 tree changes 94 C files and 13 headers since the
December 21 review. Its H011 budget is 2,135 (21 fewer than the verified
156-file checkpoint); raw direct callback calls are 155 (39 named)
and raw depth reads 31 far and zero near.

### Script and map layout boundaries

- [Script preview tasks](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51079715154): names nine evidenced task fields across 53 uses and seven size/offset checks; preserves filer ownership, phase transitions, preview coordinates, and packed position transport.
- [Map/window layouts](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51080332095): names 25 proven window, minimap and local-map offsets using existing P4 members and layout assertions; preserves raw byte-address and stride arithmetic and existing call operands.

These four changed C translation units retain the same H011 budget and
both individual protected runs preserved both hashes, 8,104 C placements
and 6,860 matches. The verified 2c98aa0 combined checkpoint changes 96 C files and 13 headers since December 21.

### Message, model, effect and event contracts

- [Message/model contracts](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51083784243): four actual message transition return types and model item-slot preparation return type; no changed call operands or discard behavior. Six fewer declaration warnings.
- [Effect, viewer, message and startup contracts](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51084537376): use existing geometry and TLP allocation extents, embedded node boundary, material/triangle/index strides; signed viewer handles and default list callback returns; startup return contracts for nLine and the clipper; named message selection, row and binding boundaries. Keeps existing byte-address arithmetic, argument representations and callback slots. Eight fewer declaration warnings.
- [Animation and event records](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51084613901): uses established material-animation and effect-helper allocation/stream/list extents and names the two previously opaque event record collections, with guards for size, following fields and parallel data/ID boundaries. Does not change movie binding, allocation ordering or field layouts.

All three components independently passed protected retail CI on the 1163c21 parent, preserving both hashes, 8,104 C placements, 6,860 exact matches and the same literal eligible object set. The verified 80a3e9a integrated tree changes 115 C files and 19 headers since December 21, with 2,121 H011 (-14 versus the 173-file checkpoint). The four component public report JSONs (script/map and the three source groups above) are byte-identical to the 1163c21 report.

### Battle result, field environment, texture and sequence contracts

- [Control/environment/result](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51087627421): three true return-only control queries (credits hold, font mode, exit-test), field environment and clump layout extents (existing matrix, camera, texture names, rain/fog records and allocation fields), and Result Simple queue, animation, adopted-bank, sprite and parent boundaries. Retains signed arithmetic, callbacks and repeated loads. Three fewer declaration warnings.
- [Texture/hero/sequence](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51087967345): actual texture-strip, crossfade and auxiliary memory-stream extents; removes incomplete hero task duplicate in favor of existing 0x74 BtlLogoWork allocation, preserving signed/unsigned aliases, embedded draw node, wipe/descriptor and bank representations; corrects an actual signed no-op sequence callback return. One fewer declaration warning.

Both independently passed protected retail verification. The exact combined Result Simple source was also compiled against both the pre-hero and current shared logo header; its whole assembly was identical at both optimization levels, with and without PIC (host evidence only). The combined review changes 123 C files and 24 headers since December 21, with 2,117 H011 (four fewer than the 190-file checkpoint, 109 fewer since December 21). The exact protected integration subsequently passed as 1a48aba.

### Additional effect, list, memory card and AI layouts

- [Effect track and SDK navigation state](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51090360777): names proven track/instance/primitive allocation and stream extents. Consolidates three duplicated menu views with the actual shared SDK list state, retaining the previous signed halfword versus full-width reads and scroll behavior.
- [Memory card and battle AI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51090716328): names proven card record, UI-table, header/checksum and circle-pool boundaries, preserving serialization and byte-sum order. Names candidate-array, embedded command work and weighted-table boundaries backed by actual producers and consumers; the command workspace is an overlay, not a separately allocated object.

- [Afterimage parser and listbox work](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51091575917): use established resource and runtime record extents, preserve byte-oriented variable command handling and signed iteration. Share the actual 0x22C entry and 0x190 listbox work representations across allocator and setter; preserve pointer-bit and byte aliases and existing embedded SDK list. The two listbox translation units also retain exact host assembly against the updated SDK list header.
- [Shared scheduler task layout](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51092221071): remove the duplicate owner declaration, name proven signed name and unsigned priority representations while preserving earlier signed legacy aliases, and use the existing 0x54 task size for allocation. Retain the original full-object byte-copy base (the copy condition is sensitive to the boundary). The owner and 33 other active consumers retain raw host assembly at both optimization levels; 26 consumers remain host compile blocked on both sides by pre-existing issues, with no new strict diagnostic multiset. The independent pinned target build verifies this source candidate but does not convert those host-blocked consumers into host-tested units.

All four components passed exact protected verification with the same retail hashes, 8,104 C placements and 6,860 exact functions. The verified 210-file checkpoint changes 137 C files and 27 headers since December 21, retaining the 2,117 H011 ceiling.

### Sprite, calendar, pad and item-list layout boundaries

- [Sprite/calendar/pad](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51093879355): names actual sprite record/animation allocations and alpha offset, uses the actual full calendar contour producer/consumer payload and Nmlist tail/prev backing, and replaces actual input-record allocation/stride constants with the proven 0x4A record extent. The shared scene header removed only four contour declarations; other consumers retain identical preprocessed source apart from those unused declarations. Three remain host-compile blocked by existing errors. The exact protected-green task header and the pad/owner source were also compiled together with identical whole host assembly; this combined candidate still needs its own target proof.
- [Item/roster, ChkMem and TMX](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51094384309): share actual item-list constructor/rebuild work, preserve paired/compact indexing, name roster record/availability boundaries, use the verified 0x18 allocation header and fixed alignment reserve, and tie actual TMX payload offsets to its established header. Whole host assembly was preserved, including the roster change applied onto the item-list source. No altered input, menu, allocation-lock or texture behavior is claimed.

Both components and their 0dbd6e3 integration passed protected target checks with the same hashes, C placements and matching functions. That verified tree changes 149 C files and 30 headers relative to December 21, with an unchanged H011 budget of 2,117.

### Directory, enemy, fusion work and camera pose

- [Directory/enemy/fusion-ball](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51095304345): consolidates actual 0x81094 filer allocation, update and result-poll structures while retaining signed path aliases and existing browsing behavior. Names enemy table and complete encounter record extents, and actual fusion-ball quad packet, vertex and slot state boundaries without changing byte-base address math.
- [Movie/card/camera](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51096127784): names polygon movie and reader allocations, memory-accounting sizes and section strides; uses established fusion-card work, slot, loader and bank extents and the actual local full-layout prototype. Shares the P4 camera pose/rotation/blend/plane-point types and real frame-builder declarations across seven active source units, following the shared-pose approach of P3FES but not importing a P3 layout. All seven P4 translation units retained measured full host assembly across four builds with existing baseline declaration conflicts handled symmetrically in host-only proof. Actual target build confirms the source component, not arbitrary name or layout transfer.

The two independently verified components preserve the actual eligible-object list, both retail hashes, 8,104 C placements and 6,860 matches. The verified 230-file integration changes 160 C files and 32 headers since December 21, with unchanged H011 2,117.

### Event, Persona, audio, font and battle/menu contracts

- [Event/Persona/dispatch/cue/font](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51097668536): names proven event/effect resource work, Persona record strides and real font glyph/text run local views. Four individually isolated device dispatches now use established P4 named fields, with original state-table bases and other raw calls retained. Two real area-audio owner returns are centralized across three actual callers; arguments and discarded results are unchanged. The font changes do not widen shared pointer fields or change the rank-up path. Three fewer H011 warnings.
- [Date/battle/menu](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51098248761): one private actual dated-item record shared by calendar lookup/update and script display, preserving signed/unsigned column interpretation. The category task APIs and model-effect success query use the actual owner returns, with allocation size tied to the proven task work. Three further font/debug/menu calls name isolated RenderWare dispatch fields; the earlier state calls in the same function and broad alias rewrites are retained. Two fewer H011 warnings.

- [Weather and afterimage commands](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51099197769): names actual field scene ID, board-template and primary/secondary weather task ownership boundaries. Shares the actual 0x20 afterimage command work among allocation, interpreter and renderer; preserves the old integer guest address aliases and pointer representations without modifying unrelated runtime or queue layouts. No native-width compatibility claim.

- [Area audio follow-up](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51099651843): two more verified calls use the original accepted area-audio header; the existing resource header requires the same host-language extension for both preflight inputs, and actual target layout remains unchanged. Two fewer declaration warnings.
- [Text texture slots](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51099826377): share the actual 0x110 texture-load slot between the owner and Shuffle face, and name established wipe/portrait/label embedding boundaries. Retain integer handles, actual texture pointer field and old address transport.

- [Field-event flag contract](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51099955750): replaces implicit/multiple declarations with the proven existing flag API; all sixteen actual calls compare its Boolean result, with arguments and body unchanged. The old host TU cannot compile due to the declaration conflict, so this is explicitly a scoped **target-only** proof. Its candidate report is byte-identical to the prior aggregate report and the complete C-linked field-event unit retains all 26 functions and 18,784 matching code bytes.

These independently verified components preserve both retail hashes, 8,104 C placements and all 6,860 previously exact functions. The integrated candidate changes 179 C files and 38 headers since December 21, with 2,110 H011. The directly counted RenderWare calls now comprise 148 raw [0] calls and 46 named calls, with 31 direct raw far-depth reads and zero direct raw near reads. Other raw references are not counted as direct dispatch. That exact integrated checkpoint passed protected CI (linked above).

### Board, formation, fusion-event and Camp owner contracts

- [Board and formation](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51101762336): name the actual live/saved field grid, encounter and reveal-table extents; use the signed board save/restore owner declarations. Share the battle attachment lifetime owner (0x68-byte prefix and handle tail) rather than incomplete local mirrors. Preserve raw word transport and existing handle/free order. Two fewer H011 warnings. The complete board units retain 65 linked functions and 29,536 byte-exact code bytes; the aggregate public report is byte-identical to the prior report.
- [Fusion event, Camp and primitive dispatch](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51103191127): share the actual 0x14 event work layout, including reader/task fields and signed index, but leave the disputed separate scene constructor return unchanged. Name equipment and skill menu motion/row/record strides and work extents, add the existing equipment mode forward declaration, and preserve the existing word transport, shifts and ordering. Name three isolated primitive callbacks (party gauge and two Shuffle Time sites), retaining all other raw slot/base relocations.

Both components separately passed protected retail CI with both hashes, 8,104 C placements and 6,860 exact first-party functions. This combined candidate changes 190 C files and 41 headers since December 21 and has 2,108 H011 warnings (118 fewer than December 21). The sixteen changed C/header paths match their individually verified component contents exactly. The direct device-slot census now records 145 raw [0] calls and 49 named direct calls; 31 raw far-depth reads, zero raw near-depth reads and 215 other references remain unchanged. The combined [protected build](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51107038817) passed with the same retail hashes, C placements and matching functions.

### Final scoped owner-contract continuation

- [Cut-in request, minimap and rendering owner trial](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51107326492): share the actual ten-byte request copied by both cut-in packet creators, preserving unsigned character-ID transport, uninitialized unused fields, and the byte-buffer API; do not convert larger or conflicting callers. Name the actual minimap work allocation extents, visibility bitmap and cell-quad boundaries, and use the proven reveal predicate declaration. Retain all original index, pointer and bit-word transports and leave the uncertain neighbor and board contracts alone. Name the existing debug-draw work extents and member handoffs, clump bucket/list/material-info boundaries, and battle-only effect allocation prefix and hook-table stride. Whole-file host comparisons are exact; the affected complete baseline units contain 145 linked functions and 52,400 matching code bytes. The incomplete battle-only effect unit has two matching functions (592 bytes) but is not C-linked as a unit, so aggregate target results cannot prove it individually linked.

The standalone owner trial passed both retail hashes, all 8,104 C placements and 6,860 matching first-party functions. Its public aggregate report is byte-identical to the baseline report, including the complete linked units and incomplete effect unit described above. This combined candidate changes 196 C files and 43 headers since December 21. All eleven added/changed C/header paths are byte-identical to the independently protected-green owner trial. Local source-quality checks passed (2,108 H011 advisories, zero errors), and 941 tests ran with 25 skips and no failures. Its exact protected build is still required.

### December 25 source completion pass

The original CodeWarrior compiler and user-provided retail ELF are now
available for private local target verification. This permits measured
source trials before the full protected build. Exact scoped object-window
matching remains separate from whole-image linkage and hash verification.

- [Fishing stack and forwarded returns](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51722631713):
  the earlier five mismatching stack displacements were the request-size
  output argument, not the model-position argument. The actual 16-byte
  record contains three position floats and that independent output word.
  The replacement preserves the 64-bit XY transport, Z store, all five
  call sites, and the existing slot-specific Y adjustment. The isolated
  actual-function sanitizer witness no longer overflows the old scalar.
  Explicitly return the proven forwarded results of mdlEffectIsActive and
  fclCombineEventSceneCreate; their actual retail paths leave those results
  unmodified. Local CodeWarrior matched all 59 functions in the affected
  units and the protected build retained both hashes, 8,104 C placements and
  6,860 exact first-party functions.
- [Battle packet owner](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51722252602):
  use the actual shared packet header and condition layout and the genuine
  allocation owner argument contract. The 46 scoped local functions and
  protected build remained exact.
- [The protected-green CDVD, primitive and Shop component](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51723488084) corrects device pointer/registration contracts, the previously rejected rectangle state transport, and actual message-window arguments and results.
- [The repaired protected-green battle, field, Camp, audio and renderer component](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51724340119) repairs actual packet lifecycle
  return types, cut-in request prefix and legacy larger frame storage,
  Camp menu ownership and declarations, rank-up pools, field/camera
  declarations, field shadow and VU-dependent allocation extents, audio
  slot owner records, CDVD registration and shop message calls, and
  primitive state/vertex submission. The combined integration must pass
  its own protected build; an earlier field predicate header trial missed
  a shared header consumer and was corrected to use the actual local
  matrix tag with all affected consumers checked. The repaired local transitive verification matched all 3,503 first-party functions in 310 affected translation units, and protected CI retained both hashes, 8,104 C placements and 6,860 matches.

### December 25 follow-up owner pass

The first December 25 consolidated checkpoint is [277 C files and 72 headers](https://github.com/Raikaru/Persona4-Decompilation/commit/a2017fa9cc2b36680af50faae156ed997bc849df). Its [protected build](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51725291904) preserved both retail hashes, 8,104 C placements and all 6,860 previously matching first-party functions.

The follow-up preserves the actual CMM storage fix while aligning its
remaining real lookup, allocator, task, Persona/data, model, flag and
sequence interfaces. Its CMM declaration advisory count fell from 37 to
one: the remaining calendar extra-argument expression is retained after
measured target drift. Other task and fusion-event wrappers explicitly
return proven task handles, with actual caller representations preserved.

This batch also consolidates packet lifecycle callback ownership and the
larger cut-in request's actual frame extent, audio reset/transition and
file/decoder state, field root and camera query contracts, CDVD cache
records and request registration, the Shop item gate, and the renderer's
directly addressed device slots. Old signed-word/unsigned-pointer
transport is retained where target lowering is sensitive. Scoped local
verification matched 2,272 first-party functions in the changed units
(plus one matching vendor function and two unchanged ASM windows).
A recursive affected-header consumer check then matched all 4,794
first-party functions in 415 default-compiler units (one vendor match
and three unchanged ASM windows); no other compiler was excluded from
that selected scope. Local source-quality and 941 tests passed.
The consolidated source still requires its own protected build.

A same-scope scratch comparison using the active P3FES prototype parser on
707 clean preprocessed P4 units (28 warning units excluded from 735)
finds 974 owner-defined functions with 2,391 disagreeing declaration
sites, compared with 1,083 and 2,626 at the December 22 checkpoint.
No owner gained disagreement sites. This is a directional measurement,
not the P3FES curated baseline: the rule populations and reviewed
allowances differ, and the remaining sites include genuine unresolved
interfaces as well as measured target-sensitive representations.

### Shared debug-site owner contracts

The [324-C-file, 79-header consolidated checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/8f0991b87ac2d7cd7a84ae66ccd08f4a61a0d104) passed [protected retail CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51726255408), preserving both hashes and all previously matching and linked functions.

The two actual debug-site functions consume the source-file pointer and
line number, and the retail owners are empty stubs. One narrow shared
header now replaces 252 duplicative declarations in 167 active source
files, including 220 discrepant pointer/line declarations. Adopt the
const source-file pointer and signed line type only for the established
two-argument call shape. Unprototyped or ambiguous callers were left
unchanged. No call argument or emitted function body was rewritten.
Exact local target verification matched all 3,455 affected first-party
functions, with identical report rows apart from source line positions.
All 167 source bytes were compared to the tested patch manifest on the
consolidated parent. The lexical advisory budget remains unchanged.

The same preprocessed comparable subset (707 clean units) now has
2,211 disagreeing sites, down from 2,626 at the December 22 checkpoint
(415 fewer, or 15.8%). There are 974 conflicting owner names, down from
1,083. No owner acquired additional disagreements. This is not a direct
comparison with P3FES's curated 148-owner/190-site baseline, whose
reviewed allowances and source population differ. Actual transport and
compiler constraints still need individual review. This candidate's full
protected retail build is required before acceptance.

### Further canonical owner completion pass

The [380-C-file, 80-header debug-site checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/c12563cd4c683c7607a6f2edbed3a7aa22c51879) passed [protected retail CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51727696880) with both hashes, prior matching functions and C placements intact.

This pass aligns actual owner declarations and real callers across
scheduler lookup/destruction, camera access, CDVD request lookup and
lifecycle operations, battle health/status/death queries, primitive
queue operations, calendar/data and message APIs, and the actual
time-track argument widths. It also recovers task and raster results
from measured retail return paths, including window, calendar, field,
event and model task constructors and font advance results.
The mixed promoted forwarding wrappers retain their existing ASM
fallback ownership and all prior match statuses; no missing body was
invented. A vendor EE-GCC case with unavailable local compiler proof
is not promoted.

The renderer now has no straightforward raw device direct-call or
raw depth access in the bounded P4 census. It uses 151 named member
calls, 49 explicitly typed independent slot calls, 75 named depth
references and one named far-depth address capture. The 196 remaining
other raw references are callback/base-table transports; they are
not 196 additional direct untyped calls. Known heterogeneous or
scheduling-sensitive transports remain when an exact replacement
has not been proven.

This combined candidate locally matched all 4,669 first-party functions
in 286 affected default-compiler translation units, with 228 vendor
matches and 501 unchanged ASM windows. Source-quality recorded zero
errors; the local test suite passed. Protected whole-program
verification is still required.

For the same 707 clean preprocessed comparison units, disagreeing
declarations are down from 2,626 to 1,865 (761 fewer, 29.0%),
and conflicting owner names from 1,083 to 953. No new owner acquired
disagreements. The direct return-reader subset decreased from 24 hard
leads to two; one is allocator caller-retained state, not an actual
result contract, and the other remains a vendor compiler-proof case.
Three conservative leads remain. Raw-pattern counts are mixed because
canonical typed interfaces need explicit guest-word transport in some
routines; a lexical cast hit is not automatically a design defect.
This is substantial measured source progress, not a claim that the
full P3FES curated quality baseline has been reached.

### Shared object and remaining owner records

The [473-C-file, 90-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/4ae38a05265611779d601e5d8d7dd54e98fe4d65) passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51728572623) with both hashes and all existing C placements and matches intact.

This pass removes the giant battle-action translation unit's local
packet timing mirror in favor of the proven 0x90 allocated packet
owner. Explicit signed views preserve the original load, store and
timing interpretation, including the measured target-sensitive
cases. Twenty-two byte offsets become actual named packet fields.
It also shares the field encounter-object table (eight 0x168-byte
records, with a 0x150 placement record and actual position/marker
fields), the object-particle direction records, the CDVD 0x364
request node, 0x100 archive header and eight-byte Sofdec worker queue.
Duplicate partial drawing, panel, model and choice layouts in the
fusion UI are replaced by the actual owner records and named
bounds/strides. Do not infer larger Sofdec layouts are identical.

The CMM source now uses the actual 28-byte weekday table aggregate and
single-argument weekday getter; no fabricated extra argument is needed.
The entire CMM unit matches all 51 marked functions, compiles at both
host optimization levels, and has no remaining H011 declaration finding.
Other owner families in this pass include actual scheduler/camera
interfaces, battle skill/maximum-HP/quaternion queries, Maestro state,
and the known primitive/vector/model function call contracts.
Known target-sensitive width/arity changes remain where the exact
retail compiler rejected them.

The combined local transitive check matched all 3,389 first-party
functions across 183 affected default-compiler units, with no errors.
The initial whole-image trial exposed a newly unresolved direct camera
callee whose normalized instruction bytes matched. The repaired source
restores the original explicit guest-word cast and actual camera symbol.
The scoped relocation comparison checks that no new unknown global
relocation symbol was introduced. All 33,855 direct target relocations
resolve to the correct retail addresses; byte matching alone is not
sufficient.
The same 707-unit comparative prototype check now has 948 conflicting
owner names and 1,760 disagreeing sites (866 fewer than 2,626, or 33.0%).
No new owner or increased disagreement count was introduced. Hard
direct return-reader leads remain two, with the same caveats; raw
offset/dereference findings decreased while some typed guest-transport
casts increased. This is a meaningful source cleanup, not yet the
curated P3FES quality baseline. The [repaired 488-C-file and 106-header
checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/a053643028317ac2c9b601c6c3a86502a03a632c)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51730764572)
with both retail hashes, all 8,104 C placements and all 6,860 exact
first-party matches, and an unchanged literal eligible list.

### Residual canonical interface pass

The [512-C-file, 134-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/4e2c2c36abb75424f521f488e1d74fe9ef22a8dc)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51731647756)
with both retail hashes, all 8,104 C placements, all 6,860 exact
first-party matches and the unchanged literal eligible list.

A further source-only pass aligns actual sprite resource lookup,
scene resource return views, filer request/complete APIs and the
kind-seven schema pointer, date/time getters, result-discarding
declarations and the actual void sequence-create owner. It also
aligns remaining battle health/status/movement queries, model
lifetime and matrix/render submission, and owner-backed UI list,
radar, party-ID, font and Persona-record interfaces. The original
retail guest-word/pointer representations and old narrow promotions
are made explicit where required. Heterogeneous predicate
callbacks, unprototyped cases and rejected narrow-width variants
are not rewritten by broad casts.

The merged changes (181 C files and 29 headers relative to the
prior layout checkpoint) locally match all 3,786 first-party
functions across 184 impacted default-compiler units. The corrected
layout-control and candidate relocation reports are identical across
this entire scope, including all 36,259 direct target relocations,
with zero unknown or incorrectly resolved targets. All local
source-quality checks and 941 tests pass; no errors. The same
preprocessed comparison has 884 owner names with disagreements and
1,496 disagreeing declaration sites, down from 1,083/2,626 at
December 22 (1,130 fewer sites, or 43.0%). No new mismatched
owner or increased disagreement count was introduced. The exact
protected whole-image build remains required for this candidate.

The remaining task/camera, narrow-ID/return, primitive payload,
resource, script and heterogeneous callback leads require further
owner/caller or target proof. Measured rejected spellings remain
distinct from unreviewed leads. This is not a claim of complete
P3FES source-quality parity.

### Combined remaining canonical owner pass

The [522-C-file, 160-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/660b5fe95632e3c70da70ab5e37a873e9a980925)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51732812582)
with both retail hashes, all 8,104 C placements and 6,860
first-party exact matches, and the same literal eligible list.

The next pass integrates the proven field, nonbattle discarded-result,
script, battle, rendering and UI owner corrections. It uses real P4
callback, task-state and membership, scene, primitive queue, sprite
node, calendar flags, glyph/font, model, matrix, item-shop and Camp
contracts, explicitly retaining signed narrow promotions and guest-word
transport where required. Three legacy implicit task-membership calls
now pass the actual incoming task; the verified AI state temporary uses
the real signed word. The actual two-float by-value line-draw input is
shared with layout-identical local types. The distinct Persona caller
ABI and item-shop four-argument sprite call are not silently coerced.
The active matrix multiply provider uses the SDK-correct pointer
prototype, with its actual 124-byte VU body untouched and exact. The
remaining HP/MaxHP effect call sites preserve their explicit mask; the
previously rejected narrow-width source spellings are not promoted.

The combined default-compiler scope contains 232 translation units.
Both full controls and candidate match all 3,792 first-party functions
and 29 vendor functions; ten existing ASM windows retain their status.
The complete 3,831-row reports agree on function addresses, sizes,
windows, results and normalized differences. The only relocation changes
are thirteen compiler-local label renumberings with identical recorded
targets; all 32,321 direct relocations on each side resolve to
the correct retail addresses, with zero unknown or incorrect targets.
No alternate compiler was excluded from this affected scope. Local
source-quality and 941 tests pass, with 22 environment-dependent skips.
The exact protected whole-image build is required before acceptance.

On the same 707 clean preprocessed units, 838 owner names and 1,240
disagreeing declaration sites remain, versus 1,083 and 2,626 on December
22: 1,386 fewer sites (52.8%), and 245 fewer owners, without introducing
any new owner disagreements or increasing an existing owner's count.
The lexical first-party advisory count is 1,305 H011, down from 2,108
at the December 22 review, with zero errors. Raw offsets and some
ABI-facing declarations still need separate proof; the comparable
parser measures disagreement, not correctness. P3FES's independently
curated 148-owner/190-site baseline is not equivalent to this measure.
Do not copy layout, typedef or ABI assumptions merely to remove a warning.

### Additional evidence-backed data, battle and middleware interfaces

The [531-C-file, 178-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/aed578d0d18a453f299798cf0efd2b691835c1ab)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51733613273),
with both retail hashes, all 8,104 placements, 6,860 exact first-party
matches and the unchanged literal eligible list.

This pass shares actual model and attached-child owner pointers,
screen-color four-byte reads, tree flush and track-path parameters,
full-matrix pitch queries, Tn table and stream texture contracts,
event node allocation, list-node release, CDVD file existence and
material data queries. It corrects time-slot, calendar range, party
and equipped IDs, and Persona-level return transport. Natural
unsigned-halfword consumption preserves the retail instruction shape
where forcing an older signed-word declaration did not. It also
shares real SP, maximum-SP, buff/status, unit-motion and camera
animation owners. Measured width-sensitive motion and SP call sites
remain unchanged, along with the separately rejected scene resource
interface variants. No broader generic casts or callback coercion
were adopted.

The combined default-compiler scope contains 95 affected translation
units and 2,511 first-party functions, all exact on both control and
candidate. All result metadata matches apart from two compiler-local
label renumberings with unchanged relocation targets. All 14,377 direct
relocations resolve correctly on each side, with no unknown or wrong
targets. Public source-quality checks and 941 tests pass (22 local
skips). The protected whole-image build remains required.

The same 707 clean preprocessed comparison units now show 820 owner
names with disagreements and 1,152 declaration sites, down from
1,083/2,626 on December 22 (1,474 fewer sites, or 56.1%). No new
owner or increased disagreement count was introduced compared with
either December 22 or the prior checkpoint. The separate first-party
lexical H011 count is 1,240, with zero errors. These measures identify
where further evidence is needed; they do not establish P3FES parity.

### Model, lifetime, UI and data owner continuation

The [556-C-file, 210-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/7ad0b4c1570b056187eb0abe8bd4512f32f9ae7a)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51734685027),
with both retail hashes, all 8,104 C placements, all 6,860 exact
first-party matches and the same literal eligible list.

Additional source corrections align matrix roll, model/effect lifetime
and track owners, scalar animation keys, true field/list/material
contracts, TLP descriptors, audio transition and resource state,
actual AI work and battle packet factories, target projection and
genus selection, font/list lifetimes and message slots, tween results,
calendar and CMM names, and script data setters. One duplicate material
query header is removed after consolidating its declarations and
consumers; one unused stale declaration in an unmarked promoted file
is removed rather than raising a per-file advisory allowance. Target
proof retains the previous angle-first VU caller, legacy narrow scene
resource/audio/date/experience cases and RandomBelow variants where
instruction bytes or relocation metadata differed.

Full control and candidate checks cover 196 active affected default-
compiler translation units and all 3,648 first-party functions match.
The complete matching metadata agrees except 23 compiler-local label
renumberings with unchanged relocation targets. All 33,828 direct
relocations resolve correctly on each side, zero unknown or wrong.
Local public source-quality and test checks pass. The protected retail
image build remains required. The narrow existing plausibility audit
reports zero literal-offset or equivalent-layout cast sites, but 15
erased-callback cast review sites remain; the bound is not a general
source correctness proof. The bounded RenderWare slot census continues
to show zero straightforward raw direct or raw depth uses (145 and
31 respectively at December 22); raw declaration/address transports
are not counted as direct calls.

Compared to December 22, the same 707 parsed/preprocessed units now
contain 782 conflicting owner names and 1,002 disagreeing declaration
sites, down from 1,083/2,626 (1,624 fewer sites, or 61.8%). No new
owner disagreements and no increases in surviving owner counts were
introduced relative to either earlier checkpoint. The separate lexical
H011 count is 1,131 and there are zero errors. Most remaining owner
groups now have one or two sites, and the larger groups include several
concretely measured compiler-sensitive cases. Avoid claiming parity
from these counts or changing unproved ABI cases to satisfy a parser.

### Proven singleton and smaller owner groups

The [561-C-file, 248-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/d447cf46045d5a2de177de0a6041b0d0e916d925)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51735684571)
with both retail hashes, 8,104 C placements, all 6,860 exact first-party
matches and an unchanged literal eligible list.

The next pass aligns typed renderer vector/frame/color aggregates,
primitive line/axis/quad paths, sprite measurements, model/effect
translation, pose, lifetime and layer owners, pool/resource and
audio-stream contracts, field task records, calendar/current-date
and saved data, and actual sprite/font style calls. Narrow return
and argument transport remains where the compiler or real ABI
requires it. The extra packet condition callback is now declared
as the dispatcher's actual signed-word predicate and assigned
directly: its only producer returns boolean zero/one, and no
direct consumer needs the previous narrow type.

The remaining fourteen field callback-cast advisory sites are not
mechanically suppressed. Their actual primitive-queue slots hold
erased callback addresses, and retail dispatch passes the bucket
address, stored context word and callback self address. Producers
have heterogeneous argument use, including zero-, two- and
three-argument callbacks. The storage's inaccurate two-argument
function-pointer view is corrected to raw address storage, and the
actual three-argument dispatcher type and evidence are recorded.
No dual-view union, wrapper or behavioral change is introduced.

The full affected scope is 177 default-compiler translation units
and 3,749 exact first-party functions on both baseline and candidate.
All result rows and relocation metadata agree except source-line
positions; all 35,531 direct relocations resolve to the correct
retail targets on each side, zero unknown/wrong. Public source
quality and 941 tests pass with 22 local skips. The full protected
retail-image build is required before acceptance.

Same-scope preprocessed comparison now has 727 conflicting owner
names and 893 disagreeing declaration sites, down from 1,083 and
2,626 in December 22 (1,733 fewer sites, or 66.0%). There are no
new or increased owner disagreements relative to the prior or
December 22 checkpoint. The separate H011 lexical count is 1,042
with zero errors; the narrow self-cast-macro gate is clean. The
remaining clusters include measured target-sensitive width, callback
and arity cases as well as unproved singletons. Presence of an
identical machine-code result is not license to use semantically
false types or a dual view.

### Smaller owner families and measured queue extents

The [577-C-file, 293-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/8b94ec8d8cddd42cfe21b544055ae84d8cc113e7)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51737110473)
with both retail hashes, 8,104 C placements, 6,860 exact first-party
matches and unchanged literal eligible object list.

The broad continuation covers genuine effect/placement/queue and model
owner contracts, camera/boss/audio packet factories, unit and actor
state, field resource/object/task queries, data/calendar/CMM and
script records, real UI message state and list creation, and
middleware memory/resource/stream helpers. The common 0x30 primitive
queue allocation, batch extent and clear size are sourced from the
actual owner and measured packet prefix. No new dual-view records
are needed. The remaining field callback review sites retain the
previously documented heterogeneous dispatch semantics.

A first candidate's shared flat-triangle declaration moved the preexisting
volatile qualifier into a header, which would grow a per-file advisory
budget. Natural nonvolatile spellings differed by 43 bytes and the
closest measured scoped alternative still differed by four. The entire
new flat-triangle family is therefore withheld, including the new header;
the historical owner and its existing measured allowance are preserved.
The finder provider's actual BtlAction return pointer is shared with
explicit caller result views, but the measured selector argument
width and legacy unprototyped transport are retained. An unused
shadowed declaration is removed. No advisory ceiling was increased
to accommodate either trial.

After these corrections, full control and candidate checks cover 152
affected default-compiler units and all 3,382 first-party functions
match. Complete report metadata differs only in 49 compiler-local label
renumberings with the same targets; 31,196 direct relocations each
resolve with zero unknown or wrong targets. Source quality and 941
local tests pass (22 skips); full protected CI remains required.

The same 707 clean comparable preprocessed units contain 619 owner
names with disagreements and 747 disagreeing declaration sites,
versus 1,083/2,626 in December 22 (1,879 fewer sites, or 71.6%).
There are no new or increased owner disagreements relative to the
previous or December 22 checkpoint. Lexical H011 is 923, with zero
errors and the original single historical H001 allowance. The raw
lexical subset is only a triage measure: explicit typed guest casts
can increase while actual owner declarations improve. Further honest
layout recovery and target-sensitive singleton review remain distinct
from declaration cleanup. Do not treat these reduced counts as proof
of full P3FES parity.

### Named existing record members and further actual owner contracts

The [583-C-file, 333-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/a0e9201717a62f16b717a4723ff6121fc9b8995a)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51738155840)
with both retail hashes, 8,104 C placements, all 6,860 exact first-party
matches and the unchanged literal eligible list.

This source continuation names 26 battle action command-record, candidate
and hit-row offsets/strides and the proven lower fusion clip slot.
It names 35 field resource, saved-light, queue, destination, chaser
and patrol fields and extents, while retaining the existing byte
bases and signed/guest-word widths. The model/flash pass likewise
uses actual previously proved dispatch, layer, attachment, allocation,
motion, range and vertex-buffer fields and extents. Direct typed
access trials that altered scheduling or relocation metadata were
withheld rather than forced; retain the offset-based named MEMBER
view in those cases. The data pass uses actual Persona byte-stat
member stores and existing portrait/entry owner contracts. It also
shares further battle state, flag/packet, render matrix and motion,
font/camp/card sprite, event/model and resource loader interfaces.
Two overlapping old local battle declarations initially obscured
the now-shared actual type in the merged candidate; removing those
redundant declarations restored exact compilation of all 48 affected
functions.

The complete affected scope covers 157 default-compiler first-party
translation units and 2,876 exact functions. Both control and final
candidate preserve all report metadata apart from two compiler-local
label renumberings with identical targets. All 30,312 direct
relocations on each side resolve to correct retail addresses, zero
unknown/wrong. Source-quality and 941 local tests pass (22 skips),
with both exact protected retail hashes still required on this
combined checkpoint.

The same 707 clean preprocessed units now show 524 conflicting owner
names and 642 disagreement sites, versus 1,083/2,626 in December 22
(1,984 fewer sites, or 75.6%). No owner acquired a new or increased
disagreement vs either the previous checkpoint or December 22. The
lexical H011 budget is 869, with zero errors and no raised allowance.
The same raw subset counts 938 numeric offset sites and 2,494 sum-
dereference sites versus 946/2,557 at December 22. Typed guest bridges
remain explicitly counted as casts; raw-pattern totals cannot establish
correctness on their own. Remaining measured width/arity/layout cases
and other individual source review leads are not represented as
P3FES parity.

### Existing record layouts and scoped measured optimization regions

The [594-C-file, 383-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/1c09bcd384012996278f39f01119cdbb3a252024)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51739950018),
with both retail hashes, 8,104 C placements, 6,860 exact first-party
matches and the unchanged literal eligible list.

The next pass unifies real model/effect queue and geometry owner
shapes, existing Camp selection/background/motion records and
calendar prompt state, the true nearby field selection record, named
scene/event work members, actual audio slot aliases and explicit
relocation-preserving accesses, and shared filer producer/worker
request fields backed by compile-time offset and extent assertions.
It also aligns further battle action/formation/camera and effect
owners, UI draw/callback and actual two-float position records,
script/calendar interfaces and transition helpers. Compiler-sensitive
width, callback, direct field, scene and audio rebase cases remain
where measured alternatives differed. Two legacy skill-draw declarations
now share the actual same two-float position record rather than
introduce a nominal layout duplicate.

Twenty-two measured loop-invariant optimization on/off pairs
in sixteen first-party source files are given explicit push/pop
scopes. The options in each actual region remain the same; no measured
optimization was deleted or artificially widened. All 572 functions
in that standalone scope match, with equal complete report rows,
1,750 correctly resolved direct relocations, and the scoped H003
advisory count falls from 26 to 9.

The combined final scope is 147 affected default-compiler TUs and
3,481 exact first-party functions on both sides. All proof metadata
matches except 24 compiler-local label renumberings with equal
relocation targets. Each side resolves all 32,033 direct relocations
with zero unknown or incorrect targets. The source-quality gate and
941 local tests pass (22 skips). Full protected retail CI remains
required. The same 707 clean comparable units now show 447 conflicting
owner names and 548 declaration disagreements, versus 1,083/2,626
in December 22 (2,078 fewer sites, or 79.1%). No new or increased
owner disagreement exists relative to either previous checkpoint
or December 22. The separate lexical source count remains 814 H011,
195 H003, one historical H001, zero errors, and no raised advisory
budget. Retain measured source limitations rather than claiming
full curated P3FES parity from these directional counts.

### Real shared records and packet callback ownership

The [600-C-file, 397-header checkpoint](https://github.com/Raikaru/Persona4-Decompilation/commit/fb4eb8ec83233441bb876334edd0691d1600858e)
passed [protected CI](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51740664492)
with both retail hashes, 8,104 C placements, all 6,860 exact first-party
matches and the same literal eligible list.

This source continuation standardizes the actual allocated effect-list
head, 0x14 node,0x10 primary payload, separate eight-byte wrapper and
secondary payload with reference count. Model attachments and effect
fields share those real types. The owner-path natural typed locals
replace duplicate SceneRoot/Code48 initial layout records using verified
allocation extents; tested old traversal declarations with target drift
are not silently rewritten. Actual 0x750 field-unit records and
0x150 placement subobjects now name 51 previously numeric accesses.
The producer's 14-byte Persona metadata row is shared across five
previous partial definitions; full DatPersonaRecord replaces an
incomplete prefix on level and display paths. Real CMM month/fishing
records and 48-byte save-cache entries use measured extents and actual
owner fields; direct access variants changing address order are
withheld.

The actual 0x2C SDK sprite sample previously duplicated in six TUs,
0x14 Camp/Persona/Radar grid record, 0xA graph-bar shape, 0x21C Font
raster entry and 0x18 Font cache are shared with verified actual
producers/consumers. Named offset access retains the original byte
and word memory behavior where ordinary typed loads retimed the code.
SDK sound slots retain original absolute interior relocation symbols,
with 23 owner-backed field names and 22 offset assertions. These are
real recovered records rather than arbitrary inferred views.

The packet registration pass aligns 25 actual callback definitions
with the proven dispatcher signatures (17 word-result update and
eight void init/destroy), removing 28 redundant local declarations
and 11 explicit function-pointer casts. The dispatcher checks update
result against zero; existing internal arithmetic and signed result
computation remain unchanged. Heterogeneous callback families previously
proved as erased dispatch are not modified.

The aggregate default-compiler scope is 109 affected translation
units and 1,938 exact first-party functions in both control and
candidate. All non-line result fields and full relocation records
are identical; all 10,184 direct relocations resolve to the correct
target on each side, with zero unknown/wrong. Public source-quality
and 941 local tests pass (22 skips); full protected whole-image
verification is required. The same 707 clean preprocessed units
now report 415 conflicting owner names /515 declaration sites,
versus 1,083/2,626 in December 22 (2,111 fewer sites, or 80.4%).
No new/increased owner count exists relative to either previous
checkpoint or December 22. Lexical H011 is 795 and H003 is 195,
one historical H001, zero errors, no advisory budget increases.
The raw lexical subset shows 926 numeric offset and 2,471 sum-
dereference sites, versus 946 and 2,557 at December 22. Typed bridges
and compiler-sensitive remaining sites still need honest individual
proof, not a claim that all curated P3FES standards are reached.

### Final broad source recovery and verified cleanup boundary

The final Battle owner sweep accepts 81 real owner/callback families
and 88 disagreeing declaration sites, with 96 local declarations
removed in that independently verified batch. Four actual final
packet registrations are tied to their proven dispatch and owning
allocation. The Shuffle context uses actual thirty-card records
(0xFB0 each), eight descriptor records (eight bytes each) and the
measured list-head/pose/roster anchors. Thirty-seven original byte
and stride reads become named owner-derived expressions. Four
untested giant battle-action caller families are exact; earlier
width-sensitive families remain original. [Battle holdbacks](source-quality-battle-holds.md)
describes the concrete measured exclusions, including grouped trials
where individual attribution would overstate the evidence.

The remaining field-frame/map pass names forty collision/triangle,
resource, marker and interleaved pose accesses; the renderer removes
actual duplicate draw state/layer/hierarchy and four independently
spelled multipart layout types. The data pass shares the real
ordinary/party growth row and learn-event layouts, the entry block,
CMM name record and 0x114 event script-loader work. The UI recovers
actual position/color shapes, full nLine table, font free-list slot
and radar parent-word records. The CDVD and sound producer/consumer
pass preserves the actual interior payload and absolute relocation
views. Twelve unused declarations are removed from five promoted
source units with unchanged complete C/ASM results; an additional
unit with a preexisting local relocation-audit ambiguity was held.
Six genuinely unnecessary goto statements in three source files
are replaced by ordinary structured traversal/skip flow. Other
apparently equivalent restructuring trials changed target code and
were restored. One final sequence-task return declaration and the
save-table byte-pointer reset interface are corrected independently.

The new aggregate initially introduced a shared declaration of an
old volatile SmoothStep owner. A natural nonvolatile owner attempt
differed by six target bytes. The new header and additional caller
volatile casts were removed, and the historical documented owner
form was preserved rather than spreading the qualifier or increasing
the advisory ceiling.

The final affected scope has 184 default-compiler translation units
with 3,802 recorded function windows on each side: 3,390 exact
first-party C matches, 95 exact vendor matches and 317 unchanged
SDK/vendor ASM windows. All address, object, status and normalized
metadata agrees, apart from 59 compiler-local labels/static-symbol
renumberings with identical other relocation metadata. All 19,964
direct relocations on each side resolve to the correct retail target,
zero unknown/wrong. Source quality and all 941 tests pass (22 local
skips); protected whole-image CI on this exact integration is the
final acceptance gate.

On the same 707 clean preprocessed units the residual inventory is
313 conflicting owner names and 398 declaration sites, compared
with 1,083 and 2,626 at December 22 (2,228 fewer sites, or 84.8%).
No new or increased owner count exists relative to either December
22 or the prior checkpoint. Lexical H011 decreased from 2,108 to
721, H003 from 212 to 195 with actual scopes retained, and the one
historical H001 remains. There are zero source-quality errors and
no increased advisory allowance. The unchanged raw comparison
subset reports 922 numeric offset sites, 2,465 sum-dereference sites
and 3,014 goto sites, down from 946, 2,557 and 3,020 respectively.
The equivalent local source representations are neither hidden by
fake types nor inferred from P3FES.

The repository-wide evidence-backed source cleanup has exhausted
the currently defensible small owner, record and ordinary-flow
corrections in the reviewed domains. [Remaining contract review leads
and held constraints](source-contract-residuals.md) records the
distinct unresolved target/ABI evidence and a per-site inventory.
Further curated parity requires new reverse-engineering evidence
for those remaining cases and any still-opaque records. This is
review readiness for the actual cleanup, not a claim of full
P3FES curated parity or a change to the retail decompilation
coverage floor.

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

- **Disputed return contracts:** Existing callers consume values from `mdlEffectIsActive` and `fclCombineEventSceneCreate` although the current owner definitions are void. Host experiments do not establish an equivalent valid owner spelling. A separate [protected categorical check](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51091372677) reports `UNKNOWN` for both, with the ordinary exact retail floor preserved; neither owner was changed in that older trial. The December 25 scoped source fix above resolves both with direct target evidence. This narrow checker is not part of the source stack and does not establish absence or presence of a forwarded return.

- **Broad render callback and packet-signature trials:** The unchanged-floor
  [diagnostic reproduction](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51068849214)
  identified 21 differing bytes in each of `PrimDrawRectangle` (0045DB40)
  and `PrimDrawFlatRectangle` (0045D6E0), and a four-byte oversize
  `btlColorBlendPacketUpdate` (001BA0E0). Those broad rewrites remain
  excluded; the narrower typed row and callback-store changes above
  passed separately. A host-only match did not establish target matching.
- **Rank-up sparkles:** The [typed-coordinate trial](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/50662017224)
  dropped five functions from C linkage in `comuTimerSequence_inferred_00250ad0.c`
  and is excluded. That historical rejected spelling was not restored.
  The December 25 independently measured sparkle-pool layout correction
  supersedes the original unknown pool extent, without adopting the
  failed coordinate spelling.
- **Fishing position:** The [two historical reproductions](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51078160882) ([second](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51078149552)) both report the same seven relocation-normalized mismatch byte offsets in cmmScriptSpawnHandle (0024BB00): 0, 328, 420, 512, 604, 720 and 816. The [current control](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51078266239) matches the full 828-byte function, with an empty difference list, both retail hashes and the same linked floor. The [standalone categorical diagnostic](https://github.com/Raikaru/Persona4-Decompilation/actions/runs/51080561990) now confirms unchanged instruction forms, an inverse stack-frame adjustment pair, and five repeated second-argument stack-address forms with uniform displacement matching frame growth. It prints only categorical comparisons. This establishes a stack-layout mismatch, not a correct replacement storage representation. The December 25 protected-green storage fix above supersedes this historical restriction; the independent request-size word, not the position pointer, was the source of the five displacement differences.
- **VU-dependent renderer and remaining shadow owners:** effModel, particle, distortion, polygon-track, blur-filter and tree-clone maintain real VU register/clobber dependencies that the host compiler cannot validate. Their next source promotion needs an exact target-code proof (not a host source shim). Field shadow also has conflicting frame, matrix and queue declarations and an unresolved projection-work extent; the retained partial C unit is not evidence of a complete linked implementation.
- **Larger cut-in callers:** btlAction_inferred_001a1450.c has pre-existing conflicting declarations and 10/16-byte request variants with partially initialized copied tails. The proven ten-byte owner does not establish that a wider caller can safely adopt its stack layout. Require exact per-function stack, call and copy proof.
- **Minimap board and neighbor contracts:** The visibility rows and render packet extents are proven, not the older board-pointer return or neighbor-grid bounds. Keep those expressions unchanged until the owner and caller representations and bounds are verified.
- **Field raycast producers:** The atomic and sector readers are verified. Keep the
  broader embedded-query rewrite separate; it changed additional host output.
- **Izanagi:** No downstream pin changed. Regenerate mirror contracts against
  the exact P4 and Izanagi heads and verify anchors and native tests before
  any downstream promotion.

Use the pinned CodeWarrior build for retail conclusions. Host assembly
comparisons are triage, not a substitute for both retail hashes and the
actual linked and byte-exact results.
