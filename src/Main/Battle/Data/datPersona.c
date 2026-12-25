#include "dat_persona_growth_records.h"
#include "dat_persona_base_record.h"
#include "runtime_debug_site_internal.h"
/* Original translation unit datPersona.c (from __FILE__ assert strings). */
#include "include_asm.h"
#include "operand_order_internal.h"
#include "type.h"
#include "datPersona_internal.h"
#include "datUnit_internal.h"
#include "member_access.h"

/* measured: the retail persona helpers were built with loop invariants off, propagation on and
 * common subexpressions on. */
#pragma opt_loop_invariants off
#pragma opt_propagation on
#pragma opt_common_subs on


/* Cleared as 0x88 bytes by the preview, then consumed by ApplyLevelUp. */
typedef struct DatPersonaGrowthDelta
{
    u8 levelDelta;
    u8 pad01;
    u16 addedSkills[32];
    u16 removedSkills[32];
    u8 statGains[5];
    u8 pad87;
} DatPersonaGrowthDelta;
/* These symbols start at an interior field, not at the owning record header. */
typedef struct DatPartyAccessory {
    s16 item;
    u8 pad02[0x86];
} DatPartyAccessory;
typedef struct DatRosterId {
    u16 id;
    u8 pad02[0x2E];
} DatRosterId;
extern u8 D_00796E50[];


extern void *memset(void *dest, s32 value, s32 size);
extern s32 datCalcSkillSlotValue(s32 unusedUnit, u16 packedValue);
extern char D_005E4318[];
extern s16 D_00797F88[];
extern s16 D_00797F8C[];
extern s16 D_0079819C[];
extern u8 D_007973A0[];
extern DatRosterId D_00797F8E[];
extern s32 D_0079B40C[];
extern u8 *DAT_007644c8;
extern u8 *DAT_007644c4;
extern u8 *DAT_00764530;
extern u8 *DAT_007644cc;
extern u8 *DAT_007644d4;
extern u8 *iGpffffb3d8; /* gp -0x4C28 */
extern u8 *iGpffffb3d4; /* gp -0x4C2C */
extern DatPersonaGrowthRow *iGpffffb3dc; /* gp -0x4C24 */
extern DatPersonaPartyGrowthRow *iGpffffb3e4; /* gp -0x4C1C */

extern void memcpy(void *dst, void *src, u32 size);
extern u8 *datPersonaResolveRecord(u8 *record);

extern s32 datPersonaSetLeadSlot(); /* old-style: target call preserves s64 argument */

extern u32 datCalcRandomBelow(u32 limit);

extern f32 fGpffff8218; /* gp -0x7DF8 */
extern f32 fGpffff821c; /* gp -0x7DF4 */
extern f32 fGpffff8150; /* gp -0x7EB0 */
extern f32 fGpffff8208;
extern f32 fGpffff820c;
extern s32 (*iGpffffb3e8)[98]; /* gp -0x4C18 */


// Returns the 0x11-byte static table row for personaId; asserts when the id is 0x100 or more.
// FUN_00109220
u8 *datPersonaGetRow(u16 personaId)
{
    if (!(personaId < 0x100)) {
        kAssertFail(D_005E4318, 0x18);
    }
    return DAT_00764530 + (u32)personaId * 0x11;
}
/* Read the persona-table arcana byte used by arcana comparisons; IDs outside the 256-row table assert. */
// FUN_00109280
/* Arcana is byte 2 of the 14-byte persona entry; the (u32) cast makes the row offset zero-extend
 * separately from the range check, as retail does. */
u8 datPersonaGetArcana(u16 personaId)
{
    u8 *table;

    if (!(personaId < 0x100)) {
        kAssertFail(D_005E4318, 0x26);
    }
    table = DAT_007644c4;
    return table[(u32)personaId * 0xE + 2];
}

// Returns the u16 id of a persona record.
// FUN_001092F0
u16 datPersonaRecordId(u32 recordAddress)
{
    return ((DatPersonaRecord *)recordAddress)->id;
}

// Returns the id of a roster slot; asserts when the slot is NULL.
// FUN_00109300
u16 datPersonaRosterSlotId(s32 slotIndex)
{
    DatPersonaRecord *p = datPersonaRosterSlot(slotIndex);
    if (p == NULL) {
        kAssertFail(D_005E4318, 0x3E);
    }
    return ((DatPersonaRecord *)p)->id;
}

// Returns the id of the record for a persona id.
// FUN_00109360
u16 datPersonaGetRecordId(u16 partyId)
{
    return datPersonaGetRecord(partyId)->id;
}

// Returns the level of a roster slot, used as a ranking key among same-type party members; asserts
// when NULL.
// FUN_001093A0
u8 datPersonaRosterSlotRank(s32 slotIndex)
{
    DatPersonaRecord *p = datPersonaRosterSlot(slotIndex);
    if (p == NULL) {
        kAssertFail(D_005E4318, 0x5F);
    }
    return ((DatPersonaRecord *)p)->level;
}

// Returns the u16 flags word of a roster slot; asserts when the slot is NULL.
// FUN_00109470
u16 datPersonaRosterSlotFlags(s32 slotIndex)
{
    DatPersonaRecord *p = datPersonaRosterSlot(slotIndex);
    if (p == NULL) {
        kAssertFail(D_005E4318, 0xF1);
    }
    return *(u16 *)p;
}

/* Compute the inclusive count between the first and last selected persona. measured: the inline
 * wrapper keeps the span and loop index in separate saved registers, as retail does. */
static inline s32 datPersonaSelectedCount(s32 first, s32 last)
{
    return (last + 1) - first;
}

// Writes the skill ids and optional levels of level-table entries the persona has not learned yet;
// returns the count.
// FUN_00109510
#pragma push
/* measured: retail needs propagation off and loop invariants on together; either setting alone
 * changes the output. */
#pragma opt_propagation off
#pragma opt_loop_invariants on
s32 datPersonaCollectLearnableSkills(DatPersonaRecord *persona, void *outputSkills, void *outputLevels)
{
    u8 *table;
    s32 maximum;
    s32 baseLevel;
    s32 lowerLevel;
    s32 remainingLevels;
    s32 upperLevel;
    s32 first;
    s32 i;
    s32 foundFirst;
    s32 foundLast;
    s32 last;
    u8 *entry;
    s32 span;
    s32 known;
    s32 skill;
    s32 count;
    s32 visit;
    u16 *skills;

    if ((s32)persona->id >= 0x100)
    {
        kAssertFail(D_005E4318, 0x132);
    }
    if (datPersonaUsesFixedGrowth(persona) != 0)
    {
        table = (u8 *)iGpffffb3e4[persona->id - 0xC0].events;
        maximum = 0x20;
        baseLevel = 0;
        lowerLevel = persona->level;
        remainingLevels = 0x63 - lowerLevel;
    }
    else
    {
        u16 id = persona->id;
        u8 *baseRecord;
        u32 recordAddress;
        table = (u8 *)iGpffffb3dc[id].events;
        maximum = 0x10;
        baseRecord = iGpffffb3d4;
        recordAddress = id * 0xE;
        recordAddress += (u32)baseRecord;
        baseLevel = ((DatPersonaBaseRow *)recordAddress)->level;
        lowerLevel = persona->level - baseLevel;
        remainingLevels = 0x63 - persona->level;
    }
    upperLevel = lowerLevel + remainingLevels;
    first = 0;
    foundFirst = 0;
    foundLast = 0;
    i = 0;
    while (i < maximum)
    {
        entry = table + i * 4;
        if (((DatPersonaLearnEvent *)entry)->kind == 0)
        {
            break;
        }
        if (lowerLevel < ((DatPersonaLearnEvent *)entry)->level)
        {
            if (foundFirst == 0)
            {
                foundFirst = 1;
                first = i;
                last = i;
            }
            if (((DatPersonaLearnEvent *)entry)->level <= upperLevel)
            {
                foundLast = 1;
                last = i;
            }
        }
        i++;
    }
    if (foundLast != 0)
    {
        span = datPersonaSelectedCount(first, last);
    }
    else
    {
        span = 0;
    }
    table += first * 4;
    skills = persona->skills;
    known = datPersonaCountSkills(persona);
    count = 0;
    visit = 0;
    while (visit < span)
    {
        switch (((DatPersonaLearnEvent *)table)->kind)
        {
        case 1:
            skill = 0;
            while (skill < known)
            {
                if (((DatPersonaLearnEvent *)table)->skill == skills[skill])
                {
                    break;
                }
                skill++;
            }
            if (skill == known)
            {
                if (count >= 0x20)
                {
                    kAssertFail(D_005E4318, 0x17B);
                }
                ((u16 *)outputSkills)[count] = ((DatPersonaLearnEvent *)table)->skill;
                if (outputLevels != NULL)
                {
                    ((u16 *)outputLevels)[count] = *(u8 *)table + baseLevel;
                }
                count++;
            }
            break;
        default:
            break;
        }
        if (count == 0x20)
        {
            break;
        }
        visit++;
        table += 4;
    }
    return count & 0xFFFF;
}
#pragma pop


// Passes skill slot slotIndex of the persona record to datCalcSkillSlotValue; asserts on a bad
// persona id or slot.
// FUN_001097C0

s32 datPersonaRunSkillSlot(u8 *persona, s32 slotIndex)
{
    DatPersonaRecord *personaRecord = (DatPersonaRecord *)(persona);
    u8 *skillTable;

    if ((u16)((DatPersonaRecord *)persona)->id >= 0x100) {
        kAssertFail(D_005E4318, 0x1B7);
    }
    if ((slotIndex & 0xFFFF) >= 0x10) {
        kAssertFail(D_005E4318, 0x1B8);
    }
    skillTable = iGpffffb3d8 + (u16)personaRecord->id * 0x20;
    return datCalcSkillSlotValue(0, ((u16 *)skillTable)[(u16)slotIndex]);
}

// Returns the skill-slot value for the persona's slot via datCalcSkillSlotValue; fatal when the
// persona id is out of range.
// FUN_00109870

u32 datPersonaGetSkillSlot(u16 partyId, s32 slotIndex)
{
    DatPersonaRecord *skillPersona;
    u8 *persona;

    persona = (u8 *)datPersonaGetRecord(partyId);
    skillPersona = (DatPersonaRecord *)persona;
    if ((u16)((DatPersonaRecord *)persona)->id >= 0x100) {
        kAssertFail(D_005E4318, 0x1B7);
    }
    if ((slotIndex & 0xFFFF) >= 0x10) {
        kAssertFail(D_005E4318, 0x1B8);
    }
    return (u32)datCalcSkillSlotValue(0, ((u16 *)(iGpffffb3d8 + (u16)skillPersona->id * 0x20))[(u16)slotIndex]);
}

// Returns battle stat 0..4 (see DatPersonaStat) of a persona record.
// FUN_00109920
u8 datPersonaGetStat(DatPersonaRecord *persona, s32 statIndex)
{
    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x1DE);
    }
    return persona->stats[(u16)statIndex];
}

// Returns battle stat (index 0..4) of the record for persona id partyId; same layout as
// datPersonaGetStat. The id is passed as a word but read as a halfword.
// FUN_00109980
s32 datPersonaGetStatById(partyId, statIndex)
u16 partyId;
s32 statIndex;
{
    DatPersonaRecord *p = datPersonaGetRecord(partyId);
    u8 *base = (u8 *)p;
    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x1DE);
    }
    return base[(u16)statIndex + 0x1C];
}

// Battle stat plus two stat modifiers, capped at 99; asserts when statIndex >= 5.
// FUN_001099F0
u8 datPersonaGetBuffedStat(DatPersonaRecord *persona, s32 statIndex)
{
    s16 baseStat;
    s16 bonusA;
    s8 bonusB;
    s16 sum;
    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x1DE);
    }
    baseStat = (s16)persona->stats[(u16)statIndex];
    bonusA = (s8)datPersonaGetStatBonusA(persona, statIndex);
    bonusB = (s8)datPersonaGetStatBonusB(persona, statIndex);
    sum = (s16)(baseStat + bonusA + bonusB);
    if (sum >= 0x63) {
        sum = 0x63;
    }
    return (u8)sum;
}

// Battle stat plus two modifiers and the equipment bonus, clamped to 0..99.
// FUN_00109AD0
u8 datPersonaGetTotalStat(DatPersonaRecord *persona, s32 statIndex)
{
    s16 baseStat;
    s16 bonusA;
    s16 bonusB;
    s8 equipmentBonus;
    s16 sum;

    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x1DE);
    }
    baseStat = (s16)persona->stats[(u16)statIndex];
    bonusA = (s8)datPersonaGetStatBonusA(persona, statIndex);
    bonusB = (s8)datPersonaGetStatBonusB(persona, statIndex);
    equipmentBonus = (s8)datPersonaGetEquipStatBonus(persona, statIndex);
    sum = (s16)(baseStat + bonusA + bonusB + equipmentBonus);
    if (sum > 0x63) {
        sum = 0x63;
    } else if (sum < 0) {
        sum = 0;
    }
    return (u8)sum;
}

// Battle stat of the record for a persona id, plus modifiers and equipment, clamped to 0..99.
// FUN_00109BF0
u8 datPersonaGetTotalStatById(u16 partyId, s32 statIndex)
{
    s16 baseStat;
    s16 bonusA;
    s16 bonusB;
    s8 equipmentBonus;
    s16 sum;
    DatPersonaRecord *p = (DatPersonaRecord *)datPersonaGetRecord(partyId);

    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x1DE);
    }
    baseStat = (s16)p->stats[(u16)statIndex];
    bonusA = (s8)datPersonaGetStatBonusA(p, statIndex);
    bonusB = (s8)datPersonaGetStatBonusB(p, statIndex);
    equipmentBonus = (s8)datPersonaGetEquipStatBonus(p, statIndex);
    sum = (s16)(baseStat + bonusA + bonusB + equipmentBonus);
    if (sum > 0x63) {
        sum = 0x63;
    } else if (sum < 0) {
        sum = 0;
    }
    return (u8)sum;
}

// Signed per-stat bonus byte A; summed into the stat totals.
// FUN_00109D20
s8 datPersonaGetStatBonusA(DatPersonaRecord *persona, s32 statIndex)
{
    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x268);
    }
    return persona->statBonusA[(u16)statIndex];
}

// Signed per-stat bonus byte B; summed into the stat totals.
// FUN_00109DD0
s8 datPersonaGetStatBonusB(DatPersonaRecord *persona, s32 statIndex)
{
    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x299);
    }
    return persona->statBonusB[(u16)statIndex];
}

extern u16 datCalcCountIdSlotsWithValue(u16 characterId, u16 property);
extern s16 D_00797578[];
extern DatPartyAccessory D_00796D90[];
extern u8 *iGpffffb1b0;

/* Equipment bonus for stat statIndex of persona, summed from the equipped items of its party slot;
 * queries use unsigned halfwords and the result stays a signed byte for the stat clamp. D_00796D90
 * starts at the accessory halfword with a 0x88-byte stride. */
// FUN_00109E30
s8 datPersonaGetEquipStatBonus(DatPersonaRecord *persona, s32 statIndex)
{
    /* Equipment rows have a 0x44 stride; only the five signed stat bonuses are used here. */
    typedef struct DatEquipStatRow { u8 pad00[0x14]; s16 strength, endurance, magic, agility, luck; u8 pad1E[0x26]; } DatEquipStatRow;
    s16 bonus;
    u16 party;
    s16 equipped;
    u16 equipment;
    u16 stat = (u16)statIndex;
    if (stat >= 5) {
        kAssertFail(D_005E4318, 0x2CD);
    }
    bonus = 0;
    if (datPersonaUsesFixedGrowth(persona) != 0) {
        if (persona->id < 0xC0 || persona->id > 0xD7) {
            kAssertFail(D_005E4318, 0x2D4);
        }
        party = iGpffffb3e4[persona->id - 0xC0].curveId;
    } else {
        party = 1;
    }
    if ((u16)party >= 0xB) {
        kAssertFail(D_005E4318, 0x2D9);
    }
    if ((s16)party == 1) {
        equipped = D_00797578[0];
    } else {
        equipped = D_00796D90[(s16)party].item;
    }
    equipment = equipped;
    switch (stat) {
    case 0:
        bonus += ((DatEquipStatRow *)iGpffffb1b0)[(s16)equipment].strength;
        break;
    case 2:
        bonus += ((DatEquipStatRow *)iGpffffb1b0)[(s16)equipment].endurance;
        break;
    case 1:
        bonus += ((DatEquipStatRow *)iGpffffb1b0)[(s16)equipment].magic;
        break;
    case 3:
        bonus += ((DatEquipStatRow *)iGpffffb1b0)[(s16)equipment].agility;
        break;
    case 4:
        bonus += ((DatEquipStatRow *)iGpffffb1b0)[(s16)equipment].luck;
        break;
    }
    switch (stat) {
    case 0:
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 1) * 1);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 2) * 2);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 3) * 3);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 4) * 4);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 5) * 5);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 86) * 10);
        break;
    case 1:
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 11) * 1);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 12) * 2);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 13) * 3);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 14) * 4);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 15) * 5);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 88) * 10);
        break;
    case 2:
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 6) * 1);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 7) * 2);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 8) * 3);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 9) * 4);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 10) * 5);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 87) * 10);
        break;
    case 3:
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 16) * 1);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 17) * 2);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 18) * 3);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 19) * 4);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 20) * 5);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 89) * 10);
        break;
    case 4:
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 21) * 1);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 22) * 2);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 23) * 3);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 24) * 4);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 25) * 5);
        bonus += (s16)(datCalcCountIdSlotsWithValue(party, 90) * 10);
        break;
    }
    bonus += (s16)(datCalcCountIdSlotsWithValue(party, 63) * 1);
    bonus += (s16)(datCalcCountIdSlotsWithValue(party, 64) * 2);
    bonus += (s16)(datCalcCountIdSlotsWithValue(party, 65) * 3);
    bonus += (s16)(datCalcCountIdSlotsWithValue(party, 66) * 4);
    bonus += (s16)(datCalcCountIdSlotsWithValue(party, 67) * 5);
    bonus += (s16)(datCalcCountIdSlotsWithValue(party, 139) * 10);
    return (s8)bonus;
}

/* Adds delta to stat statIndex of the persona record, clamped to 0..99, and returns the new value.
 * Matches P3FES datPersonaAddToNaturalStat. */
// FUN_0010A780
s32 datPersonaAddStat(u8 *persona, s32 statIndex, s32 delta)
{
    u8 *stat;
    s16 naturalStat;
    s16 statTotal;

    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x36C);
    }

    stat = (u8 *)((u32)(u16)statIndex + (u32)persona) + 0x1C;
    naturalStat = (s16)(u16)*stat;
    statTotal = naturalStat + (s8)delta;
    if (statTotal > 0x63) {
        statTotal = 0x63;
    } else if (statTotal < 0) {
        statTotal = 0;
    }
    *stat = statTotal;
    return (u8)statTotal;
}
// Adds delta to a stat of the record for a persona id, clamped to 0..99.
// FUN_0010A840
s32 datPersonaAddStatById(u16 partyId, s32 statIndex, s32 statDelta) {
    u8 *base;
    u8 *stat;
    s16 old;
    s16 delta;
    s16 total;

    base = (u8 *)datPersonaGetRecord(partyId);
    if ((statIndex & 0xFFFF) >= 5) {
        kAssertFail(D_005E4318, 0x36C);
    }
    stat = (u8 *)((u32)(u16)statIndex + (u32)base) + 0x1C;
    old = (s16)(u16)*stat;
    delta = (s8)statDelta;
    total = old + delta;
    if (total > 0x63) {
        total = 0x63;
    } else if (total < 0) {
        total = 0;
    }
    *stat = total;
    return (u8)total;
}

// Maps a persona id to its record; 1 is the selected roster slot, 2..10 index the party array.
// FUN_0010A900
DatPersonaRecord *datPersonaGetRecord(u16 partyId)
{
    DatPersonaRecord *p;
    s32 v = partyId & 0xFFFF;

    if (v == 1) {
        p = datPersonaRosterSlot(D_00797F88[0]);
    } else {
        if (v >= 0xB) {
            kAssertFail(D_005E4318, 0x3A5);
        }
        p = &((DatPartySlot *)D_00796E50)[v - 2].personaRecord;
    }
    if (p == NULL) {
        kAssertFail(D_005E4318, 0x3A9);
    }
    return p;
}

// True when the lead (id 1) record has flag bit 4 set; datCalc scales damage and code1_0021 scales
// level when it is.
// FUN_0010A9B0
s32 datPersonaLeadBoosted(s32 partyId)
{
    DatPersonaRecord *p;
    s32 v = partyId & 0xFFFF;

    if (v != 1) {
        return 0;
    }
    if (v == 1) {
        p = datPersonaRosterSlot(D_00797F88[0]);
    } else {
        if (v >= 0xB) {
            kAssertFail(D_005E4318, 0x3A5);
        }
        p = &((DatPartySlot *)D_00796E50)[v - 2].personaRecord;
    }
    if (p == NULL) {
        kAssertFail(D_005E4318, 0x3A9);
    }
    return (*(u16 *)p & 4) != 0;
}

// Returns the index of the active roster slot whose id matches, or -1.

// FUN_0010AA80

s32 datPersonaFindRosterSlotById(s32 personaId)
{
    s32 count = datPersonaRosterCapacity() & 0xFFFF;
    s32 i = 0;
    s32 id = (s16)personaId;
    u8 *base = D_007973A0;
    s32 off;
    for (; (u16)i < count; i = (u16)(i + 1)) {
        off = (i & 0xFFFF) * 0x30;
        if ((((DatPersonaRecord *)(base + off + 0xBEC))->flags & 1) != 0 && MEMBER(u16, base + 0xBEC + off, DatPersonaRecord, id) == id) {
            return (s16)i;
        }
    }
    return -1;
}

// Index of the first inactive roster slot, or -1 when the roster is full.
// FUN_0010AB30
s32 datPersonaFindFreeRosterSlot(void)
{
    s32 i = 0;

    while ((u16)i < (u16)datPersonaRosterCapacity()) {
        if ((((DatPersonaRecord *)((u8 *)D_007973A0 + (i & 0xFFFF) * 0x30 + 0xBEC))->flags & 1) == 0) {
            return (s16)i;
        }
        i = (i + 1) & 0xFFFF;
    }
    return -1;
}

// True when the roster slot has its active flag set.
// FUN_0010ABD0
s32 datPersonaRosterSlotActive(s16 slotIndex)
{
    return (((DatPersonaRecord *)((u8 *)D_00797F8C + (s32)slotIndex * 0x30))->flags & 1) != 0;
}

// Returns the roster record in the active slot whose id matches, or NULL.

// FUN_0010AC10

DatPersonaRecord *datPersonaFindRosterRecordById(s32 personaId)
{
    s32 count = datPersonaRosterCapacity() & 0xFFFF;
    s32 i = 0;
    s16 found;
    s32 id = (s16)personaId;
    u8 *base = D_007973A0;
    s32 off;

    for (; (u16)i < count; i = (u16)(i + 1)) {
        off = (i & 0xFFFF) * 0x30;
        if ((((DatPersonaRecord *)(base + 0xBEC + off))->flags & 1) != 0 &&
            MEMBER(u16, base + 0xBEC + off, DatPersonaRecord, id) == id) {
            found = (s16)i;
            goto done;
        }
    }
    found = -1;
done:
    if (found == -1) {
        return NULL;
    }
    return datPersonaRosterSlot(found);
}

// Roster record at the slot index, or NULL when the slot is inactive.
// FUN_0010ACE0
DatPersonaRecord *datPersonaRosterSlot(s16 slotIndex)
{
    s32 v = (s32)slotIndex;

    if (v < 0 || v >= (u16)datPersonaRosterCapacity()) {
        kAssertFail(D_005E4318, 0x3FE);
    }
    if ((((DatPersonaRecord *)((u8 *)D_00797F8C + v * 0x30))->flags & 1) == 0) {
        return NULL;
    }
    return (DatPersonaRecord *)((u8 *)D_007973A0 + v * 0x30 + 0xBEC);
}

// Removes the active roster slot holding the given persona id, if any.

// FUN_0010AD80

s32 datPersonaRemoveRosterMemberById(s32 personaId)
{
    s32 count = datPersonaRosterCapacity() & 0xFFFF;
    s32 i = 0;
    s32 slotIndex;
    s32 id = (s16)personaId;
    u8 *base = D_007973A0;
    s32 off;
    for (; (u16)i < count; i = (u16)(i + 1)) {
        off = (i & 0xFFFF) * 0x30;
        if ((((DatPersonaRecord *)(base + 0xBEC + off))->flags & 1) != 0 && MEMBER(u16, base + 0xBEC + off, DatPersonaRecord, id) == id) {
            slotIndex = (s16)i;
            goto done;
        }
    }
    slotIndex = -1;
done:
    return datPersonaRemoveRosterSlot(slotIndex);
}

// Removes roster slot slotIndex, shifts later slots down, then reselects the lead. The shifted
// cursor still points at the game-state base; its offsets address DatPersonaRecord flags/id.
// FUN_0010AE30
s32 datPersonaRemoveRosterSlot(s32 slotIndex)
{
    s16 i;
    s32 id;
    s16 selected;
    s32 selected32;
    s32 count;
    s64 found;
    s32 j;
    u8 *entry;
    u8 *base;

    id = (s16)slotIndex;
    if (id < 0 || id >= (u16)datPersonaRosterCapacity()) {
        kAssertFail(D_005E4318, 0x417);
    }
    if ((((DatPersonaRecord *)((u8 *)D_00797F8C + id * 0x30))->flags & 1) == 0) {
        return 0;
    }
    selected = datPersonaLeadPersonaId();
    for (i = (s16)slotIndex; (s32)i < 0xB; i++) {
        memcpy((u8 *)D_007973A0 + (s32)i * 0x30 + 0xBEC,
                      (u8 *)D_007973A0 + ((s32)i + 1) * 0x30 + 0xBEC,
                      0x30);
    }
    memset(D_0079819C, 0, 0x30);
    count = datPersonaRosterCapacity() & 0xFFFF;
    j = 0;
    selected32 = selected;
    base = (u8 *)D_007973A0;
    for (; (u16)j < count; j = (u16)(j + 1)) {
        entry = base + (j & 0xFFFF) * 0x30;
        if ((((DatPersonaRecord *)(entry + 0xBEC))->flags & 1) != 0 &&
            ((DatPersonaRecord *)(entry + 0xBEC))->id == selected32) {
            found = (s16)j;
            goto done;
        }
    }
    found = -1;
done:
    if ((s16)found != -1) {
        datPersonaSetLeadSlot(found);
    }
    return 1;
}

// Adds the persona id to the first free roster slot; fatal when the roster is full.
// FUN_0010B010
u8 *datPersonaAddRosterMember(u16 personaId)
{
    u8 *p = datPersonaTryAddRosterMember(personaId);
    if (p == NULL) {
        kAssertFail(D_005E4318, 0x43A);
    }
    return p;
}

// Adds the persona id to the first free roster slot, returning NULL when full.
// FUN_0010B060
u8 *datPersonaTryAddRosterMember(u16 personaId)
{
    s32 i = 0;
    s16 found;
    u8 *entry;

    while ((u16)i < (u16)datPersonaRosterCapacity()) {
        if ((((DatPersonaRecord *)((u8 *)D_007973A0 + (i & 0xFFFF) * 0x30 + 0xBEC))->flags & 1) == 0) {
            found = (s16)i;
            goto done;
        }
        i = (i + 1) & 0xFFFF;
    }
    found = -1;
done:
    if (found == -1) {
        return NULL;
    }
    entry = (u8 *)D_007973A0 + found * 0x30 + 0xBEC;
    datPersonaInitRecord(entry, personaId);
    ((DatPersonaRecord *)((u8 *)D_00797F8C + found * 0x30))->flags &= 0xC;
    ((DatPersonaRecord *)((u8 *)D_00797F8C + found * 0x30))->flags |= 1;
    datPersonaResolveRecord(entry);
    return entry;
}

// Copies a 0x30-byte record into the first free roster slot; returns 1 on success, 0 when full.
// FUN_0010B190
s32 datPersonaInsertRosterRecord(u8 *persona)
{
    s32 i;
    s16 found;
    u8 *entry;

    if (persona == NULL) {
        kAssertFail(D_005E4318, 0x464);
    }
    if (((DatPersonaRecord *)persona)->id == 0 || ((DatPersonaRecord *)persona)->id >= 0x100) {
        kAssertFail(D_005E4318, 0x465);
    }
    i = 0;
    while ((u16)i < (u16)datPersonaRosterCapacity()) {
        if ((((DatPersonaRecord *)((u8 *)D_007973A0 + (i & 0xFFFF) * 0x30 + 0xBEC))->flags & 1) == 0) {
            found = (s16)i;
            goto done;
        }
        i = (i + 1) & 0xFFFF;
    }
    found = -1;
done:
    if (found == -1) {
        return 0;
    }
    entry = (u8 *)D_007973A0 + found * 0x30 + 0xBEC;
    memcpy(entry, persona, 0x30);
    ((DatPersonaRecord *)((u8 *)D_00797F8C + found * 0x30))->flags &= 0xC;
    ((DatPersonaRecord *)((u8 *)D_00797F8C + found * 0x30))->flags |= 1;
    datPersonaResolveRecord(entry);
    return 1;
}

// Selects the active roster slot holding the id as lead; returns 0 when no slot matches.

// FUN_0010B300

s32 datPersonaSelectRosterMemberById(s32 personaId)
{
    s32 count = datPersonaRosterCapacity() & 0xFFFF;
    s32 i = 0;
    s32 slotIndex;
    s32 id = (s16)personaId;
    u8 *base = D_007973A0;
    s32 off;
    for (; (u16)i < count; i = (u16)(i + 1)) {
        off = (i & 0xFFFF) * 0x30;
        if ((((DatPersonaRecord *)(base + 0xBEC + off))->flags & 1) != 0 && MEMBER(u16, base + 0xBEC + off, DatPersonaRecord, id) == id) {
            slotIndex = (s16)i;
            goto done;
        }
    }
    slotIndex = -1;
done:
    return datPersonaSetLeadSlot(slotIndex);
}

// Makes the roster slot the lead when it is active; returns 0 otherwise.
// FUN_0010B3B0
s32 datPersonaSetLeadSlot(s32 slotIndex)
{
    s32 idx = (s16)slotIndex;
    if (idx < 0 || idx >= (u16)datPersonaRosterCapacity()) {
        kAssertFail(D_005E4318, 0x47E);
    }
    if ((((DatPersonaRecord *)((u8 *)D_00797F8C + idx * 0x30))->flags & 1) == 0) {
        return 0;
    }
    D_00797F88[0] = (s16)slotIndex;
    return 1;
}

// Returns the persona id held in the lead slot's record; callers treat it as the current lead
// persona. D_00797F8E starts at the roster ID halfword, two bytes past the separate flag alias.
// FUN_0010B460
u16 datPersonaLeadPersonaId(void)
{
    s32 v = D_00797F88[0];
    s32 off;

    if (v < 0 || v >= (u16)datPersonaRosterCapacity()) {
        kAssertFail(D_005E4318, 0x491);
    }
    off = v * 0x30;
    if ((((DatPersonaRecord *)((u8 *)D_00797F8C + off))->flags & 1) == 0) {
        kAssertFail(D_005E4318, 0x492);
    }
    return D_00797F8E[v].id;
}

// Index of the lead roster slot; fatal when the lead slot is inactive.
// FUN_0010B510
s32 datPersonaGetLeadSlot(void)
{
    s32 v = D_00797F88[0];

    if (v < 0 || v >= (u16)datPersonaRosterCapacity()) {
        kAssertFail(D_005E4318, 0x49C);
    }
    if ((((DatPersonaRecord *)((u8 *)D_00797F8C + v * 0x30))->flags & 1) == 0) {
        kAssertFail(D_005E4318, 0x49D);
    }
    return v;
}

// Roster capacity (6, 8, 10 or 12) selected by the mode flags at D_0079B40C.
// FUN_0010B5B0
s32 datPersonaRosterCapacity(void)
{
    s32 v = D_0079B40C[0];
    if (v & 4) {
        return 0xC;
    }
    if (v & 2) {
        return 0xA;
    }
    if (v & 1) {
        return 8;
    }
    return 6;
}

#pragma push
/* measured: propagation off keeps retail's three separate mask/and steps, and a nested inline OR
 * helper reproduces the ori sequence for modes 2 and 3. */
#pragma opt_propagation off
// Sets the roster mode flags (none, 1, 2 or 3 cumulative) that select the capacity.
// FUN_0010B610
void datPersonaSetRosterMode(s32 rosterMode)
{
    s32 flags;
    s32 mode;

    flags = D_0079B40C[0];
    flags &= ~1;
    flags &= ~2;
    flags &= ~4;
    D_0079B40C[0] = flags;
    mode = rosterMode & 0xFFFF;
    switch (mode) {
    case 0:
        break;
    case 1:
        D_0079B40C[0] = flags | 1;
        break;
    case 2:
        D_0079B40C[0] = (operandOrderOr(flags, 1) | 2);
        break;
    case 3:
        D_0079B40C[0] = (operandOrderOr(operandOrderOr(flags, 1), 2) | 4);
        break;
    default:
        kAssertFail(D_005E4318, 0x4CD);
        break;
    }
}
#pragma pop
#pragma push
/* measured: retail hoists the roster base address out of the count loop, which needs loop-invariant
 * hoisting enabled here. */
#pragma opt_loop_invariants on
// Number of active roster slots within the current capacity.
// FUN_0010B6F0
u16 datPersonaCountValidMembers(void)
{
    u16 validCount;
    u32 modeFlags;
    u16 maxPersonaCount;
    s32 personaCount;
    u16 personaIdx;
    u8 valid;

    validCount = 0;
    modeFlags = D_0079B40C[0];
    if (modeFlags & 4) {
        maxPersonaCount = 0xC;
    } else if (modeFlags & 2) {
        maxPersonaCount = 0xA;
    } else if (modeFlags & 1) {
        maxPersonaCount = 8;
    } else {
        maxPersonaCount = 6;
    }
    personaIdx = 0;
    personaCount = (u16)maxPersonaCount;
    for (; personaIdx < personaCount; personaIdx++) {
        valid = (((DatPersonaRecord *)((u8 *)D_007973A0 + (s16)personaIdx * 0x30 + 0xBEC))->flags & 1) != 0;
        if (valid) {
            validCount++;
        }
    }
    return validCount;
}
#pragma pop
// Clears the roster flag records.
// FUN_0010B7C0
void datPersonaClearRoster(void)
{
    memset((void *)D_00797F8C, 0, 0x240);
}

/* Removes the selected roster member by compacting the slots after it. */
// FUN_0010B7F0
void datPersonaRemoveSelectedRosterMember(void)
{
    u8 selectedRecord[0x30];
    s32 selected;
    s64 index;
    u16 maxPersonaCount;
    s32 personaCount;
    s32 selectedOffset;
    s16 i;

    index = D_00797F88[0];
    selected = D_00797F88[0];
    if (index >= 0) {
        if (D_0079B40C[0] & 4) {
            maxPersonaCount = 0xC;
        } else if (D_0079B40C[0] & 2) {
            maxPersonaCount = 0xA;
        } else if (D_0079B40C[0] & 1) {
            maxPersonaCount = 8;
        } else {
            maxPersonaCount = 6;
        }
        personaCount = (u16)maxPersonaCount;
        if (index < personaCount) {
            goto valid_index;
        }
    }
    kAssertFail(D_005E4318, 0x50B);
valid_index:
    selectedOffset = (s32)selected * 0x30;
    if ((((DatPersonaRecord *)((u8 *)D_00797F8C + selectedOffset))->flags & 1) == 0) {
        kAssertFail(D_005E4318, 0x50C);
    }
    if (index != 0) {
        memcpy(selectedRecord, (u8 *)D_007973A0 + selectedOffset + 0xBEC, 0x30);
        i = (s16)index;
        while (i > 0) {
            memcpy((u8 *)D_007973A0 + i * 0x30 + 0xBEC,
                          (u8 *)D_007973A0 + (i - 1) * 0x30 + 0xBEC,
                          0x30);
            i--;
        }
        memcpy((void *)D_00797F8C, selectedRecord, 0x30);
        D_00797F88[0] = 0;
    }
}
/* Places persona personaId into the first free slot of roster mode partyId (mode 1 is the
 * selection). Capacity flags are reloaded at each validation because initialization and diagnostics
 * can change them. */

// FUN_0010B9A0

s32 datPersonaPlaceRosterMember(s32 partyId, u16 personaId)
{
    s32 v = partyId & 0xFFFF;
    u8 *p;
    s16 empty;
    s32 emptyOff;
    u16 maxPersonaCount;
    s32 personaCount;
    s32 i;
    s16 found;
    s32 id;
    u8 *base;
    s32 off;
    s32 cur;
    s32 curOff;

    if (v == 1) {
        empty = datPersonaFindFreeRosterSlot();
        if (empty == -1) {
            p = NULL;
        } else {
            emptyOff = empty * 0x30;
            p = (u8 *)D_007973A0 + emptyOff + 0xBEC;
            datPersonaInitRecord(p, personaId);
            ((DatPersonaRecord *)((u8 *)D_00797F8C + emptyOff))->flags &= 0xC;
            ((DatPersonaRecord *)((u8 *)D_00797F8C + emptyOff))->flags |= 1;
            datPersonaResolveRecord(p);
        }
        if (p == NULL) {
            kAssertFail(D_005E4318, 0x43A);
        }
        if (D_0079B40C[0] & 4) {
            maxPersonaCount = 0xC;
        } else if (D_0079B40C[0] & 2) {
            maxPersonaCount = 0xA;
        } else if (D_0079B40C[0] & 1) {
            maxPersonaCount = 8;
        } else {
            maxPersonaCount = 6;
        }
        i = 0;
        id = (s16)personaId;
        personaCount = (u16)maxPersonaCount;
        base = (u8 *)D_007973A0;
        for (; (u16)i < personaCount; i = (u16)(i + 1)) {
            off = (i & 0xFFFF) * 0x30;
            if ((((DatPersonaRecord *)(base + 0xBEC + off))->flags & 1) != 0 && MEMBER(u16, base + 0xBEC + off, DatPersonaRecord, id) == id) {
                found = (s16)i;
                goto search_done;
            }
        }
        found = -1;
search_done:
        if (found >= 0) {
            if (D_0079B40C[0] & 4) {
                maxPersonaCount = 0xC;
            } else if (D_0079B40C[0] & 2) {
                maxPersonaCount = 0xA;
            } else if (D_0079B40C[0] & 1) {
                maxPersonaCount = 8;
            } else {
                maxPersonaCount = 6;
            }
            personaCount = (u16)maxPersonaCount;
            if (found < personaCount) {
                goto pass52D;
            }
        }
        kAssertFail(D_005E4318, 0x52D);
pass52D:
        if (found >= 0) {
            if (D_0079B40C[0] & 4) {
                maxPersonaCount = 0xC;
            } else if (D_0079B40C[0] & 2) {
                maxPersonaCount = 0xA;
            } else if (D_0079B40C[0] & 1) {
                maxPersonaCount = 8;
            } else {
                maxPersonaCount = 6;
            }
            personaCount = (u16)maxPersonaCount;
            if (found < personaCount) {
                goto pass47E;
            }
        }
        kAssertFail(D_005E4318, 0x47E);
pass47E:
        if ((((DatPersonaRecord *)((u8 *)D_00797F8C + found * 0x30))->flags & 1) != 0) {
            D_00797F88[0] = found;
        }
    } else {
        if (v == 1) {
            cur = D_00797F88[0];
            if (cur < 0 || cur >= (u16)datPersonaRosterCapacity()) {
                kAssertFail(D_005E4318, 0x3FE);
            }
            curOff = cur * 0x30;
            p = ((((DatPersonaRecord *)((u8 *)D_00797F8C + curOff))->flags & 1) != 0) ? (u8 *)D_007973A0 + curOff + 0xBEC : NULL;
        } else {
            if (v >= 0xB) {
                kAssertFail(D_005E4318, 0x3A5);
            }
            p = (u8 *)&((DatPartySlot *)D_00796E50)[v - 2].personaRecord;
        }
        if (p == NULL) {
            kAssertFail(D_005E4318, 0x3A9);
        }
        datPersonaInitRecord(p, personaId);
        *(u16 *)p = 1;
    }
    return 1;
}

// Clears roster mode partyId; mode 1 resets the selection and the roster block, other modes clear
// one party block.
// FUN_0010BD90
void datPersonaResetRosterMode(s16 partyId)
{
    s32 v = (s32)partyId;

    if (v == 1) {
        D_00797F88[0] = -1;
        memset((void *)D_00797F8C, 0, 0x240);
    } else {
        memset((void *)&((DatPartySlot *)D_00796E50)[v - 2].personaRecord, 0, sizeof(DatPersonaRecord));
    }
}

// True when the persona id is in the fixed party range 0xC0..0xD7, which uses fixed growth rows.

// FUN_0010BE20
s32 datPersonaUsesFixedGrowth(DatPersonaRecord *persona)
{
    u16 v = persona->id;

    if (v >= 0xC0 && v < 0xD8) {
        return 1;
    }
    return 0;
}

/* Previews level, stat and skill changes without modifying the persona; ordinary personas try three
 * weighted stat gains per level, party personas use fixed rows. */
#pragma push
/* measured: retail hoists the growth-table address out of the loop. */
#pragma opt_loop_invariants on
/* Test whether the persona identifier belongs to the party-persona interval. */
static inline s32 datPersonaGrowthIsParty(u8 *persona)
{
    s32 id = MEMBER(u16, persona, DatPersonaRecord, id);
    if (id >= 0xC0 && id < 0xD8) {
        return 1;
    }
    return 0;
}

/* Search the known halfword skills, retaining the truncated index on return. */
static inline s32 datPersonaGrowthFindSkill(u16 skill, u8 *skills, s32 known)
{
    s32 index;
    /* The skill-list byte cursor preserves the preview's halfword index truncation. */
    for (index = 0; (index & 0xFFFF) < known; index = (index + 1) & 0xFFFF) {
        if (skill == ((u16 *)skills)[(u16)index]) { break; }
    }
    return index & 0xFFFF;
}


// Previews the stat, skill and level changes from adding addedExp to persona, writing them into
// delta without modifying the persona. Keeps byte-pointer parameters but reads fields through the
// record layouts.

// FUN_0010BE60

void datPersonaPreviewLevelUp(u8 *persona, u8 *delta, s32 addedExp)
{
    DatPersonaLearnEvent *learningEvent;
    DatPersonaRecord *personaRecord = (DatPersonaRecord *)(persona);
    u16 stat[5];
    s32 pid;
    s32 statIndex;
    u8 *statBytes;
    u16 *statValue;
    u16 level;
    u32 expsum;
    s32 pidoff;
    s32 roll;
    s32 weight;
    s32 total;
    s32 sumIndex;
    s32 partyIndex;
    s32 statScan;
    s32 choice;
    u8 *table;
    u8 *gain;
    u16 statBase;
    u16 bonusIndex;
    u16 *checkedIndex;
    u8 *entry;
    u8 *skills;
    s32 known;
    s32 limit;
    s32 oldLevel;
    s32 newLevel;
    s32 first;
    s32 found;
    s32 span;
    s32 last;
    s32 count;
    s32 rangeCurrent;
    s32 rangeIndex;
    s32 search;
    s32 added;
    s32 removed;
    s32 collectIndex;
    u8 *event;

    pid = ((DatPersonaRecord *)persona)->id;
    if (pid == 0 || pid >= 0x100) {
        kAssertFail(D_005E4318, 0x56D);
    }
    memset(delta, 0, 0x88);
    for (statIndex = 0; (statIndex & 0xFFFF) < 5; statIndex = (statIndex + 1) & 0xFFFF) {
        if ((statIndex & 0xFFFF) >= 5) {
            kAssertFail(D_005E4318, 0x1DE);
        }
        statBytes = persona + (u16)statIndex;
        statValue = &stat[(u16)statIndex];
        *statValue = statBytes[0x1C];
        if ((u16)statIndex >= 5) {
            kAssertFail(D_005E4318, 0x268);
        }
        /* The next accessor checks this unsigned halfword lvalue. */
        checkedIndex = &bonusIndex;
        *checkedIndex = statIndex;
        *statValue += ((DatPersonaRecord *)statBytes)->statBonusA[0];
        if (*checkedIndex >= 5) {
            kAssertFail(D_005E4318, 0x299);
        }
        *statValue += ((DatPersonaRecord *)statBytes)->statBonusB[0];
    }
    level = persona[4] + 1;
    expsum = (u32)((DatPersonaRecord *)persona)->exp + (u32)addedExp;
    pidoff = (pid & 0xFFFF) * (s32)sizeof(DatPersonaGrowthRow);
    while (datPersonaGetExpForLevel(persona, level) <= expsum && level <= 99) {
        if (!datPersonaGrowthIsParty(persona)) {
            for (roll = 0; (roll & 0xFFFF) < 3; roll = (roll + 1) & 0xFFFF) {
                total = 0;
                sumIndex = 0;
                table = (u8 *)((u32)pidoff + (u32)iGpffffb3dc);
                while ((sumIndex & 0xFFFF) < 5) {
                    if ((s32)(delta[(sumIndex & 0xFFFF) + 0x82] + stat[(u16)sumIndex]) < 99) {
                        total = (total + table[sumIndex & 0xFFFF]) & 0xFFFF;
                    }
                    sumIndex = (sumIndex + 1) & 0xFFFF;
                }
                if ((total & 0xFFFF) > 0) {
                    choice = (datCalcRandomBelow(total & 0xFFFF) + 1) & 0xFFFF;
                    weight = 0;
                    statScan = 0;
                    table = (u8 *)((u32)pidoff + (u32)iGpffffb3dc);
                    while ((statScan & 0xFFFF) < 5) {
                        gain = delta + (statScan & 0xFFFF) + 0x82;
                        if ((s32)(*gain + stat[(u16)statScan]) < 99) {
                            weight = (weight + table[statScan & 0xFFFF]) & 0xFFFF;
                            if (choice <= weight) {
                                *gain += 1;
                                break;
                            }
                        }
                        statScan = (statScan + 1) & 0xFFFF;
                    }
                }
            }
        } else {
            if (MEMBER(u16, persona, DatPersonaRecord, id) < 0xC0 || MEMBER(u16, persona, DatPersonaRecord, id) > 0xD7) {
                kAssertFail(D_005E4318, 0x59F);
            }
            table = (u8 *)iGpffffb3e4 + (personaRecord->id - 0xC0) * (s32)sizeof(DatPersonaPartyGrowthRow);
            if (level >= 2) {
                partyIndex = 0;
                table += (u16)level * 5;
                while ((partyIndex & 0xFFFF) < 5) {
                    statValue = &stat[(u16)partyIndex];
                    statBase = *statValue;
                    gain = delta + (partyIndex & 0xFFFF) + 0x82;
                    if ((s32)(*gain + statBase) < 99) {
                        delta[(partyIndex & 0xFFFF) + 0x82] += table[(partyIndex & 0xFFFF) + 0x7A];
                        if ((s32)operandOrderAdd(delta[(partyIndex & 0xFFFF) + 0x82], statBase) > 99) {
                            *gain = 99 - statBase;
                        }
                    }
                    partyIndex = (partyIndex + 1) & 0xFFFF;
                }
            }
        }
        level++;
        delta[0] += 1;
    }
    if (datPersonaGrowthIsParty(persona)) {
        entry = (u8 *)iGpffffb3e4 + (MEMBER(u16, persona, DatPersonaRecord, id) - 0xC0) * (s32)sizeof(DatPersonaPartyGrowthRow) + MEMBER_OFFSET(DatPersonaPartyGrowthRow, events);
        limit = 32;
        oldLevel = persona[4];
    } else {
        pid = (u16)MEMBER(s16, persona, DatPersonaRecord, id);
        entry = (u8 *)iGpffffb3dc + pid * (s32)sizeof(DatPersonaGrowthRow) + MEMBER_OFFSET(DatPersonaGrowthRow, events);
        limit = 16;
        oldLevel = persona[4] - (iGpffffb3d4[(u32)(u16)pid * sizeof(DatPersonaBaseRow) + MEMBER_OFFSET(DatPersonaBaseRow, level)]);
    }
    newLevel = oldLevel + delta[0];
    first = 0;
    found = 0;
    span = 0;
    for (rangeIndex = 0; (rangeCurrent = rangeIndex & 0xFFFF) < limit; rangeIndex = (rangeIndex + 1) & 0xFFFF) {
        event = entry + (u16)rangeIndex * 4;
        if (((DatPersonaLearnEvent *)event)->kind == 0) {
            break;
        }
        if (oldLevel < event[0]) {
            if (!found) {
                found = 1;
                first = (u16)rangeIndex;
                last = (u16)rangeIndex;
            }
            if (event[0] <= newLevel) {
                span = 1;
                last = rangeCurrent;
            }
        }
    }
    if (span) {
        count = (last + 1) - first;
    } else {
        count = 0;
    }
    entry += first * 4;
    skills = persona + 0xC;
    known = datPersonaCountSkills((DatPersonaRecord *)persona);
    added = 0;
    removed = 0;
    collectIndex = 0;
    while ((collectIndex & 0xFFFF) < count) {
        learningEvent = (DatPersonaLearnEvent *)entry;
        switch (((DatPersonaLearnEvent *)entry)->kind) {
        case 1:

            if (learningEvent->skill != 0) {

                search = datPersonaGrowthFindSkill(learningEvent->skill, skills, known);
                if (search == known) {
                    if ((added & 0xFFFF) >= 32) {
                        kAssertFail(D_005E4318, 0x604);
                    }
                    ((DatPersonaGrowthDelta *)delta)->addedSkills[(u16)added] = ((DatPersonaLearnEvent *)entry)->skill;
                    added = (added + 1) & 0xFFFF;
                }
            }
            break;
        case 2:
            if (((DatPersonaLearnEvent *)entry)->skill != 0) {
                search = datPersonaGrowthFindSkill(((DatPersonaLearnEvent *)entry)->skill, skills, known);
                if (search != known) {
                    if ((removed & 0xFFFF) >= 32) {
                        kAssertFail(D_005E4318, 0x614);
                    }

                    ((DatPersonaGrowthDelta *)delta)->removedSkills[(u16)removed] = learningEvent->skill;
                    removed = (removed + 1) & 0xFFFF;
                }
            }
            break;
        case 3:
        case 4:
            break;
        default:
            kAssertFail(D_005E4318, 0x61F);
            break;
        }
        collectIndex = (collectIndex + 1) & 0xFFFF;
        entry += 4;
    }
}
#pragma pop
// Applies a level-up delta to the persona record: level, stat deltas, and newly learned skills.
// FUN_0010C5A0
void datPersonaApplyLevelUp(u8 *persona, u8 *delta)
{
    s32 i;
    s32 j;
    s32 k;

    if (((DatPersonaRecord *)persona)->id == 0 || ((DatPersonaRecord *)persona)->id >= 0x100) {
        kAssertFail(D_005E4318, 0x62E);
    }
    ((DatPersonaRecord *)persona)->level += ((DatPersonaGrowthDelta *)delta)->levelDelta;
    i = 0;
    while ((u16)i < 5) {
        *((u8 *)&((DatPersonaRecord *)persona)->stats[(u16)i]) += ((DatPersonaGrowthDelta *)delta)->statGains[(u16)i];
        i = (i + 1) & 0xFFFF;
    }
    j = 0;
    while ((u16)j < 0x20) {
        if (((DatPersonaGrowthDelta *)delta)->removedSkills[(j & 0xFFFF)] != 0) {
            datPersonaRemoveSkill(persona, ((DatPersonaGrowthDelta *)delta)->removedSkills[(j & 0xFFFF)]);
        }
        j = (j + 1) & 0xFFFF;
    }
    k = 0;
    while ((u16)k < 0x20) {
        if (((DatPersonaGrowthDelta *)delta)->addedSkills[(k & 0xFFFF)] != 0) {
            datPersonaAddSkill(persona, ((DatPersonaGrowthDelta *)delta)->addedSkills[(k & 0xFFFF)]);
        }
        k = (k + 1) & 0xFFFF;
    }
}

/* Total experience needed to reach the given level on the persona's growth curve; levels below 2
 * return 0. */

// FUN_0010C750

u32 datPersonaGetExpForLevel(void *persona, u16 level)
{
    DatPersonaRecord *work = persona;
    u32 partyPersona;
    s32 baseOffset;
    f32 levelF;
    f32 baseLevelF;
    f32 prod;
    u16 curveId;
    s32 result;

    if ((level & 0xFFFF) < 2) {
        result = 0;
    } else {
        if ((level & 0xFFFF) > 99) {
            level = 0x63;
        }


        if ((work->id >= 0xC0) &&
            (work->id < 0xD8)) {
            partyPersona = 1;
        } else {
            partyPersona = 0;
        }
        if (partyPersona == 0) {

            if (work->id >= 0x100) {
                kAssertFail(D_005E4318, 0x673);
            }
            levelF = (f32)level;
            baseOffset = (s32)work->id * 0xE;
            baseLevelF = (f32)(u32)iGpffffb3d4[baseOffset + MEMBER_OFFSET(DatPersonaBaseRow, level)];
            prod = fGpffff8150 * levelF;
            result = (s32)((0.0f + 10.0f) +
                           ((fGpffff820c + 0.0f - fGpffff8208 * baseLevelF) *
                            (prod * levelF * levelF)));
        } else {

            if ((work->id < 0xC0) ||

                (work->id > 0xD7)) {
                kAssertFail(D_005E4318, 0x67B);
            }
            curveId = iGpffffb3e4[work->id - 0xC0].curveId;
            if ((curveId <= 1) || (curveId >= 0xB)) {
                kAssertFail(D_005E4318, 0x67D);
            }
            result = iGpffffb3e8[curveId - 2][(level & 0xFFFF) - 2];
        }
    }
    return (u32)result;
}

// Adds experience to the persona record's exp field; asserts when the amount is negative.
// FUN_0010C980
void datPersonaAddExp(DatPersonaRecord *persona, s32 addedExp)
{
    if (addedExp < 0) {
        kAssertFail(D_005E4318, 0x689);
    }
    persona->exp += addedExp;
}

#pragma push
/* measured: retail hoists maxSkills into the loop preheader; same structure as the P3FES skill
 * compaction. */
/* Shift the persona's nonzero skills toward the front of its eight skill slots, closing any empty
 * gaps. */
// FUN_0010C9E0
/* measured: retail keeps loop-invariant values hoisted out of the compaction loop. */
#pragma opt_loop_invariants on
// Compacts the 8-slot skill list of the persona record so non-empty skills come first.
void datPersonaCompactSkills(u8 *persona)
{
    u8 *record;
    s32 skillIdx;
    s32 nextSkillIdx;
    s32 maxSkills;

    record = persona;
    if (record == NULL) {
        kAssertFail(D_005E4318, 0x69D);
    }
    maxSkills = 8;
    skillIdx = 0;
    nextSkillIdx = 0;
    while (skillIdx < maxSkills) {
        if (((DatPersonaRecord *)record)->skills[skillIdx] == 0) {
            nextSkillIdx = skillIdx + 1;
            while (nextSkillIdx < maxSkills) {
                if (((DatPersonaRecord *)record)->skills[nextSkillIdx] != 0) {
                    break;
                }
                nextSkillIdx++;
            }
            if (nextSkillIdx == maxSkills) {
                return;
            }
        }
        if (skillIdx != nextSkillIdx) {
            if (nextSkillIdx < maxSkills) {
                ((DatPersonaRecord *)record)->skills[skillIdx] = ((DatPersonaRecord *)record)->skills[nextSkillIdx];
            } else {
                ((DatPersonaRecord *)record)->skills[skillIdx] = 0;
            }
        }
        skillIdx++;
        nextSkillIdx++;
    }
}
#pragma pop

#pragma push
/* measured: with common subexpression folding off, the halfword persona initializer keeps both of
 * the masks that retail applies. */
#pragma opt_common_subs off
// Initializes a roster record for the persona id from its table row, at the table level, with fixed
// skills.
// FUN_0010CAD0
void datPersonaInitRecord(u8 *persona, u16 personaId)
{
    s32 id;
    s32 offset;
    u8 buf[0x88];

    if (persona == NULL) {
        kAssertFail(D_005E4318, 0x6C2);
    }
    id = personaId & 0xFFFF;
    if (id == 0 || id >= 0x100) {
        kAssertFail(D_005E4318, 0x6C3);
    }
    id = (u16)personaId;
    offset = id * 0xE;
    {
        u8 *entry;

        entry = iGpffffb3d4 + offset;
        ((DatPersonaRecord *)persona)->id = (u16)personaId;
        ((DatPersonaRecord *)persona)->level = ((DatPersonaBaseRow *)entry)->level;
        ((DatPersonaRecord *)persona)->unknown05 = ((DatPersonaBaseRow *)entry)->unknown09;
        ((DatPersonaRecord *)persona)->exp = datPersonaGetExpForLevel(persona, ((DatPersonaBaseRow *)entry)->level);
    }
    ((DatPersonaRecord *)persona)->unknown2C = 0;
    memcpy(((DatPersonaRecord *)persona)->stats, ((DatPersonaBaseRow *)(iGpffffb3d4 + offset))->stats, sizeof(((DatPersonaRecord *)persona)->stats));
    memset(persona + 0x21, 0, 5);
    memset(persona + 0x26, 0, 5);
    memset(persona + 0xC, 0, 0x10);
    datPersonaPreviewLevelUp(persona, buf, 0);
    datPersonaApplyLevelUp(persona, buf);
    datPersonaLearnFixedSkills(persona);
}

#pragma pop
// Stores the skill in the first empty slot of the record; returns 1 on success, 0 when full.
// FUN_0010CC20
s32 datPersonaAddSkill(u8 *persona, u16 skillId)
{
    s32 i;

    if (persona == NULL || (skillId & 0xFFFF) == 0) {
        kAssertFail(D_005E4318, 0x6E0);
    }
    i = 0;
    while (i < 8) {
        if (((DatPersonaRecord *)persona)->skills[i] == 0) {
            ((DatPersonaRecord *)persona)->skills[i] = (u16)skillId;
            return 1;
        }
        i++;
    }
    return 0;
}

// Clears the skill from the record and compacts the list; returns 1 when found.
// FUN_0010CCC0
s32 datPersonaRemoveSkill(u8 *persona, u32 skillId)
{
    s32 i;
    s32 key;
    u16 v2;

    if (persona == NULL || (skillId & 0xFFFF) == 0) {
        kAssertFail(D_005E4318, 0x6EE);
    }
    i = 0;
    key = skillId & 0xFFFF;
    while (i < 8) {
        v2 = ((DatPersonaRecord *)persona)->skills[i];
        if (v2 == key) {
            ((DatPersonaRecord *)persona)->skills[i] = 0;
            datPersonaCompactSkills(persona);
            return 1;
        }
        i++;
    }
    return 0;
}

// Replaces oldSkill with newSkill in the persona's skill list if it is there. Returns the slot
// index, or -1 if oldSkill is not found.
// FUN_0010CD70
s32 datPersonaReplaceSkill(u8 *persona, s16 oldSkill, u16 newSkill)
{
    if (persona == NULL || (s16)oldSkill == 0 || (newSkill & 0xFFFF) == 0) {
        kAssertFail(D_005E4318, 0x6FE);
    }
    {
        s32 r = datPersonaFindSkillSlot(persona, (u16)oldSkill);
        if (r != -1) {
            s32 off = r * 2;
            ((DatPersonaRecord *)(off + (s32)persona))->skills[0] = (u16)newSkill;
        }
        return r;
    }
}

// Index of the skill in the record's 8-slot list, or -1 when absent.
// FUN_0010CE10
s32 datPersonaFindSkillSlot(u8 *persona, u16 skillId)
{
    s32 i;
    u32 key;

    if (persona == NULL || (skillId & 0xFFFF) == 0) {
        kAssertFail(D_005E4318, 0x70A);
    }
    i = 0;
    key = skillId & 0xFFFF;
    while (i < 8) {
        u16 v = ((DatPersonaRecord *)persona)->skills[i];
        if (v == key) {
            return i;
        }
        i++;
    }
    return -1;
}

// Number of non-empty skill slots in the persona record; 8 means full.
// FUN_0010CEB0
s32 datPersonaCountSkills(DatPersonaRecord *persona)
{
    s32 count = 0;
    s32 i;

    if (persona == NULL) {
        kAssertFail(D_005E4318, 0x717);
    }
    i = 0;
    while (i < 8) {
        if (((DatPersonaRecord *)persona)->skills[i] != 0) {
            count++;
        }
        i++;
    }
    return count;
}

// Skill id in slot 0..7 of the persona record.
// FUN_0010CF40
u16 datPersonaGetSkillAt(DatPersonaRecord *persona, s16 slotIndex)
{
    s32 index = slotIndex;

    if (index >= 8) {
        kAssertFail(D_005E4318, 0x723);
    }
    return persona->skills[index];
}
// Stores the source record (persona id, skills and stat bonuses) into the 0x30-byte destination
// record; returns 1.
// FUN_0010CFA0
s32 datPersonaLoadRecord(u8 *destination, u16 personaId, u8 *source)
{
    s32 i;
    s32 i2;
    s32 v;
    s32 *sourceWords;
    s32 *destinationWords;
    s32 firstWord;
    s32 secondWord;
    s32 pairsRemaining;
    u8 *src;
    u8 *dst;
    u8 entry[0x30];
    u8 buf[0x90];

    if (destination == NULL) {
        kAssertFail(D_005E4318, 0x7AF);
    }
    if (source == NULL) {
        kAssertFail(D_005E4318, 0x7B0);
    }
    v = ((DatPersonaRecord *)source)->exp;
    datPersonaInitRecord(entry, personaId);
    datPersonaPreviewLevelUp(entry, buf, v);
    datPersonaApplyLevelUp(entry, buf);
    if (v < 0) {
        kAssertFail(D_005E4318, 0x689);
    }
    ((DatPersonaRecord *)entry)->exp += v;
    src = source + 0xC;
    dst = entry + 0xC;
    for (i = 0; i < 8; i++) {
        ((u16 *)dst)[i] = ((u16 *)src)[i];
    }
    if (entry == NULL || source == NULL) {
        kAssertFail(D_005E4318, 0x778);
    }
    for (i2 = 0; i2 < 5; i2++) {
        *((u8 *)&((DatPersonaRecord *)entry)->statBonusA[i2]) = *((u8 *)&((DatPersonaRecord *)source)->statBonusA[i2]);
        *((u8 *)&((DatPersonaRecord *)entry)->statBonusB[i2]) = *((u8 *)&((DatPersonaRecord *)source)->statBonusB[i2]);
    }
    sourceWords = (s32 *)entry;
    destinationWords = (s32 *)destination;
    pairsRemaining = 6;
    do {
        firstWord = sourceWords[0];
        secondWord = sourceWords[1];
        sourceWords += 2;
        pairsRemaining--;
        destinationWords[0] = firstWord;
        destinationWords[1] = secondWord;
        destinationWords += 2;
    } while (pairsRemaining > 0);
    return 1;
}

// Adds the fixed-table skills of a party persona (ids 0xC0..0xD7) into its empty skill slots.
// FUN_0010D150
void datPersonaLearnFixedSkills(u8 *persona)
{
    s32 i;
    s32 j;
    s32 b;
    u16 n;
    u8 *entry;
    u16 id = ((DatPersonaRecord *)persona)->id;

    if (id >= 0xC0 && id < 0xD8) {
        b = 1;
    } else {
        b = 0;
    }
    if (b) {
        entry = (u8 *)iGpffffb3e4[id - 0xC0].events;
        for (i = 0; i < 0x20; i++) {
            if (((DatPersonaLearnEvent *)entry)[i].level == 0 && ((DatPersonaLearnEvent *)entry)[i].kind == 1) {
                n = ((DatPersonaLearnEvent *)entry)[i].skill;
                if (persona == NULL || (n & 0xFFFF) == 0) {
                    kAssertFail(D_005E4318, 0x6E0);
                }
                for (j = 0; j < 8; j++) {
                    if (((DatPersonaRecord *)persona)->skills[j] == 0) {
                        ((DatPersonaRecord *)persona)->skills[j] = n;
                        break;
                    }
                }
            }
        }
    } else {
        entry = (u8 *)iGpffffb3dc[id & 0xFFFF].events;
        for (i = 0; i < 0x10; i++) {
            if (((DatPersonaLearnEvent *)entry)[i].level == 0 && ((DatPersonaLearnEvent *)entry)[i].kind == 1) {
                n = ((DatPersonaLearnEvent *)entry)[i].skill;
                if (persona == NULL || (n & 0xFFFF) == 0) {
                    kAssertFail(D_005E4318, 0x6E0);
                }
                for (j = 0; j < 8; j++) {
                    if (((DatPersonaRecord *)persona)->skills[j] == 0) {
                        ((DatPersonaRecord *)persona)->skills[j] = n;
                        break;
                    }
                }
            }
        }
    }
}
