#ifndef FIELD_OBJECT_INTERNAL_H
#define FIELD_OBJECT_INTERNAL_H

#include "type.h"
#include "rw_types_internal.h"
#include "member_access.h"

/* FldUnit_UpdateEnemySlot copies this complete placement image from the
 * type-0x10 scene resource list in 42 paired-word transfers. */
typedef struct FieldUnitPlacement {
    u16 resourceId;                  /* Low 10 bits select the resource ID. */
    u8 unknown002[0x136];
    struct FieldUnitPlacement *next;
    u8 unknown13C[4];
    RwV3d position;
    f32 yawDegrees;
} FieldUnitPlacement;

/* Eight slots in D_007E80A0; setup, proximity tests, encounter selection,
 * grid reveal and minimap markers all consume the same records. */
typedef struct FieldUnitObject {
    s32 active;
    s32 flags;
    s32 mode;                       /* Stored by board restore; mode 1 excludes active encounters. */
    u16 resourceId;
    u16 placementIndex;
    FieldUnitPlacement placement;
    u8 *encounter;
    u8 *marker;
} FieldUnitObject;

enum { FIELD_UNIT_OBJECT_SLOT_COUNT = 8 };
typedef char FieldPlacementSizeCheck[sizeof(FieldUnitPlacement) == 0x150 ? 1 : -1];
typedef char FieldPlacementNextOffsetCheck[MEMBER_OFFSET(FieldUnitPlacement, next) == 0x138 ? 1 : -1];
typedef char FieldPlacementPositionOffsetCheck[MEMBER_OFFSET(FieldUnitPlacement, position) == 0x140 ? 1 : -1];
typedef char FieldPlacementYawOffsetCheck[MEMBER_OFFSET(FieldUnitPlacement, yawDegrees) == 0x14C ? 1 : -1];
typedef char FieldObjectSizeCheck[sizeof(FieldUnitObject) == 0x168 ? 1 : -1];
typedef char FieldObjectTableSizeCheck[FIELD_UNIT_OBJECT_SLOT_COUNT * sizeof(FieldUnitObject) == 0xB40 ? 1 : -1];
typedef char FieldObjectModeOffsetCheck[MEMBER_OFFSET(FieldUnitObject, mode) == 8 ? 1 : -1];
typedef char FieldObjectResourceOffsetCheck[MEMBER_OFFSET(FieldUnitObject, resourceId) == 0xC ? 1 : -1];
typedef char FieldObjectIndexOffsetCheck[MEMBER_OFFSET(FieldUnitObject, placementIndex) == 0xE ? 1 : -1];
typedef char FieldObjectPlacementOffsetCheck[MEMBER_OFFSET(FieldUnitObject, placement) == 0x10 ? 1 : -1];
typedef char FieldObjectPositionOffsetCheck[MEMBER_OFFSET(FieldUnitObject, placement.position) == 0x150 ? 1 : -1];
typedef char FieldObjectEncounterOffsetCheck[MEMBER_OFFSET(FieldUnitObject, encounter) == 0x160 ? 1 : -1];
typedef char FieldObjectMarkerOffsetCheck[MEMBER_OFFSET(FieldUnitObject, marker) == 0x164 ? 1 : -1];

/* D_007E8020: the selection producer clears 0x40 bytes and writes separate unit/object lists. */
typedef struct FieldUnitNearbySelection {
    u8 *units[8], *objects[8];
} FieldUnitNearbySelection;
typedef char FieldNearbyObjectsOffsetCheck[MEMBER_OFFSET(FieldUnitNearbySelection, objects) == 0x20 ? 1 : -1];
typedef char FieldNearbySelectionSizeCheck[sizeof(FieldUnitNearbySelection) == 0x40 ? 1 : -1];

#endif
