# Battle cleanup: retained source contracts after integration14 sweep

Scope: source at the integration14 checkpoint (fb4eb8ec), actual retail MWCC controls, complete affected translation units. This is a cleanup boundary, not a claim that every original ABI or unknown gameplay field has been reconstructed.

## Newly measured target-sensitive groups, left original

The broad owner trial deliberately tested actual provider signatures, not invented types. The following changes were not retained. Where multiple declarations were tested together in one function, the differences are group-level evidence, not attribution to each individual declaration.

| Retained declaration family | Target witness |
|---|---|
| datCalcSetUnitClass | btlScriptSetUnitClass 00193630, 2 differing normalized bytes |
| btlTargetGetUnitIndex | btlCameraFrameFlagged 001C5B80, 1896 differing normalized bytes, size/relocations changed |
| btlUnitInitChild | btlAICommandScriptSpawnChild 001EA2D0, 8 different bytes (legacy u64 child-key transport) |
| btlSkillClassifyTargets | btlEffectScriptChooseBestSkill 001E9950, 12 differing bytes |
| btlShuffleDrawTaskInit | btlShuffleTaskUpdate 0036E140, 15 differing bytes |
| btlShuffleCalcSetFrameRange / btlShuffleCalcSetFrameFlags | btlShuffleDrawSetFrames 00376290 / SetFrameFlags 003762E0, 50 / 46 differences and size/relocations changed |
| btlShuffleCalcStepPose | btlShuffleEffUpdate 0038D9F0, 6 differing bytes on semantic FPR/word argument reordering; original call shape retained |
| btlShuffleDrawViewSetFade / RequestStep / btlShuffleResultSpawn | btlShuffleSeqStep 00379420 (2), CardCount 00379C70 (18); retain the signed/unsigned narrow channel/persona argument forms as a group |
| btlConditionMessageId | btlTargetResolveSelectedSkill 001F14F0, 1688 differing bytes / relocation changes |
| datCalcEnemyExp / datCalcEnemyMoney | btlTargetRecordDefeatReward 001F2CC0, combined 305 differences, size/relocations changed; preserve original word result and address views |
| btlPacketSetValue | btlUnitUpdateAll 0019C0D0, 103 differences, size/relocations changed |
| btlUnitInitFromRecord | btlUnitInitChild 0019EF30, 8 differences; retain caller's original halfword character ID |
| datCalcUnderlyingSkillId | datCalcIsFlaggedPersonaSkill 00232AA0, 82 differences and size/relocation changes when replacing owner's old-style call declaration with s64 carrier |
| datCalcGetWeaponProperty / datCalcStatusElement | datScriptCalcFloat 00245030, combined trial 2005 differences, size/relocations changed; datCalcGetArmorProperty pointer-only conversion isolated and accepted |
| btlResultSimpleIsDone | btlShuffleUpdateTask 0021D4A0, 502 differences in the trial; other task predicates, create and ignored set-done result isolated and accepted |

No claim is made that each individual member of a grouped rejection was independently minimized.

## Previously measured or documented intentional target views, not retried

- datCalcGetHp, GetSp, MaxHp, GetBattleStat, RandomBelow, SkillElement: earlier narrow/wide return and argument promotion experiments changed normalized bytes or relocation rows; keep exact local source views.
- datCalcSetBadStatus and ClearBadStatus: previous btlTargetApplyHpSpChange width/sign conversion changed 6 bytes in each tested variant.
- btlAICommandPickTableAction: existing narrower owner return mismatch was measured in prior batch and retained.
- btlTargetSetRadiusArea: previous radius-area promotion trial changed 10/8 bytes and a relocation row.
- btlEffectCollectTargetUnits and btlFormationCreatePacket: previous giant collector/formation call experiments were target sensitive; heterogeneous legacy argument transport retained.
- btlEffectFindUnitByIdAndStatus: previous s64 selector normalization changed 97 bytes; typed actual result repaired separately, selector carrier retained.
- btlMainCreateFadePacket: previous giant signed/unsigned timing conversion was not equivalent; separate 001B1510 caller accepted in this batch.
- btlTargetCreateSimplePacket, btlFormationFormatName, btlMainCreateUnitTintPacket, btlMainSkillColorDefault, btlMainSkillColorPairDefaultsAlt, btlUnitSlotValueOrOne, btlSoundRequestPlayback: source-local H011 waivers/documented original word/halfword argument views; do not erase or silently widen those contracts.
- btlUnitGetMotionState: earlier two narrow return sites measured 77/57 differing bytes and excluded.

## Other lane scope, not new Battle trial

- btlUiDrawSpriteFaded: the separately verified UI pass corrects the remaining local constant-byte call declaration.
- btlTaskCreate in sequenceList.c, datUnitCreateEncounterGroup in k_fldEvent.c, btlUnitRecordResetSaveTable in g_data.c, datCalcSkillOutcomeById in cmpSkill.c: cross-domain caller sites in field/save/camp owner lanes, not changed by this Battle-only patch.
- Remaining heterogeneous indirect condition callbacks, overlay render callbacks and raw unknown records are not assumed compatible with the packet lifecycle dispatcher. The four actual remaining packet update registrations were proven by their owning allocation/dispatch and corrected in this sweep.

## Genuine layout cleanup

The first 0x1D6A0 bytes of BtlShuffleContext are exactly thirty BtlShuffleCard records (30 × 0xFB0), distinct from the following thirty pose records (0xE8 each). The task producer writes 8-byte BtlShuffleCardSpec entries at task+0x1F2C0, equivalent to context+0x1F250 after the 0x70-byte containing work prefix. The region ends at the established rosterTask +0x1F290, admitting eight records. The preceding word at context+0x1F24C is the sorted draw-list head, evidenced by AllocList/ListAdd dereference and release. Layout assertions pin card/descriptor sizes, pose and descriptor bases, and the subsequent rosterTask anchor. Named size and member-offset constants retain the original signed byte arithmetic and whole-record stack-copy storage, without inventing fields inside opaque spans.
