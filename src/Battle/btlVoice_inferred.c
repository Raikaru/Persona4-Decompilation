#include "dat_calc_enemy_table_flag_internal.h"
#include "btl_unit_motion_request_internal.h"
#include "btl_unit_anim_packet_internal.h"
#include "dat_calc_clear_buffs_internal.h"
#include "btl_camera_unit_animation_internal.h"
#include "btl_formation_release_internal.h"
#include "btl_action_presentation_internal.h"
#include "btl_target_quat_internal.h"
#include "dat_calc_status_internal.h"
#include "dat_calc_death_internal.h"
#include "btl_unit_sphere_internal.h"
#include "btl_unit_internal.h"
#include "rw_types_internal.h"
#include "member_access.h"
#include "btl_skill_target_internal.h"
#include "btl_motion_internal.h"
#include "include_asm.h"
#include "sdk_task_registration.h"
#include "type.h"
#include "btl_skill_internal.h"
#include "btl_cond_internal.h"
#include "effect_instance_internal.h"
#include "btl_effect_internal.h"
#include "btl_action_internal.h"
#include "btl_camera_preset_internal.h"
typedef struct BtlTarget BtlTarget;
typedef struct BtlCamera BtlCamera;
typedef struct BtlUnitStateWork BtlUnitStateWork;
typedef struct BtlUnit BtlUnit;
typedef struct BtlPacket BtlPacket;
typedef struct DatUnit DatUnit;
typedef struct KwlnTask KwlnTask;
typedef struct Model Model;
typedef struct RwMatrix RwMatrix;
extern u8 *iGpffff9db0;
extern u8 D_006355C0[], D_006355E0[], D_00635600[];
/* Retail forwards the matrix result as well as all three inputs. */
typedef struct BtlAction BtlAction;
extern void btlActionRunPresentation(u8 *action);
extern void btlActionRunMotionSequence(u8 *action);
extern RwRGBA iGpffffb45c;
extern char D_007636C0[8];
extern char D_007636C8[8];
extern char D_007636D0[8];
extern u8 D_0062E070[];
extern void btlCameraUpdateEffectList(u8 *camera);


extern u8 D_006290F0[];

extern u8 D_00629698[];
extern void *(*jtbl_008873E8[])(u32 size, u32 align);

extern u8 D_00795F20[];
extern u8 D_006296D0[];
extern u8 D_008C0240[0x94];
extern u8 D_00635560[], D_00635580[];
extern u8 iGpffffa4d8[4];

extern u8 D_00629640[];
extern u8 D_00629738[];
extern void btlCameraFrameTarget(u8 *camera, f32 distanceOffset, f32 duration);
extern u16 btlTargetGetUnitIndex(BtlTarget *target);
extern f32 RwV3dNormalize(RwV3d *out, const RwV3d *in);
extern f32 func_003e41e0(f32 *out, f32 *in);
extern RwV3d *RtQuatTransformVectors(RwV3d *out, const RwV3d *in, s32 count, const RtQuat *rotation);
extern f32 btlTargetAngleBetween(u8 *first, u8 *second, u8 *point, u8 *projection);
extern f32 fGpffff80fc;
extern f32 fGpffff80dc;
extern f32 tanf(f32 angle);
extern u32 btlCameraClampOffsetToLimit(f32 *pose, f32 *clampedPosition);
extern f32 fGpffff8110;
extern u8 D_0060A100[];
extern f32 fGpffff8100;
extern f32 fGpffff810c;
extern f32 fGpffff8128;
extern f32 fGpffff813c;
extern f32 fGpffff809c;
extern f32 fGpffff8030;
extern f32 fGpffff803c;
extern f32 fGpffff8098;
extern f32 fGpffff8118;
extern f32 fGpffff8174;
extern f32 fGpffff8178;
extern f32 fGpffff817c;
extern void btlCameraFrameActorTarget(u8 *camera, f32 heightScale, f32 scale, f32 distanceOffset, f32 duration);
extern s32 btlActionSkillReachesTargets(u8 *action);

extern u8 D_006296B0[];
extern u8 D_006296E8[];

extern u8 D_00629700[];


extern u8 *DAT_0076449c; /* active battle context */
extern void btlCameraFrameAim(u8 *camera);
extern void btlUnitSetChildValue(BtlUnitStateWork *work, u16 value);
extern void btlUnitFaceTarget(BtlUnit *unit, const RwV3d *target);
extern s32 btlCameraSelectMode(u8 *camera);
extern void btlCameraUpdateMode(u8 *camera);
extern s32 btlUnitSkillBlocked(u8 *action, u8 *subordinate);
extern void btlCameraSelectEncounterPreset(u8 *camera);

extern u8 *btlUnitRecordFindByActionUID(u64 uid, u64 mask);
extern void datSetFlag(s32 flagId, s32 enabled);
extern u8 *btlActionFindByUnit(s32 unit);


extern void (*jtbl_008873EC[])(void *arg0);
extern void btlCameraLookAtQuat(void *out, const void *first, const void *second, const void *config);
extern void btlMainCurveReset(u16 *curve, f32 *pose);
extern void btlCameraCopyPoseSnapshot(f32 *destination, f32 *source);
extern void btlCameraCopyPose(f32 *destination, f32 *source);
extern void btlMainCurveSetPoses(u16 *curve, f32 *firstPose, f32 *lastPose, u16 mode);
extern void btlCameraSetDuration(u8 *work, f32 value);
extern u32 datCalcRandomBelow(u32 limit);
extern u8 D_0060A0E0[];
extern u8 D_006348B0[];
extern u8 D_00634CB0[];
extern u8 D_006350B0[];
extern u8 *iGpffffb414;
extern u8 D_0062A5F0[];
extern u8 D_0062AD40[];
extern u8 D_0062B490[];
extern u8 D_0062BBE0[];
extern u8 D_0062C330[];
extern s32 btlActionGetActiveOrQueueFront(void);
extern f32 fGpffff834c;
extern void btlUnitGetGridSphereCenter(BtlUnit *unit, RwV3d *dst);
extern void btlTargetPositionToCell(s16 *outX, s16 *outZ, f32 *position);
extern u8 *iGpffffb3e0; /* child visual records, stride 0x58 */
extern s32 btlActionHasNoTargetClass(u32 action);

extern u8 *btlCameraCreateSetStatePacket(u8 *action, s32 state);
extern s64 btlPacketEnqueue(u8 *context, u32 value);
extern u8 *btlPacketCreateEffectCounter(s32 effect, s32 limit);
extern void btlCameraStartEffect(u8 *camera, u8 *script, s32 options);
extern void btlCameraSetupActionGeometry(u8 *action, u8 *first, f32 *second, f32 radius, u16 mode);
extern u8 D_00632240[];
extern u8 *btlUnitFindInSideById(s32 genus, s32 characterId);
extern void btlUnitHideModel(u8 *unit);
extern u8 D_0062D920[];
extern s32 btlFormationAllocWork(u32 mode);
extern u8 *btlFormationGetRecord(s32 index);
extern void btlFormationCopyRecord(int destination, u32 source);
extern BtlPacket *btlUnitCreateColorPacket(BtlUnit *unit, u32 targetColor, s16 startFrame, s16 duration, u8 mode, u8 flags);
extern void btlTargetClearResultBuffer(u8 *result);
extern BtlPacket *btlTargetCreateDataPacket(s32 source, s32 action, const void *result, u16 effect, u16 targetFlags);
extern BtlPacket *btlUnitCreateMotionSettlePacket(BtlUnit *unit);
extern BtlPacket *btlSoundCreateStreamPacket(u16 channel, const char *streamName);
extern BtlPacket *btlFormationCreatePacket(u32 formation, u32 sourceUnit, u32 targetUnit, u16 side, u32 flags);
extern u8 D_006354B0[];
extern u8 *iGpffffb444;
extern u8 *iGpffffb3ac; /* active battle context */
extern void btlCameraFrameActionCutscene(u8 *camera);
extern u8 D_00629750[], D_00629EA0[], D_0062CA80[], D_0062D1D0[];
extern u8 D_0062E7C0[], D_0062EF10[], D_0062F660[], D_0062FDB0[];
extern u8 D_00630500[], D_00630C50[], D_006313A0[], D_00631AF0[];
extern u8 D_006355A0[];

extern BtlPacket *btlEffectCreateSpriteFramePacket(u32 sprite, u16 frame);
extern BtlPacket *btlSoundCreateChannelCuePacket(u16 channel, u16 cue, u16 variant);
extern BtlPacket *btlUnitCreateRotateTowardUnitPacket(BtlUnit *unit, BtlUnit *targetUnit, u32 flags);
extern BtlPacket *btlUnitCreateRotatePacket(BtlUnit *unit, const RwV3d *rot, u32 flags);
extern BtlPacket *btlUnitCreateMovePacket(BtlUnit *unit, const RwV3d *targetPos, f32 speed, u32 flags);
extern s32 datCalcIsGuarding(u16 *unitFlags);
extern s32 btlUnitSlotValueOrOne(s32 unitId);
extern u8 D_006354C0[], D_006354D0[], D_00635500[];
extern BtlPacket *btlFormationCreateSlotPacket(u16 groupMask, u16 flags);
extern f32 fGpffff80e4;
extern s32 CrossfadeRequest(s16 frameLimit);

/* Inferred translation unit (no __FILE__ evidence); boundaries taken from scheduling gaps, covering
 * functions 00225e50-0022ae00. */

extern void btlCameraSelectEncounterPreset(u8 *camera);
extern void btlCameraFrameTarget(u8 *camera, f32 distanceOffset, f32 duration);
extern u8 *btlFormationGetRecord(s32 index);
extern s32 btlUnitSkillBlocked(u8 *action, u8 *subordinate);
extern s32 datCalcIsGuarding(u16 *unitFlags);
extern void btlMainApplyUnitBaseColors(u8 *unit);
/* Allow camera cuts unless the action genus and current battle state prohibit them. */
static inline s32 btlVoiceAllowsCameraCut(u8 *action)
{
    u16 battle;

    if (action == NULL) {
        return 1;
    }
    if (((BtlUnit *)((u8 *)((BtlAction *)action)->unit))->genus == 0) {
        battle = ((BtlBattleState *)iGpffffb3ac)->camera.stateHistory[0];
        switch (battle) {
        case 0x21:
        case 0x22:
            return 0;
        }
    } else {
        battle = ((BtlBattleState *)iGpffffb3ac)->camera.stateHistory[0];
        switch (battle) {
        case 0x16:
        case 0x24:
            return 0;
        }
    }
    return 1;
}
/* Find a player unit in the second battle roster, returning zero for other genera. */
static inline u16 btlUnitRosterIndex(u8 *unit)
{
    u8 *node;
    u16 index;

    if (((BtlUnit *)unit)->genus != 0) {
        return 0;
    }
    index = 0;
    for (node = (u8 *)((BtlBattleState *)iGpffffb3ac)->unitLists[1]; node != NULL; node = (u8 *)((BtlUnit *)node)->prevUnit) {
        if (unit == node) {
            break;
        }
        index++;
    }
    return index;
}
#pragma push
#pragma pop
#pragma push
#pragma pop
#pragma push
#pragma pop
/* Ticks the camera's aim on the actor during the current action. */
// FUN_00225E50
void btlCameraTickAimOnActor(u8 *camera)
{
    s32 actionAddress;

    actionAddress = *(s32 *)&((BtlCamera *)camera)->action;
    if ((((actionAddress != 0) && ((((BtlAction *)actionAddress)->unk_1a & 1) != 0)) &&
         (((BtlUnit *)(*(s32 *)&((BtlAction *)actionAddress)->unit))->genus != 0)) &&
        (((actionAddress != 0) && ((((BtlAction *)actionAddress)->unk_1a & 1) != 0)) &&
         (*(u16 *)&((BtlBattleState *)DAT_0076449c)->boss.unk68 == 1))) {
        btlCameraFrameAim(camera);
    }
}

// Frame the camera for the action cutscene.
// FUN_00225EC0
void btlCameraFrameActionCutscene(u8 *camera)
{
    BtlUnit *unitOwner;
    BtlCamera *cameraWork = (BtlCamera *)camera;
    /* measured: retail reloads repeated camera, action and unit fields instead of caching them. */
    extern f32 btlUnitGetGroupBounds(u32 groupFlags, u32 excludedFlags, void *outCenter, f32 *outTop, void *outBottom, u32 options);
    extern f32 RwV3dNormalize(RwV3d *out, const RwV3d *in);
    extern f32 tanf(f32 x);
    extern void btlCameraFrameStatusRoll(u8 *camera, f32 firstFactor, f32 secondFactor);
    extern void btlAct_ENEMY_ALL(u8 *camera);
    extern void btlMainApplyUnitBaseColors(u8 *unit);
    struct PosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    };
    struct PosePair poses;
    struct PosePair selectedPresetPose;
    struct PosePair fallbackPresetPose;
    f32 top;
    RwV3d groupCenter;
    RwV3d unitCenter;
    RwV3d point;
    RwV3d delta;
    u8 *record;
    u8 *unit;
    u8 *action;
    s32 specialPose;
    s32 allowCut;
    f32 radius;
    f32 height;
    f32 scale;
    f32 px;
    f32 py;
    f32 pz;
    f32 len;
    u32 frames;

    action = *(u8 **)&((BtlCamera *)camera)->action;
    allowCut = btlVoiceAllowsCameraCut(action);
    specialPose = 0;
    unit = *(u8 **)&((BtlAction *)action)->unit;
    unitOwner = (BtlUnit *)unit;
    radius = ((BtlUnit *)unit)->sphereRadius * ((BtlUnit *)unit)->scale;
    switch (*(u16 *)&((BtlBattleState *)iGpffffb3ac)->camera.stateHistory[0]) {
    case 10:
        if (*(s32 *)&((BtlBattleState *)iGpffffb3ac)->boss.cameraActionId == *(s32 *)&((BtlAction *)action)->id) {
            if (*(s32 *)&((BtlBattleState *)iGpffffb3ac)->boss.cameraGeometryActive != 0 && datCalcChkBadStatus((struct DatUnit *)(*(s32 *)&((BtlUnit *)unit)->datUnit), 0x100) == 0) {
                btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 8);
            }
            return;
        }
        break;
    }
    *(s32 *)&((BtlBattleState *)iGpffffb3ac)->boss.cameraActionId = *(s32 *)&((BtlAction *)action)->id;
    *(s32 *)&((BtlBattleState *)iGpffffb3ac)->boss.cameraGeometryActive = 0;
    btlCameraCopyPose((f32 *)&poses.first, (f32 *)(camera + 0x9C));
    if (((BtlUnit *)unit)->genus == 0) {
        btlUnitGetGroupBounds(2, 1, &groupCenter, NULL, NULL, 1);
        btlUnitGetSphereWorldCenter((struct BtlUnit *)(unit), (struct RwV3d *)((f32 *)&unitCenter));
        unitCenter.y = 0.0f;
        groupCenter.y = 0.0f;
        delta.x = unitCenter.x - groupCenter.x;
        delta.y = unitCenter.y - groupCenter.y;
        delta.z = unitCenter.z - groupCenter.z;
        len = RwV3dNormalize(&delta, &delta);
        scale = fGpffff80fc * len;
        px = delta.x;
        px *= scale;
        py = delta.y;
        py *= scale;
        pz = delta.z;
        pz *= scale;
        groupCenter.x = groupCenter.x + px;
        groupCenter.y = groupCenter.y + py;
        groupCenter.z = groupCenter.z + pz;
        point.x = unitCenter.x;
        height = ((BtlUnit *)unit)->unk_8c * unitOwner->scale;
        point.y = point.y + fGpffff8100 * height;
        point.z = unitCenter.z;
        btlCameraLookAtQuat(&poses.secondRotation, &point, &groupCenter, D_0060A0E0);
        len = tanf(0.5f * ((BtlCamera *)camera)->fovRad);
        radius = (4.0f * radius) / len;
        delta.x = point.x - groupCenter.x;
        delta.y = point.y - groupCenter.y;
        delta.z = point.z - groupCenter.z;
        RwV3dNormalize(&delta, &delta);
        poses.second.x = point.x + delta.x * radius;
        poses.second.y = point.y + delta.y * radius;
        poses.second.z = point.z + delta.z * radius;
        if (!(poses.second.y <= 700.0f)) {
            specialPose = 1;
        }
    } else {
        if (datCalcEnemyHasTableFlag((struct DatUnit *)((u8 *)((BtlUnit *)unit)->datUnit)) != 0) {
            if (datCalcChkBadStatus((struct DatUnit *)(*(s32 *)&unitOwner->datUnit), 0x100000) == 0) {
                record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + 0x718;
                btlCameraLookAtQuat(&selectedPresetPose.firstRotation, record + 4, record + 0x10, D_0060A0E0);
                selectedPresetPose.first = ((BtlCameraPresetRecord *)record)->firstPosition;
                btlCameraLookAtQuat(&selectedPresetPose.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
                selectedPresetPose.second = ((BtlCameraPresetRecord *)record)->secondPosition;
                frames = *(u16 *)record;
                scale = (f32)frames / 30.0f;
                btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24), (f32 *)&selectedPresetPose.first, (f32 *)&selectedPresetPose.second, 1);
                btlCameraSetDuration(iGpffffb3ac + 0x24, scale);
                btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
            } else {
                record = (u8 *)((BtlBattleState *)iGpffffb3ac)->boss.recordTable + 0x618;
                btlCameraLookAtQuat(&fallbackPresetPose.firstRotation, record + 4, record + 0x10, D_0060A0E0);
                fallbackPresetPose.first = ((BtlCameraPresetRecord *)record)->firstPosition;
                btlCameraLookAtQuat(&fallbackPresetPose.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
                fallbackPresetPose.second = ((BtlCameraPresetRecord *)record)->secondPosition;
                frames = *(u16 *)record;
                scale = (f32)frames / 30.0f;
                btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24), (f32 *)&fallbackPresetPose.first, (f32 *)&fallbackPresetPose.second, 1);
                btlCameraSetDuration(iGpffffb3ac + 0x24, scale);
                btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
            }
            return;
        }
        btlUnitGetGroupBounds(2, 1, &unitCenter, &top, NULL, 1);
        btlUnitGetSphereWorldCenter((struct BtlUnit *)(unit), (struct RwV3d *)((f32 *)&groupCenter));
        poses.second = poses.first;
        if (poses.second.y < 1.25f * top) {
            poses.second.y = 1.25f * top;
        }
        btlCameraLookAtQuat(&poses.secondRotation, &poses.second, &groupCenter, D_0060A0E0);
    }
    len = btlTargetQuatAngle((struct BtlTargetQuaternionHolder *)(&poses.firstRotation), (struct BtlTargetQuaternionHolder *)(&poses.secondRotation));
    if (specialPose != 0 || (!(len <= fGpffff80e4) && allowCut == 1)) {
        btlMainApplyUnitBaseColors(NULL);
        if (unitOwner->genus == 1 && datCalcEnemyHasTableFlag((struct DatUnit *)((u8 *)((BtlUnit *)unit)->datUnit)) != 0) {
            btlCameraFrameStatusRoll(camera, 2.25f, 2.0f);
        } else {
            btlAct_ENEMY_ALL(camera);
        }
        if (datCalcChkBadStatus((struct DatUnit *)(*(s32 *)&((BtlUnit *)unit)->datUnit), 0x100) == 0) {
            btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 1);
            btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 8);
        } else {
            btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
        }
        *(s32 *)&((BtlBattleState *)iGpffffb3ac)->boss.cameraGeometryActive = 1;
        return;
    }
    if (poses.first.y < 25.0f) {
        poses.first.y = 25.0f;
    }
    if (poses.second.y < 25.0f) {
        poses.second.y = 25.0f;
    }
    btlMainCurveSetPoses((u16 *)camera, (f32 *)&poses.first, (f32 *)&poses.second, 1);
    if (allowCut != 0) {
        scale = 2.5f;
    } else {
        scale = 1.25f;
    }
    btlCameraSetDuration(camera, scale);
}

// Frame the camera on the actor and target pair with height and scale.
// FUN_002266B0
/* measured: with scalarization off, retail keeps the real stores of the horizontal vector
 * components. */
#pragma opt_scalarize off
void btlCameraFrameActorTarget(u8 *camera, f32 heightScale, f32 scale, f32 distanceOffset, f32 duration)
{
    BtlUnit *targetOwner;
    BtlCamera *cameraWork = (BtlCamera *)camera;
    /* measured: retail reloads the owner and dimension fields instead of caching typed values. */
    RwV3d actorPosition;
    RwV3d targetPosition;
    RwV3d targetSnapshot;
    RwV3d center;
    RwV3d direction;
    RwV3d eye;
    RwV3d originalDirection;
    f32 targetXZ[2];
    f32 projected[2];
    f32 eyeXZ[2];
    f32 centerXZ[2];
    f32 previousView[2];
    f32 perpendicular[2];
    struct CameraPosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    } poses;
    u8 *actor;
    u8 *target;
    u16 skill;
    f32 actorHeight;
    f32 separation;
    f32 centerOffset;
    f32 targetRadius;
    f32 lateralRadius;
    f32 side;
    f32 targetZ;
    f32 targetY;
    f32 fitRadius;
    f32 distance;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    f32 endDistance;

    actor = *(u8 **)&((BtlAction *)(*(u8 **)&((BtlCamera *)camera)->action))->unit;
    target = *(u8 **)&((BtlAction *)(*(u8 **)&((BtlAction *)((u8 *)((BtlCamera *)camera)->action))->unk_38))->unit;
    targetOwner = (BtlUnit *)target;
    btlUnitGetSphereWorldCenter((BtlUnit *)actor, &actorPosition);
    btlUnitGetSphereWorldCenter((BtlUnit *)target, &targetPosition);
    actorHeight = ((BtlUnit *)actor)->unk_8c * ((BtlUnit *)actor)->scale;
    actorPosition.y = (0.0f + actorPosition.y) + heightScale * actorHeight;
    if (!((0.0f + actorPosition.y) + 0.5f * actorHeight < 450.0f)) {
        actorPosition.y = (0.0f + actorPosition.y) - fGpffff8030 * actorHeight;
    }
    direction.x = actorPosition.x - targetPosition.x;
    direction.y = actorPosition.y - targetPosition.y;
    direction.z = actorPosition.z - targetPosition.z;
    separation = RwV3dNormalize(&direction, &direction);
    previousView[0] = ((BtlCamera *)camera)->pose.pos.x - actorPosition.x;
    previousView[1] = ((BtlCamera *)camera)->pose.pos.z - actorPosition.z;
    func_003e41e0(previousView, previousView);
    centerOffset = fGpffff8128 * separation;
    center.x = direction.x * centerOffset;
    center.y = direction.y * centerOffset;
    center.z = direction.z * centerOffset;
    center.x = center.x + targetPosition.x;
    center.y = center.y + targetPosition.y;
    center.z = center.z + targetPosition.z;
    perpendicular[0] = direction.x;
    perpendicular[1] = direction.z;
    targetSnapshot = targetPosition;
    targetRadius = ((BtlUnit *)target)->sphereRadius;
    targetRadius = targetRadius * ((BtlUnit *)target)->scale;
    lateralRadius = 1.5f * targetRadius;
    {
        f32 x = perpendicular[0];
        perpendicular[0] = perpendicular[1];
        perpendicular[1] = -x;
    }
    side = perpendicular[0] * previousView[0] + perpendicular[1] * previousView[1];
    targetY = targetSnapshot.y;
    eye.y = (0.0f + targetY) + 0.25f * (((BtlUnit *)target)->unk_8c * ((BtlUnit *)target)->scale);
    if (!(side < 0.0f)) {
        eye.x = (0.0f + targetSnapshot.x) + direction.z * lateralRadius;
        targetZ = targetSnapshot.z;
        eye.z = (0.0f + targetZ) - direction.x * lateralRadius;
    } else {
        eye.x = (0.0f + targetSnapshot.x) - direction.z * lateralRadius;
        targetZ = targetSnapshot.z;
        eye.z = (0.0f + targetZ) + direction.x * lateralRadius;
    }
    originalDirection = direction;
    btlCameraLookAtQuat(&poses.firstRotation, &eye, &center, D_0060A0E0);
    RtQuatTransformVectors(&direction, (const RwV3d *)D_0060A100, 1, &poses.firstRotation);
    centerXZ[0] = center.x;
    centerXZ[1] = center.z;
    eyeXZ[0] = eye.x;
    eyeXZ[1] = eye.z;
    targetXZ[0] = targetSnapshot.x;
    targetXZ[1] = targetZ;
    fitRadius = btlTargetAngleBetween((u8 *)centerXZ, (u8 *)eyeXZ, (u8 *)targetXZ, (u8 *)projected);
    fitRadius = (0.0f + fitRadius) + scale * (targetOwner->sphereRadius * targetOwner->scale);
    eye.x = projected[0];
    eye.y = targetY;
    eye.z = projected[1];
    distance = fitRadius / tanf(fGpffff8110 * (0.5f * ((BtlCamera *)camera)->fovRad));
    if (distance < 200.0f) {
        distance = 200.0f;
    }
    skill = ((BtlAction *)((u8 *)cameraWork->action))->unk_6e;
    if (skill < 0x1B8) {
        BtlSkillFlags *table = iGpffffb3bc;
        if ((table[skill].flags & 0x400) != 0) {
            distance = distance + 150.0f;
        }
    }
    stepX = direction.x * (distance - 15.0f);
    stepY = direction.y * (distance - 15.0f);
    stepZ = direction.z * (distance - 15.0f);
    if (!(side < 0.0f)) {
        f32 radius = targetOwner->sphereRadius * targetOwner->scale;
        eye.x = (0.0f + eye.x) - originalDirection.z * radius;
        eye.z = (0.0f + eye.z) + originalDirection.x * radius;
    }
    eye.y = (0.0f + targetY) + 0.25f * (targetOwner->unk_8c * targetOwner->scale);
    poses.first.x = eye.x + stepX;
    poses.first.y = eye.y + stepY;
    poses.first.z = eye.z + stepZ;
    poses.secondRotation = poses.firstRotation;
    endDistance = 100.0f + (distance + distanceOffset);
    poses.second.x = (0.0f + eye.x) + direction.x * endDistance;
    poses.second.y = (0.0f + eye.y) + direction.y * endDistance;
    poses.second.z = (0.0f + eye.z) + direction.z * endDistance;
    if (poses.first.y < 25.0f) {
        poses.first.y = 25.0f;
    }
    if (poses.second.y < 25.0f) {
        poses.second.y = 25.0f;
    }
    btlCameraClampOffsetToLimit((f32 *)&poses.first, (f32 *)&poses.first);
    btlCameraClampOffsetToLimit((f32 *)&poses.second, (f32 *)&poses.second);
    btlCameraSetupActionGeometry((u8 *)cameraWork->action, actor + 4, (f32 *)(target + 4), 50.0f, 3);
    btlMainCurveSetPoses((u16 *)camera, (f32 *)&poses.first, (f32 *)&poses.second, 1);
    btlCameraSetDuration(camera, duration);
}

// Tick the camera mode state machine.
// FUN_00226C40
/* measured: retail reloads the child and count fields instead of caching them, keeping the larger
 * frame; common-subexpression elimination must stay off. */
#pragma opt_common_subs off
void btlCameraTickModeState(u8 *camera)
{
    RwRGBA color;
    struct CameraPosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    } selected, player, other;
    f32 duration;
    u8 *action;
    u8 *unit;
    u8 *subordinate;
    u8 *target;
    u8 *node;
    u8 *record;
    u32 index;
    u32 ordinal;
    u16 partyIndex;
    u16 variant;
    u32 frames;
    s32 matchesSubordinate;

    action = *(u8 **)&((BtlCamera *)camera)->action;
    unit = *(u8 **)&((BtlAction *)action)->unit;
    subordinate = *(u8 **)&((BtlUnit *)unit)->childUnit;
    if (action != NULL && ((BtlUnit *)unit)->genus == 0) {
        index = 0;
        while ((action = *(u8 **)&((BtlCamera *)camera)->action),
               (u16)index < ((BtlAction *)action)->unk_6a) {
            target = (u8 *)((BtlAction *)action)->targets[(u16)index];
            target = *(u8 **)&((BtlAction *)target)->unit;
            if (((BtlUnit *)target)->genus == 1) {
                btlUnitFaceTarget((BtlUnit *)target, (const RwV3d *)(unit + 4));
            }
            index = (u16)(index + 1);
        }
    }
    ((BtlCamera *)camera)->frameMode = btlCameraSelectMode(camera);
    matchesSubordinate = subordinate != NULL &&
        btlUnitSkillBlocked(*(u8 **)&((BtlCamera *)camera)->action, subordinate) != 0;
    if (matchesSubordinate && ((BtlCamera *)camera)->frameMode != 1) {
        btlUnitHideModel(subordinate);
        color.red = ((BtlUnit *)subordinate)->cols[0].red;
        color.green = ((BtlUnit *)subordinate)->cols[0].green;
        color.blue = ((BtlUnit *)subordinate)->cols[0].blue;
        color.alpha = 0;
        btlUnitSetColor((BtlUnit *)subordinate, color);
    }
    btlUnitSetChildValue((BtlUnitStateWork *)subordinate, 0);
    switch (((BtlCamera *)camera)->frameMode) {
    case 0:
    case 1:
    case 2:
    case 4:
        btlCameraUpdateMode(camera);
        action = *(u8 **)&((BtlCamera *)camera)->action;
        if (((BtlAction *)action)->unk_6a != 1) {
            break;
        }
        if (((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->genus != 0) {
            break;
        }
        target = *(u8 **)&((BtlAction *)action)->unk_38;
        if (action == target) {
            break;
        }
        if (((BtlUnit *)(*(u8 **)&((BtlAction *)target)->unit))->genus != 0) {
            break;
        }
        btlCameraSetupActionGeometry(action, NULL, NULL, 0.0f, 8);
        break;
    case 3:
    case 5:
        action = *(u8 **)&((BtlCamera *)camera)->action;
        unit = *(u8 **)&((BtlAction *)action)->unit;
        variant = datCalcRandomBelow(2);
        if (((BtlUnit *)unit)->genus != 0) {
            partyIndex = 0;
        } else {
            ordinal = 0;
            node = ((BtlBattleState *)iGpffffb3ac)->unitLists[1];
            while (node != NULL) {
                if (unit == node) {
                    break;
                }
                ordinal = (u16)(ordinal + 1);
                node = *(u8 **)&((BtlUnit *)node)->prevUnit;
            }
            partyIndex = (u16)ordinal;
        }
        record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable +
                 (u16)partyIndex * 0x68 + (u16)variant * 0x34 + 0x3A8;
        btlCameraLookAtQuat(&selected.firstRotation, record + 4, record + 0x10, D_0060A0E0);
        selected.first = ((BtlCameraPresetRecord *)record)->firstPosition;
        btlCameraLookAtQuat(&selected.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
        selected.second = ((BtlCameraPresetRecord *)record)->secondPosition;
        frames = *(u16 *)record;
        duration = (f32)frames / 30.0f;
        btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                      (f32 *)&selected.first, (f32 *)&selected.second, 1);
        btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        btlCameraSetupActionGeometry(*(u8 **)&((BtlCamera *)camera)->action, NULL, NULL, 0.0f, 0x100);
        break;
    case 6:
        action = *(u8 **)&((BtlCamera *)camera)->action;
        if ((((BtlAction *)action)->unk_1a & 1) == 0) {
            break;
        }
        if (*(u8 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->genus == 0) {
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + 0x618;
            btlCameraLookAtQuat(&player.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            player.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&player.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            player.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&player.first, (f32 *)&player.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        } else {
            variant = datCalcRandomBelow(2);
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x64C;
            btlCameraLookAtQuat(&other.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            other.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&other.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            other.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&other.first, (f32 *)&other.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        }
        btlCameraSetupActionGeometry(*(u8 **)&((BtlCamera *)camera)->action, NULL, NULL, 0.0f, 0x100);
        break;
    default:
        break;
    }
}

#pragma opt_common_subs on
// Apply the camera mode selected for the current action.
// FUN_00227230
void btlCameraApplyMode(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    /* Later camera, action and table fields are reloaded rather than cached, as retail does. */
    struct CameraPosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    } selected, player, other;
    f32 duration;
    u8 *action;
    u8 *record;
    u16 targetFlags;
    u16 variant;
    u32 frames;

    ((BtlCamera *)camera)->frameMode = btlCameraSelectMode(camera);
    targetFlags = btlTargetGetUnitIndex((BtlTarget *)(*(u8 **)&((BtlCamera *)camera)->action + 0x38));
    ((BtlCamera *)camera)->animationUnit = 0;
    action = (u8 *)cameraWork->action;
    if ((((BtlAction *)action)->unk_1a & 0x10) != 0) {
        btlUnitSetChildValue(*(BtlUnitStateWork **)&((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->childUnit, 1);
    }
    switch (cameraWork->frameMode) {
    case 0:
        break;
    case 1:
        action = (u8 *)cameraWork->action;
        if ((((BtlAction *)action)->unk_1a & 0x10) != 0) {
            btlCameraUpdateMode(camera);
            break;
        }
    case 2:
        if (((u16)targetFlags & 2) == 0) {
            btlCameraFrameActorTarget(camera, 0.0f, 3.0f, 0.0f, 2.0f);
            break;
        }
    case 4:
        if (((u16)targetFlags & 2) == 0) {
            if (datCalcEnemyHasTableFlag((struct DatUnit *)(*(u8 **)&((BtlUnit *)(*(u8 **)&((BtlAction *)((u8 *)cameraWork->action))->unit))->datUnit)) != 0 &&
                btlActionSkillReachesTargets((u8 *)cameraWork->action) != 0) {
                btlCameraFrameTarget(camera, 0.0f, 0.75f);
                break;
            }
            btlCameraFrameActorTarget(camera, 0.0f, 3.0f, 0.0f, 2.0f);
            break;
        }
    case 3:
    case 5:
        if (((u16)targetFlags & 2) != 0) {
            variant = datCalcRandomBelow(2);
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x5B0;
            btlCameraLookAtQuat(&selected.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            selected.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&selected.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            selected.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&selected.first, (f32 *)&selected.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
            btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
            break;
        }
    case 6:
        action = (u8 *)cameraWork->action;
        if ((((BtlAction *)action)->unk_1a & 1) == 0) {
            break;
        }
        if (((BtlUnit *)((u8 *)((BtlAction *)action)->unit))->genus == 0) {
            record = (u8 *)((BtlBattleState *)iGpffffb3ac)->boss.recordTable + 0x618;
            btlCameraLookAtQuat(&player.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            player.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&player.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            player.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&player.first, (f32 *)&player.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        } else {
            variant = datCalcRandomBelow(2);
            record = (u8 *)((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x64C;
            btlCameraLookAtQuat(&other.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            other.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&other.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            other.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&other.first, (f32 *)&other.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        }
        btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
        break;
    default:
        break;
    }
}

// Tick a camera unit animation until it finishes.
// FUN_00227770
void btlCameraTickUnitAnim(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    /* animationUnit is reloaded from the camera after the query call, as retail does. */
    u8 *action;
    u8 *animationUnit;

    animationUnit = *(u8 **)&((BtlCamera *)camera)->animationUnit;
    if (animationUnit != NULL) {
        action = *(u8 **)&((BtlCamera *)camera)->action;
        if ((action != NULL) &&
            ((((BtlAction *)action)->unk_1a & 1) != 0) &&
            (btlCameraUnitAnimFinished((struct BtlCamera *)(camera), (struct BtlUnit *)(animationUnit)) != 0)) {
            btlUnitSetChildValue((BtlUnitStateWork *)cameraWork->animationUnit, ((BtlCamera *)camera)->animationValue);
        }
    }
}

// Apply the party-member camera pose by ordinal.
// FUN_002277E0
/* measured: common subexpressions off keeps the 16-bit ordinal mask on each use instead of sharing
 * one. Each pose pair is two contiguous seven-float poses, without padding. */
#pragma opt_common_subs off
void btlCameraApplyPartyPose(u8 *camera)
{
    RwRGBA color;
    struct CameraPosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    } selected, player, other;
    f32 duration;
    u8 *action;
    u8 *unit;
    u8 *subordinate;
    u8 *target;
    u8 *node;
    u8 *record;
    u32 index;
    u32 ordinal;
    u16 partyIndex;
    u16 variant;
    u32 frames;
    s32 matchesSubordinate;

    action = *(u8 **)&((BtlCamera *)camera)->action;
    unit = *(u8 **)&((BtlAction *)action)->unit;
    subordinate = *(u8 **)&((BtlUnit *)unit)->childUnit;
    if (action != NULL && ((BtlUnit *)unit)->genus == 0) {
        index = 0;
        while ((action = *(u8 **)&((BtlCamera *)camera)->action),
               (u16)index < ((BtlAction *)action)->unk_6a) {
            target = (u8 *)((BtlAction *)action)->targets[(u16)index];
            target = *(u8 **)&((BtlAction *)target)->unit;
            if (((BtlUnit *)target)->genus == 1) {
                btlUnitFaceTarget((BtlUnit *)target, (const RwV3d *)(unit + 4));
            }
            index = (u16)(index + 1);
        }
    }
    ((BtlCamera *)camera)->frameMode = btlCameraSelectMode(camera);
    matchesSubordinate = subordinate != NULL &&
        btlUnitSkillBlocked(*(u8 **)&((BtlCamera *)camera)->action, subordinate) != 0;
    if (matchesSubordinate && ((BtlCamera *)camera)->frameMode != 1) {
        btlUnitHideModel(subordinate);
        color.red = ((BtlUnit *)subordinate)->cols[0].red;
        color.green = ((BtlUnit *)subordinate)->cols[0].green;
        color.blue = ((BtlUnit *)subordinate)->cols[0].blue;
        color.alpha = 0;
        btlUnitSetColor((BtlUnit *)subordinate, color);
    }
    btlUnitSetChildValue((BtlUnitStateWork *)subordinate, 0);
    switch (((BtlCamera *)camera)->frameMode) {
    case 0:
    case 1:
        btlCameraUpdateMode(camera);
        action = *(u8 **)&((BtlCamera *)camera)->action;
        if (((BtlAction *)action)->unk_6a != 1) {
            break;
        }
        if (((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->genus != 0) {
            break;
        }
        target = *(u8 **)&((BtlAction *)action)->unk_38;
        if (((BtlUnit *)(*(u8 **)&((BtlAction *)target)->unit))->genus != 0) {
            break;
        }
        btlCameraSetupActionGeometry(action, NULL, NULL, 0.0f, 8);
        break;
    case 2:
    case 4:
        action = *(u8 **)&((BtlCamera *)camera)->action;
        if (((BtlAction *)action)->unk_6a == 1 &&
            *(u8 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->genus == 0 &&
            (target = *(u8 **)&((BtlAction *)action)->unk_38, action != target) &&
            *(u8 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)target)->unit))->genus == 0) {
            btlCameraUpdateMode(camera);
            btlCameraSetupActionGeometry(*(u8 **)&((BtlCamera *)camera)->action, NULL, NULL, 0.0f, 8);
            break;
        }
    case 3:
    case 5:
        action = *(u8 **)&((BtlCamera *)camera)->action;
        unit = *(u8 **)&((BtlAction *)action)->unit;
        variant = datCalcRandomBelow(2);
        if (((BtlUnit *)unit)->genus != 0) {
            partyIndex = 0;
        } else {
            ordinal = 0;
            node = ((BtlBattleState *)iGpffffb3ac)->unitLists[1];
            while (node != NULL) {
                if (unit == node) {
                    break;
                }
                ordinal = (u16)(ordinal + 1);
                node = *(u8 **)&((BtlUnit *)node)->prevUnit;
            }
            partyIndex = (u16)ordinal;
        }
        record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable +
                 (u16)partyIndex * 0x68 + (u16)variant * 0x34 + 0x3A8;
        btlCameraLookAtQuat(&selected.firstRotation, record + 4, record + 0x10, D_0060A0E0);
        selected.first = ((BtlCameraPresetRecord *)record)->firstPosition;
        btlCameraLookAtQuat(&selected.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
        selected.second = ((BtlCameraPresetRecord *)record)->secondPosition;
        frames = *(u16 *)record;
        duration = (f32)frames / 30.0f;
        btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                      (f32 *)&selected.first, (f32 *)&selected.second, 1);
        btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        btlCameraSetupActionGeometry(*(u8 **)&((BtlCamera *)camera)->action, NULL, NULL, 0.0f, 0x100);
        break;
    case 6:
        action = *(u8 **)&((BtlCamera *)camera)->action;
        if ((((BtlAction *)action)->unk_1a & 1) == 0) {
            break;
        }
        if (*(u8 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->genus == 0) {
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + 0x618;
            btlCameraLookAtQuat(&player.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            player.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&player.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            player.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&player.first, (f32 *)&player.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        } else {
            variant = datCalcRandomBelow(2);
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x64C;
            btlCameraLookAtQuat(&other.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            other.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&other.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            other.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&other.first, (f32 *)&other.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        }
        btlCameraSetupActionGeometry(*(u8 **)&((BtlCamera *)camera)->action, NULL, NULL, 0.0f, 0x100);
        break;
    default:
        break;
    }
}

/* measured: the battle camera, action and encounter functions after this point only compile like
 * retail with common-subexpression elimination turned back on. */
#pragma opt_common_subs on
// Apply the encounter camera mode for each camera state.
// FUN_00227E40
/* The switch fallthrough repeats the target-kind tests, and the three pose pairs are distinct
 * contiguous seven-float poses. */
void btlCameraApplyEncounterMode(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    /* Later camera, action and table fields are reloaded rather than cached, as retail does. */
    struct CameraPosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    } selected, player, other;
    f32 duration;
    u8 *action;
    u8 *record;
    u16 targetFlags;
    u16 variant;
    u32 frames;

    ((BtlCamera *)camera)->frameMode = btlCameraSelectMode(camera);
    targetFlags = btlTargetGetUnitIndex((BtlTarget *)(*(u8 **)&((BtlCamera *)camera)->action + 0x38));
    ((BtlCamera *)camera)->animationUnit = 0;
    action = (u8 *)cameraWork->action;
    if ((((BtlAction *)action)->unk_1a & 0x10) != 0) {
        btlUnitSetChildValue(*(BtlUnitStateWork **)&((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->childUnit, 1);
    }
    switch (cameraWork->frameMode) {
    case 0:
        break;
    case 1:
    case 2:
        if (((u16)targetFlags & 2) == 0) {
            btlCameraSelectEncounterPreset(camera);
            break;
        }
        /* Fall through: state 4 has its own identical target-kind test. */
    case 4:
        if (((u16)targetFlags & 2) == 0) {
            btlCameraSelectEncounterPreset(camera);
            break;
        }
        /* Fall through to the shared selected-target camera. */
    case 3:
    case 5:
        if (((u16)targetFlags & 2) != 0) {
            variant = datCalcRandomBelow(2);
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x5B0;
            btlCameraLookAtQuat(&selected.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            selected.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&selected.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            selected.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&selected.first, (f32 *)&selected.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
            btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
            break;
        }
        /* Fall through: absent genus-1 targets use the state-6 camera. */
    case 6:
        action = (u8 *)cameraWork->action;
        if ((((BtlAction *)action)->unk_1a & 1) == 0) {
            break;
        }
        if (((BtlUnit *)((u8 *)((BtlAction *)action)->unit))->genus == 0) {
            record = (u8 *)((BtlBattleState *)iGpffffb3ac)->boss.recordTable + 0x618;
            btlCameraLookAtQuat(&player.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            player.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&player.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            player.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&player.first, (f32 *)&player.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        } else {
            variant = datCalcRandomBelow(2);
            record = (u8 *)((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x64C;
            btlCameraLookAtQuat(&other.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            other.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&other.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            other.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&other.first, (f32 *)&other.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        }
        btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0.0f, 0x100);
        break;
    default:
        break;
    }
}

// Set a random skill camera pose from the table.
// FUN_002282D0
void btlCameraSetRandomSkillPose(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        Vec3 first;
        f32 quat1[4];
        Vec3 second;
        f32 quat2[4];
    } work;
    f32 duration;
    u32 index;
    u32 frames;
    u8 *base;
    u16 *raw;
    u8 *record;
    extern void btlMainApplyUnitBaseColors(u8 *unit);
    extern void btlCameraFrameActionPair(u8 *camera);

    if (datCalcEnemyHasTableFlag(
            (struct DatUnit *)((u8 *)*(s32 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)(*(u8 **)&((BtlCamera *)camera)->action))->unit))->datUnit)) != 0) {
        btlMainApplyUnitBaseColors(0);
        index = (u32)(datCalcRandomBelow(2) & 0xFFFF);
        base = ((BtlBattleState *)DAT_0076449c)->boss.recordTable;
        record = base + index * 0x34 + 0x548;
        btlCameraLookAtQuat(work.quat1, record + 4, record + 0x10,
                      D_0060A0E0);
        work.first = *(Vec3 *)&((BtlCameraPresetRecord *)record)->firstPosition;
        btlCameraLookAtQuat(work.quat2, record + 0x1C, record + 0x28,
                      D_0060A0E0);
        work.second = *(Vec3 *)&((BtlCameraPresetRecord *)record)->secondPosition;
        raw = (u16 *)record;
        frames = *raw;
        if (frames >= 0) {
            duration = (f32)frames;
        } else {
            frames = (frames >> 1) | (frames & 1);
            duration = (f32)(s32)frames;
            duration = duration + duration;
        }
        duration = duration / 30.0f;
        btlMainCurveSetPoses((u16 *)(DAT_0076449c + 0x24), (f32 *)&work.first,
                      (f32 *)&work.second, 1);
        btlCameraSetDuration(DAT_0076449c + 0x24, duration);
        btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0, 1);
        return;
    }
    btlCameraFrameActionPair(camera);
}

// Tick the skill pose while the unit is free.
// FUN_00228480
void btlCameraTickUnitPose(u8 *camera) {
    if (datCalcEnemyHasTableFlag((struct DatUnit *)((u8 *)((BtlCamera *)camera)->action->unit->datUnit)) == 0) {
        btlCameraFrameUnitTight(camera);
    }
}

// Set the fixed camera pose with a 0.75 s duration.
// FUN_002284D0
void btlCameraSetFixedPose(u8 *camera)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        f32 first[7];
        Vec3 second;
        f32 third[4];
    } work;
    f32 *presetPoints;
    u8 *presetTable;

    btlCameraCopyPose((f32 *)&work.first, (f32 *)(camera + 0x9C));
    presetTable = ((BtlBattleState *)DAT_0076449c)->boss.recordTable;
    presetPoints = (f32 *)(presetTable + 0x6B4);
    btlCameraLookAtQuat(work.third, presetPoints, (u8 *)presetPoints + 0xC, D_0060A0E0);
    work.second = *(Vec3 *)presetPoints;
    btlMainCurveSetPoses((u16 *)camera, (f32 *)&work.first, (f32 *)&work.second, 1);
    btlCameraSetDuration(camera, 0.75f);
}

// Set a random record camera pose.
// FUN_00228580
void btlCameraSetRandomRecordPose(void)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        Vec3 first;
        f32 quat1[4];
        Vec3 second;
        f32 quat2[4];
    } work;
    f32 duration;
    u32 index;
    u16 frames;
    u8 *base;
    u8 *record;
    u8 *variantBase;

    index = (u32)(datCalcRandomBelow(2) & 0xFFFF);
    base = ((BtlBattleState *)DAT_0076449c)->boss.recordTable;
    variantBase = base + index * 0x34;
    record = variantBase + 0x64C;
    btlCameraLookAtQuat(work.quat1, record + 4, record + 0x10, D_0060A0E0);
    work.first = *(Vec3 *)&((BtlCameraPresetRecord *)record)->firstPosition;
    btlCameraLookAtQuat(work.quat2, record + 0x1C, record + 0x28,
        D_0060A0E0);
    work.second = *(Vec3 *)&((BtlCameraPresetRecord *)record)->secondPosition;
    frames = *(u16 *)record;
    duration = (f32)frames / 30.0f;
    btlMainCurveSetPoses((u16 *)(DAT_0076449c + 0x24), (f32 *)&work.first,
                  (f32 *)&work.second, 1);
    btlCameraSetDuration(DAT_0076449c + 0x24, duration);
}

// Set a random selected camera pose from the pose table.
// FUN_002286C0
void btlCameraSetRandomSelectedPose(void)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        Vec3 first;
        f32 quat1[4];
        Vec3 second;
        f32 quat2[4];
    } work;
    f32 duration;
    u32 index;
    u16 frames;
    u8 *base;
    u8 *record;
    u8 *variantBase;

    index = (u32)(datCalcRandomBelow(2) & 0xFFFF);
    base = ((BtlBattleState *)DAT_0076449c)->boss.recordTable;
    variantBase = base + index * 0x34;
    record = variantBase + 0x5B0;
    btlCameraLookAtQuat(work.quat1, record + 4, record + 0x10, D_0060A0E0);
    work.first = *(Vec3 *)&((BtlCameraPresetRecord *)record)->firstPosition;
    btlCameraLookAtQuat(work.quat2, record + 0x1C, record + 0x28,
        D_0060A0E0);
    work.second = *(Vec3 *)&((BtlCameraPresetRecord *)record)->secondPosition;
    frames = *(u16 *)record;
    duration = (f32)frames / 30.0f;
    btlMainCurveSetPoses((u16 *)(DAT_0076449c + 0x24), (f32 *)&work.first,
                  (f32 *)&work.second, 1);
    btlCameraSetDuration(DAT_0076449c + 0x24, duration);
}

// Apply a camera pose from the fixed table entry.
// FUN_00228800
void btlCameraApplyTablePose(s32 cameraAddress)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vector3;
    struct {
        Vector3 position;
        u8 transform[20];
    } values;
    f32 *presetPoints;

    presetPoints = (f32 *)(((BtlBattleState *)DAT_0076449c)->boss.recordTable + 0x6CC);
    btlCameraLookAtQuat(values.transform, presetPoints, presetPoints + 3, D_0060A0E0);
    values.position = *(Vector3 *)presetPoints;
    btlMainCurveReset((u16 *)(DAT_0076449c + 0x24), (f32 *)&values.position);
    btlCameraCopyPoseSnapshot((f32 *)((u8 *)cameraAddress + 0x9C), (f32 *)&values.position);
}

// Set the recorded camera pose from the pose table.
// FUN_00228890
void btlCameraSetRecordedPose(void)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        Vec3 first;
        f32 quat1[4];
        Vec3 second;
        f32 quat2[4];
    } work;
    f32 duration;
    u32 frames;
    u8 *record;
    u8 *presetTable;

    presetTable = ((BtlBattleState *)DAT_0076449c)->boss.recordTable;
    record = presetTable + 0x6E4;
    btlCameraLookAtQuat(work.quat1, record + 4, record + 0x10,
                  D_0060A0E0);
    work.first = *(Vec3 *)&((BtlCameraPresetRecord *)record)->firstPosition;
    btlCameraLookAtQuat(work.quat2, record + 0x1C, record + 0x28,
                  D_0060A0E0);
    work.second = *(Vec3 *)&((BtlCameraPresetRecord *)record)->secondPosition;
    frames = *(u16 *)record;
    if (frames >= 0) {
        duration = (f32)frames;
    } else {
        frames = (frames >> 1) | (frames & 1);
        duration = (f32)(s32)frames;
        duration = duration + duration;
    }
    duration = duration / 30.0f;
    btlMainCurveSetPoses((u16 *)(DAT_0076449c + 0x24), (f32 *)&work.first,
                  (f32 *)&work.second, 1);
    btlCameraSetDuration(DAT_0076449c + 0x24, duration);
}

// Start a random effect camera sequence for the unit.
// FUN_002289B0
void btlCameraStartRandomEffect(u8 *camera)
{
    u16 characterId;
    u32 variantOffset;
    u32 characterOffset;
    u8 *owner;
    u8 *target;

    owner = *(u8 **)&((BtlCamera *)camera)->action;
    owner = *(u8 **)&((BtlAction *)owner)->unit;
    characterId = ((BtlUnit *)owner)->charId;
    variantOffset = (effMiscRand(0) & 1) * 0xF4;
    characterOffset = (characterId & 0xFFFF) * 0x1E8;
    target = (u8 *)&D_00632240 + characterOffset;
    btlCameraStartEffect(camera, target + variantOffset, 8);
    btlCameraSetupActionGeometry(MEMBER(u8 *, camera, BtlCamera, action), NULL, NULL, 0.0f, 3);
}

// Tick the camera effect list.
// FUN_00228A60
void btlCameraTickEffects(u8 *object)
{
    btlCameraUpdateEffectList(object);
}

// Set a random camera pose from a party member.
// FUN_00228A80
void btlCameraSetRandomPartyPose(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        Vec3 first;
        f32 quat1[4];
        Vec3 second;
        f32 quat2[4];
    } work;
    f32 duration;
    s32 variant;
    s32 partyIndex;
    u8 *node;
    s32 ordinal;
    u16 characterId;
    u32 variantOffset;
    u32 characterOffset;
    u32 frames;
    u8 *record;
    u8 *unit;
    u8 *presetBase;
    extern u8 D_00633740[];

    unit = *(u8 **)&((BtlAction *)(*(u8 **)&((BtlCamera *)camera)->action))->unit;
    characterId = ((BtlUnit *)unit)->charId;
    if (btlActionHasNoTargetClass((u32)(u8 *)((BtlCamera *)camera)->action) != 0) {
        variantOffset = (effMiscRand(0) & 1) * 0xF4;
        characterOffset = ((characterId & 0xFFFF) - 2) * 0x1E8;
        btlCameraStartEffect(camera, (u8 *)&D_00633740 + characterOffset + variantOffset, 8);
        btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0, 3);
        return;
    }
    variant = datCalcRandomBelow(2) & 0xFFFF;
    if (((BtlUnit *)unit)->genus != 0) {
        partyIndex = 0;
    } else {
        ordinal = 0;
        node = ((BtlBattleState *)DAT_0076449c)->unitLists[1];
        while (node != NULL) {
            if (unit == node) {
                break;
            }
            ordinal = (ordinal + 1) & 0xFFFF;
            node = *(u8 **)&((BtlUnit *)node)->prevUnit;
        }
        partyIndex = ordinal & 0xFFFF;
    }
    presetBase = ((BtlBattleState *)DAT_0076449c)->boss.recordTable +
             ((partyIndex & 0xFFFF) * 0x68) +
             ((variant & 0xFFFF) * 0x34);
    record = presetBase + 0x3A8;
    btlCameraLookAtQuat(work.quat1, record + 4, record + 0x10,
                  D_0060A0E0);
    work.first = *(Vec3 *)&((BtlCameraPresetRecord *)record)->firstPosition;
    btlCameraLookAtQuat(work.quat2, record + 0x1C, record + 0x28,
                  D_0060A0E0);
    work.second = *(Vec3 *)&((BtlCameraPresetRecord *)record)->secondPosition;
    frames = *(u16 *)record;
    if (frames >= 0) {
        duration = (f32)frames;
    } else {
        frames = (frames >> 1) | (frames & 1);
        duration = (f32)(s32)frames;
        duration = duration + duration;
    }
    duration = duration / 30.0f;
    btlMainCurveSetPoses((u16 *)(DAT_0076449c + 0x24), (f32 *)&work.first,
                  (f32 *)&work.second, 1);
    btlCameraSetDuration(DAT_0076449c + 0x24, duration);
    btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0, 0x100);
}

// Tick the effect list when the unit is active.
// FUN_00228D00
void btlCameraTickEffectsIfActive(u8 *camera) {
    if (btlActionHasNoTargetClass((u32)((BtlCamera *)camera)->action) != 0) {
        btlCameraUpdateEffectList(camera);
    }
}

// Set the camera pose for the actor.
// FUN_00228D50
void btlCameraSetActorPose(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;
    struct Work {
        Vec3 first;
        f32 quat1[4];
        Vec3 second;
        f32 quat2[4];
    } work;
    f32 duration;
    s32 variant;
    s32 partyIndex;
    u8 *node;
    s32 ordinal;
    u32 frames;
    u8 *unit;
    u8 *record;
    u8 *presetBase;

    if (((BtlUnit *)(*(u8 **)&((BtlAction *)(*(u8 **)&((BtlCamera *)camera)->action))->unit))->genus == 0) {
        btlCameraFrameActionCutscene(camera);
        return;
    }
    unit = *(u8 **)&((BtlAction *)(((BtlBattleState *)DAT_0076449c)->selectedAction))->unit;
    variant = datCalcRandomBelow(2) & 0xFFFF;
    if (((BtlUnit *)unit)->genus != 0) {
        partyIndex = 0;
    } else {
        ordinal = 0;
        node = ((BtlBattleState *)DAT_0076449c)->unitLists[1];
        while (node != NULL) {
            if (unit == node) {
                break;
            }
            ordinal = (ordinal + 1) & 0xFFFF;
            node = *(u8 **)&((BtlUnit *)node)->prevUnit;
        }
        partyIndex = ordinal & 0xFFFF;
    }
    presetBase = ((BtlBattleState *)DAT_0076449c)->boss.recordTable +
             ((partyIndex & 0xFFFF) * 0x68) +
             ((variant & 0xFFFF) * 0x34);
    record = presetBase + 0x3A8;
    btlCameraLookAtQuat(work.quat1, record + 4, record + 0x10,
                  D_0060A0E0);
    work.first = *(Vec3 *)&((BtlCameraPresetRecord *)record)->firstPosition;
    btlCameraLookAtQuat(work.quat2, record + 0x1C, record + 0x28,
                  D_0060A0E0);
    work.second = *(Vec3 *)&((BtlCameraPresetRecord *)record)->secondPosition;
    frames = *(u16 *)record;
    if (frames >= 0) {
        duration = (f32)frames;
    } else {
        frames = (frames >> 1) | (frames & 1);
        duration = (f32)(s32)frames;
        duration = duration + duration;
    }
    duration = duration / 30.0f;
    btlMainCurveSetPoses((u16 *)(DAT_0076449c + 0x24), (f32 *)&work.first,
                  (f32 *)&work.second, 1);
    btlCameraSetDuration(DAT_0076449c + 0x24, duration);
    btlCameraSetupActionGeometry((u8 *)cameraWork->action, NULL, NULL, 0, 0x100);
}

// Set the camera pose from the snapshot table or the frame.
// FUN_00228F60
void btlCameraSetSnapshotPose(u8 *camera)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vector3;
    struct {
        Vector3 position;
        u8 transform[20];
    } values;
    f32 *presetPoints;
    u8 *owner;

    owner = *(u8 **)&((BtlCamera *)camera)->action;
    owner = *(u8 **)&((BtlAction *)owner)->unit;
    if (((BtlUnit *)owner)->genus == 0) {
        btlCameraFrameActionCutscene(camera);
        return;
    }
    presetPoints = (f32 *)(((BtlBattleState *)DAT_0076449c)->boss.recordTable + 0x6CC);
    btlCameraLookAtQuat(values.transform, presetPoints, presetPoints + 3, D_0060A0E0);
    values.position = *(Vector3 *)presetPoints;
    btlMainCurveReset((u16 *)(DAT_0076449c + 0x24), (f32 *)&values.position);
    btlCameraCopyPoseSnapshot((f32 *)((u8 *)camera + 0x9C), (f32 *)&values.position);
}

/* Frame the camera on the actor and target pair with a full pose set. */
// FUN_00229020
void btlCameraFramePair(u8 *camera)
{
    BtlCamera *cameraWork = (BtlCamera *)camera;
    /* The switch defaults all branch to one shared allowCut label. */
    RwV3d firstCenter;
    RwV3d secondCenter;
    RwV3d lookAt;
    RwV3d anchor;
    RwV3d direction;
    f32 firstXZ[2];
    f32 projectedXZ[2];
    f32 sideXZ[2];
    struct CameraPosePair {
        RwV3d first;
        RtQuat firstRotation;
        RwV3d second;
        RtQuat secondRotation;
    };
    struct {
        f32 lookAtXZ[2];
        f32 anchorXZ[2];
        f32 perpendicular[2];
        f32 cameraSide[2];
        struct CameraPosePair poses;
    } geometry;
    struct CameraPosePair player, other;
    f32 side;
    f32 radius;
    f32 firstHeight;
    f32 secondHeight;
    f32 distance;
    f32 scale;
    f32 angle;
    f32 duration;
    u8 *action;
    u8 *unit;
    u8 *first;
    u8 *second;
    u8 *target;
    u8 *record;
    u32 index;
    u32 frames;
    u16 variant;
    s32 reverseSide;
    s32 allowCut;
    s32 forceActorSide;

    action = *(u8 **)&((BtlCamera *)camera)->action;
    if (action != NULL) {
        unit = *(u8 **)&((BtlAction *)action)->unit;
        if (((BtlUnit *)unit)->genus == 0) {
            index = 0;
            while ((action = (u8 *)cameraWork->action),
                   (u16)index < ((BtlAction *)action)->unk_6a) {
                target = (u8 *)((BtlAction *)action)->targets[(index & 0xFFFF)];
                target = *(u8 **)&((BtlAction *)target)->unit;
                if (((BtlUnit *)target)->genus == 1) {
                    btlUnitFaceTarget((BtlUnit *)target, (const RwV3d *)(unit + 4));
                }
                index = (u16)(index + 1);
            }
        }
    }
    if (action == NULL) {
        allowCut = 1;
    } else if (((BtlUnit *)((u8 *)((BtlAction *)action)->unit))->genus == 0) {
        switch (*(u16 *)&((BtlBattleState *)iGpffffb3ac)->camera.stateHistory[0]) {
        case 0x21:
        case 0x22:
            allowCut = 0;
            break;
        default:
            goto allow_cut;
        }
    } else {
        switch (*(u16 *)&((BtlBattleState *)iGpffffb3ac)->camera.stateHistory[0]) {
        case 0x16:
        case 0x24:
            allowCut = 0;
            break;
        default:
allow_cut:
            allowCut = 1;
            break;
        }
    }
    second = (u8 *)((BtlAction *)action)->unit;
    if (((BtlUnit *)second)->genus == 0) {
        target = (u8 *)(u32)cameraWork->action;
        first = second;
        target = *(u8 **)&((BtlAction *)target)->unk_38;
        second = (u8 *)((BtlAction *)target)->unit;
        reverseSide = 0;
        forceActorSide = 1;
    } else {
        target = *(u8 **)&((BtlAction *)((u8 *)(u32)cameraWork->action))->unk_38;
        first = (u8 *)((BtlAction *)target)->unit;
        reverseSide = 1;
        forceActorSide = 0;
    }
    if (((BtlUnit *)first)->genus == ((BtlUnit *)second)->genus) {
        if (((BtlUnit *)first)->genus == 0) {
            variant = datCalcRandomBelow(2);
            record = ((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x64C;
            btlCameraLookAtQuat(&player.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            player.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&player.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            player.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&player.first, (f32 *)&player.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        } else {
            variant = datCalcRandomBelow(2);
            record = (u8 *)((BtlBattleState *)iGpffffb3ac)->boss.recordTable + (u16)variant * 0x34 + 0x5B0;
            btlCameraLookAtQuat(&other.firstRotation, record + 4, record + 0x10, D_0060A0E0);
            other.first = ((BtlCameraPresetRecord *)record)->firstPosition;
            btlCameraLookAtQuat(&other.secondRotation, record + 0x1C, record + 0x28, D_0060A0E0);
            other.second = ((BtlCameraPresetRecord *)record)->secondPosition;
            frames = *(u16 *)record;
            duration = (f32)frames / 30.0f;
            btlMainCurveSetPoses((u16 *)(iGpffffb3ac + 0x24),
                          (f32 *)&other.first, (f32 *)&other.second, 1);
            btlCameraSetDuration(iGpffffb3ac + 0x24, duration);
        }
        return;
    }

    btlCameraCopyPose((f32 *)&geometry.poses.first, (f32 *)(camera + 0x9C));
    btlUnitGetGridSphereCenter((BtlUnit *)first, &firstCenter);
    btlUnitGetGridSphereCenter((BtlUnit *)second, &secondCenter);
    radius = ((BtlUnit *)first)->sphereRadius * ((BtlUnit *)first)->scale;
    firstHeight = (0.0f + firstCenter.y) + 0.5f *
        (((BtlUnit *)first)->unk_8c * ((BtlUnit *)first)->scale);
    secondHeight = (0.0f + secondCenter.y) + 0.5f *
        (((BtlUnit *)second)->unk_8c * ((BtlUnit *)second)->scale);
    direction.x = firstCenter.x - secondCenter.x;
    direction.y = firstCenter.y - secondCenter.y;
    direction.z = firstCenter.z - secondCenter.z;
    scale = fGpffff8118 * RwV3dNormalize(&direction, &direction);
    lookAt.x = direction.x * scale;
    lookAt.y = direction.y * scale;
    lookAt.z = direction.z * scale;
    lookAt.x += secondCenter.x;
    lookAt.y += secondCenter.y;
    lookAt.z += secondCenter.z;
    geometry.cameraSide[0] = ((BtlCamera *)camera)->pose.pos.x - lookAt.x;
    geometry.cameraSide[1] = ((BtlCamera *)camera)->pose.pos.z - lookAt.z;
    func_003e41e0(geometry.cameraSide, geometry.cameraSide);
    geometry.perpendicular[0] = direction.z;
    geometry.perpendicular[1] = -direction.x;
    side = geometry.perpendicular[0] * geometry.cameraSide[0] + geometry.perpendicular[1] * geometry.cameraSide[1];
    if (reverseSide == 0) {
        scale = 1.5f * radius;
    } else {
        scale = 2.5f * radius;
    }
    if (!(side < 0.0f)) {
        anchor.x = (0.0f + firstCenter.x) + direction.z * scale;
        anchor.z = (0.0f + firstCenter.z) - direction.x * scale;
    } else {
        anchor.x = (0.0f + firstCenter.x) - direction.z * scale;
        anchor.z = (0.0f + firstCenter.z) + direction.x * scale;
    }
    if (reverseSide == 0) {
        if (firstHeight < secondHeight) {
            anchor.y = firstHeight;
            lookAt.y = (0.0f + lookAt.y) - fGpffff8118 * secondHeight;
        } else {
            anchor.y = (0.0f + firstCenter.y) - fGpffff8030 * firstHeight;
            lookAt.y = (0.0f + lookAt.y) + fGpffff8030 * secondHeight;
        }
        distance = 2.5f * radius;
    } else {
        anchor.y = firstHeight;
        lookAt.y = (0.0f + lookAt.y) - fGpffff8118 * secondHeight;
        distance = 3.5f * radius;
    }
    btlCameraLookAtQuat(&geometry.poses.secondRotation, &anchor, &lookAt, D_0060A0E0);
    RtQuatTransformVectors(&direction, (const RwV3d *)D_0060A100, 1, &geometry.poses.secondRotation);
    geometry.lookAtXZ[0] = lookAt.x;
    geometry.lookAtXZ[1] = lookAt.z;
    geometry.anchorXZ[0] = anchor.x;
    geometry.anchorXZ[1] = anchor.z;
    firstXZ[0] = firstCenter.x;
    firstXZ[1] = firstCenter.z;
    scale = btlTargetAngleBetween((u8 *)geometry.lookAtXZ, (u8 *)geometry.anchorXZ, (u8 *)firstXZ, (u8 *)projectedXZ);
    scale += distance;
    distance = scale;
    anchor.x = projectedXZ[0];
    anchor.z = projectedXZ[1];
    distance /= tanf(fGpffff8110 * (0.5f * ((BtlCamera *)camera)->fovRad));
    direction.x *= distance;
    direction.y *= distance;
    direction.z *= distance;
    if (side < 0.0f) {
        scale = distance * tanf(fGpffff8110 * (0.5f * cameraWork->fovRad));
        scale *= 0.21875f;
        firstHeight = scale;
        firstHeight *= 1.25f;
        sideXZ[0] = direction.x;
        sideXZ[1] = direction.z;
        func_003e41e0(sideXZ, sideXZ);
        anchor.x = (0.0f + anchor.x) + sideXZ[1] * firstHeight;
        anchor.z = (0.0f + anchor.z) - sideXZ[0] * firstHeight;
    }
    geometry.poses.second.x = anchor.x + direction.x;
    geometry.poses.second.y = anchor.y + direction.y;
    geometry.poses.second.z = anchor.z + direction.z;
    if (geometry.poses.second.y < 25.0f) {
        geometry.poses.second.y = 25.0f;
    }
    angle = btlTargetQuatAngle((struct BtlTargetQuaternionHolder *)(&geometry.poses.firstRotation), (struct BtlTargetQuaternionHolder *)(&geometry.poses.secondRotation));
    if (forceActorSide == 1 || !(angle <= fGpffff80e4)) {
        if (allowCut == 1) {
            geometry.poses.firstRotation = geometry.poses.secondRotation;
            RtQuatTransformVectors(&direction, (const RwV3d *)D_0060A100, 1, &geometry.poses.secondRotation);
            scale = 200.0f + distance;
            direction.x *= scale;
            direction.y *= scale;
            direction.z *= scale;
            geometry.poses.first.x = anchor.x + direction.x;
            geometry.poses.first.y = anchor.y + direction.y;
            geometry.poses.first.z = anchor.z + direction.z;
            if (geometry.poses.first.y < 25.0f) {
                geometry.poses.first.y = 25.0f;
            }
            CrossfadeRequest(5);
        }
    }
    btlMainCurveSetPoses((u16 *)camera, (f32 *)&geometry.poses.first, (f32 *)&geometry.poses.second, 1);
    btlCameraSetDuration(camera, 1.5f);
}

/* measured: without this pragma the action copy is scheduled ahead of the initial store, unlike
 * retail. */
#pragma opt_propagation off
// Start the encounter presentation sequence (formation, camera state, packets).
// FUN_002299B0
void btlEncounterStartSequence(u8 *action)
{
    /* measured: retail reloads the battle and action fields later on instead of reusing earlier
     * values. */
    u8 *sequenceAction;
    u32 payload[8];
    s32 formation;
    u8 *pairedAction;
    u8 *battle;
    battle = DAT_0076449c;
    ((BtlBattleState *)battle)->bossPhase = 0;
    sequenceAction = action;
    {
        u8 *battle;
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags |= 0x400000;
    }
    {
        u8 *battle;
        battle = DAT_0076449c;
        ((BtlBattleState *)battle)->actionEndFlags =
            (u16)(((BtlBattleState *)battle)->actionEndFlags | 0x23);
    }
    btlActionFinishPresentation((struct BtlAction *)((s64 *)sequenceAction));
    formation = btlFormationAllocWork(0);
    btlFormationCopyRecord((int)formation, (u32)btlFormationGetRecord(0xC));
    {
        u8 *entry;
        entry = (u8 *)btlActionGetActiveOrQueueFront();
        if (entry != NULL) {
            ((BtlAction *)entry)->flags =
                (u16)(((BtlAction *)entry)->flags | 8);
        }
    }
    {
        u8 *battle;
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags |= 0x80000;
    }
    {
        u8 *entry;
        entry = btlCameraCreateSetStatePacket(sequenceAction, 0x2D);
        *(s64 *)&((BtlPacket *)entry)->actionUID = *(s64 *)&((BtlAction *)sequenceAction)->uid;
        btlPacketEnqueue(entry, 0);
    }
    {
        u8 *entry;
        entry = (u8 *)btlUnitCreateColorPacket((BtlUnit *)(*(u8 **)&((BtlAction *)sequenceAction)->unit),
                              0xFFFFFF, 0x50, 0, 4, 0);
        *(s64 *)&((BtlPacket *)entry)->actionUID = *(s64 *)&((BtlAction *)sequenceAction)->uid;
        btlPacketEnqueue(entry, 1);
    }
    pairedAction = sequenceAction;
    {
        s32 entry;
        u8 *pairedPacket;

        entry = (s32)btlUnitFindInSideById(1, 0x106);
        if (entry != 0) {
            pairedAction = (u8 *)btlActionFindByUnit(entry);
            btlTargetClearResultBuffer((u8 *)payload);
            payload[2] = 0x100000;
            pairedPacket = (u8 *)btlTargetCreateDataPacket((s32)(u32)pairedAction, (s32)(u32)pairedAction,
                                          (void *)payload, 1, 1);
            ((BtlPacket *)pairedPacket)->delay = 0x20;
            *(s64 *)&((BtlPacket *)pairedPacket)->actionUID = *(s64 *)&((BtlAction *)sequenceAction)->uid;
            btlPacketEnqueue(pairedPacket, 1);
            pairedPacket = (u8 *)(btlUnitCreateAnimPacket((struct BtlUnit *)(*(u8 **)&((BtlAction *)pairedAction)->unit),
                                     (s16)(9),  (u16)(0),  1.0f,  (u16)(0)));
            ((BtlPacket *)pairedPacket)->delay = 0x20;
            *(s64 *)&((BtlPacket *)pairedPacket)->actionUID = *(s64 *)&((BtlAction *)sequenceAction)->uid;
            btlPacketEnqueue(pairedPacket, 0);
        }
    }
    {
        u8 *entry;
        entry = (u8 *)btlSoundCreateStreamPacket(2, (const char *)D_006354B0);
        ((BtlPacket *)entry)->delay = 2;
        btlPacketEnqueue(entry, 1);
    }
    {
        u8 *entry;
        entry = (u8 *)btlFormationCreatePacket((u32)formation,
                                    MEMBER(u32, sequenceAction, BtlAction, unit),
                                    *(u32 *)&((BtlAction *)pairedAction)->unit, 0, 0x200);
        *(s64 *)&((BtlPacket *)entry)->actionUID = *(s64 *)&((BtlAction *)sequenceAction)->uid;
        btlPacketEnqueue(entry, 2);
    }
    {
        u8 *entry;
        entry = (u8 *)btlFormationCreatePacket((u32)formation,
                                    MEMBER(u32, sequenceAction, BtlAction, unit),
                                    MEMBER(u32, pairedAction, BtlAction, unit), 1, 0x200);
        *(s64 *)&((BtlPacket *)entry)->actionUID = *(s64 *)&((BtlAction *)sequenceAction)->uid;
        btlPacketEnqueue(entry, 2);
    }
    btlFormationSetPlacement((struct BtlFormationState *)(formation));
}

/* measured: btlActionRunPresentation only matches retail with propagation turned back on here. */
#pragma opt_propagation on
// Finish the encounter step; return 1 while the action is still active.
// FUN_00229C40
s32 btlEncounterFinishStep(u8 *action)
{
    BtlAction *sequenceActionWork = (BtlAction *)action;
    /* measured: retail reloads the later flags and unit pointers instead of reusing earlier values. */
    u8 *pairedAction;
    u8 *pairedUnit;
    u8 *battle;

    if (btlUnitRecordFindByActionUID(((BtlAction *)action)->uid,
                      ((u64)0x3FFFFFFF << 32) | 0xFFFFFFFF) == NULL) {
        pairedUnit = (u8 *)btlUnitFindInSideById(1, 0x106);
        if (pairedUnit != NULL) {
            pairedAction = (u8 *)btlActionFindByUnit((s32)pairedUnit);
            ((BtlAction *)pairedAction)->unk_1a =
                (u16)(((BtlAction *)pairedAction)->unk_1a | 8);
            *(s32 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)pairedAction)->unit))->flags3 |= 8;
            ((DatUnit *)(*(u8 **)&((BtlUnit *)((u8 *)((BtlAction *)pairedAction)->unit))->datUnit))->flags &= 0xFFDF;
        }
        ((BtlAction *)action)->unk_1a =
            (u16)(((BtlAction *)action)->unk_1a & 0xFFF7);
        ((BtlAction *)action)->unk_1a =
            (u16)(((BtlAction *)action)->unk_1a | 0x400);
        *(s32 *)&((BtlUnit *)(*(u8 **)&((BtlAction *)action)->unit))->flags3 &= ~8;
        btlUnitHideModel((u8 *)((BtlAction *)action)->unit);
        datCalcClearAllBuffs((struct DatUnit *)(*(u8 **)&((BtlUnit *)((u8 *)sequenceActionWork->unit))->datUnit));
        btlUnitUpdateStatusMotion((u8 *)sequenceActionWork->unit, 0);
        btlUnitSetMotion((u8 *)sequenceActionWork->unit, 0, 0, 1.0f, 1);
        ((BtlBattleState *)DAT_0076449c)->boss.recordTable = &D_0062D920[0];
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags &= 0xFFF7FFFF;
        return 0;
    }
    return 1;
}

// Queue formation, motion and status packets for eligible party targets, then restore their
// positions.
// FUN_00229DA0
void btlActionRunPresentation(u8 *action)
{
    BtlAction *returnTargetOwner;
    BtlPacket *finishPacketOwner;
    BtlPacket *sequencePacketOwner;
    BtlAction *targetOwner;
    BtlAction *sequenceActionWork = (BtlAction *)action;
    /* measured: retail reloads repeated action and packet fields instead of caching them. */
    s32 formation;
    u8 *packet;
    u8 *initialAnimation;
    u8 *formationPacket;
    u8 *sequencePacket;
    u8 *statusAnimation;
    u8 *returnPacket;
    u8 *finishPacket;
    u8 *returnTarget;
    u8 *unit;
    u8 *returnUnit;
    u8 *node;
    u8 *returnNode;
    u32 targetIndex;
    u32 returnIndex;
    u16 slot;
    u32 rosterIndex;
    u32 delay;
    u32 positionOffset;
    s16 animationFrames;
    union {
        u32 words[8];
        u16 halves[16];
        u8 bytes[0x20];
    } targetParams, statusParams;

    formation = btlFormationAllocWork(0);
    btlFormationCopyRecord(formation, (u32)btlFormationGetRecord(0xC));
    ((BtlBattleState *)iGpffffb3ac)->flags |= 0x80000;

    packet = (u8 *)btlEffectCreateSpriteFramePacket(*(u32 *)&((BtlAction *)action)->unit,
                                ((BtlAction *)action)->unk_6e);
    ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 3);

    packet = btlCameraCreateSetStatePacket(action, 0x1A);
    ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 0);

    initialAnimation = (u8 *)(btlUnitCreateAnimPacket((struct BtlUnit *)((u8 *)sequenceActionWork->unit),  (s16)(0xF),  (u16)(0),  1.0f,  (u16)(2)));
    ((BtlPacket *)initialAnimation)->actionUID = ((BtlAction *)action)->uid;
    ((BtlPacket *)initialAnimation)->duration = 0xC8;
    btlPacketEnqueue(initialAnimation, 0);

    if (((BtlAction *)action)->unk_6a == 1) {
        packet = (u8 *)btlUnitCreateRotateTowardUnitPacket(
            sequenceActionWork->unit,
            *(BtlUnit **)&((BtlAction *)(*(u8 **)&((BtlAction *)action)->unk_38))->unit, 2);
        ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 0);
    } else {
        packet = (u8 *)btlUnitCreateRotatePacket(
            sequenceActionWork->unit, (const RwV3d *)D_006354C0, 2);
        ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);
    }

    unit = (u8 *)sequenceActionWork->unit;
    formationPacket = (u8 *)btlFormationCreatePacket((u32)formation, (u32)unit,
                                         (u32)unit, 0, 0x200);
    ((BtlPacket *)formationPacket)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(formationPacket, 2);

    packet = (u8 *)btlSoundCreateChannelCuePacket(0xC, 5, 0xE);
    ((BtlPacket *)packet)->delay = 0x5A;
    ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 1);

    btlTargetClearResultBuffer(targetParams.bytes);
    targetParams.words[2] = 0x100;
    btlTargetClearResultBuffer(statusParams.bytes);
    statusParams.words[3] = 0x100001;
    delay = 0;
    for (targetIndex = 0; (u16)targetIndex < sequenceActionWork->unk_6a;
         targetIndex = (u16)(targetIndex + 1)) {
        u8 *target = *(u8 **)&((BtlAction *)(action + (u32)(u16)targetIndex * 4))->unk_38;
        targetOwner = (BtlAction *)target;
        unit = *(u8 **)&((BtlAction *)target)->unit;
        if (((BtlUnit *)unit)->genus != 0)
            continue;
        if (((BtlUnit *)unit)->charId == 1)
            continue;
        if ((((BtlAction *)target)->unk_1a & 1) == 0)
            continue;
        if (datCalcIsDead((struct DatUnit *)(*(u8 **)&((BtlUnit *)unit)->datUnit), 0) != 0)
            continue;

        unit = (u8 *)targetOwner->unit;
        if (((BtlUnit *)unit)->genus != 0) {
            slot = 0;
        } else {
            rosterIndex = 0;
            node = ((BtlBattleState *)iGpffffb3ac)->unitLists[1];
            while (node != NULL) {
                if (unit == node)
                    break;
                rosterIndex = (u16)(rosterIndex + 1);
                node = *(u8 **)&((BtlUnit *)node)->prevUnit;
            }
            slot = (u16)rosterIndex;
        }

        formationPacket = (u8 *)btlFormationCreatePacket((u32)formation,
            MEMBER(u32, action, BtlAction, unit), (u32)unit, 1, 0x200);
        ((BtlPacket *)formationPacket)->delay = (u16)delay;
        ((BtlPacket *)formationPacket)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(formationPacket, 2);

        packet = (u8 *)btlSoundCreateChannelCuePacket(0xC, 5, 0xE);
        ((BtlPacket *)packet)->delay = 0x6C;
        ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);

        positionOffset = (u32)slot * 12;
        unit = (u8 *)targetOwner->unit;
        btlTargetPositionToCell((s16 *)(unit + 0x94), (s16 *)(unit + 0x96),
                      (f32 *)(D_00635500 + positionOffset));
        targetOwner->unk_1a &= 0xFFF7;
        **(u16 **)&((BtlUnit *)((u8 *)((BtlAction *)target)->unit))->datUnit |= 0x20;
        **(u16 **)&((BtlUnit *)((u8 *)((BtlAction *)target)->unit))->datUnit |= 8;
        **(u16 **)&((BtlUnit *)((u8 *)((BtlAction *)target)->unit))->datUnit |= 0x10;

        if (datCalcChkBadStatus((struct DatUnit *)((s32)*(u8 **)&((BtlUnit *)((u8 *)((BtlAction *)target)->unit))->datUnit),
                          0x100000) != 0) {
            statusAnimation = (u8 *)(btlUnitCreateAnimPacket((struct BtlUnit *)((u8 *)targetOwner->unit),
                                            (s16)(0xB),  (u16)(0),  1.0f,  (u16)(0)));
            ((BtlPacket *)statusAnimation)->dependencyKind = 0xB;
            ((BtlPacket *)statusAnimation)->dependencyUID = ((BtlPacket *)formationPacket)->uid;
            ((BtlPacket *)statusAnimation)->actionUID = ((BtlAction *)action)->uid;
            btlPacketEnqueue(statusAnimation, 0);

            packet = (u8 *)btlTargetCreateDataPacket((s32)(u32)target, (s32)(u32)target,
                                         statusParams.bytes, 1, 1);
            ((BtlPacket *)packet)->dependencyKind = 4;
            ((BtlPacket *)packet)->dependencyUID = ((BtlPacket *)statusAnimation)->uid;
            ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
            btlPacketEnqueue(packet, 1);
            animationFrames = btlUnitMotionModelFrames((u8 *)targetOwner->unit, 0xB, 1.0f);
        } else {
            animationFrames = 0;
        }

        sequencePacket = (u8 *)btlUnitCreateMovePacket(
            targetOwner->unit,
            (const RwV3d *)(D_006354D0 + positionOffset), 0.5f, 8);
        sequencePacketOwner = (BtlPacket *)sequencePacket;
        ((BtlPacket *)sequencePacket)->dependencyKind = 0xB;
        ((BtlPacket *)sequencePacket)->dependencyUID = ((BtlPacket *)formationPacket)->uid;
        *(s16 *)&((BtlPacket *)sequencePacket)->delay = animationFrames;
        ((BtlPacket *)sequencePacket)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(sequencePacket, 1);

        packet = (u8 *)btlUnitCreateRotatePacket(targetOwner->unit,
                                                 (const RwV3d *)D_006354C0, 0);
        ((BtlPacket *)packet)->dependencyKind = 4;
        ((BtlPacket *)packet)->dependencyUID = ((BtlPacket *)sequencePacket)->uid;
        ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);

        if (datCalcIsGuarding(*(u16 **)&((BtlUnit *)((u8 *)targetOwner->unit))->datUnit) != 0)
            targetParams.halves[15] |= 0x80;
        else
            targetParams.halves[15] &= 0xFF7F;
        packet = (u8 *)btlTargetCreateDataPacket((s32)(u32)target, (s32)(u32)target,
                                     targetParams.bytes, 1, 1);
        ((BtlPacket *)packet)->dependencyKind = 4;
        ((BtlPacket *)packet)->dependencyUID = sequencePacketOwner->uid;
        ((BtlPacket *)packet)->delay = 8;
        ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);

        switch (((BtlUnit *)((u8 *)targetOwner->unit))->charId) {
        case 2:
            datSetFlag(0x15CF, 1);
            break;
        case 3:
            datSetFlag(0x15D0, 1);
            break;
        case 4:
            datSetFlag(0x15D1, 1);
            break;
        case 6:
            datSetFlag(0x15D2, 1);
            break;
        case 8:
            datSetFlag(0x15D3, 1);
            break;
        case 7:
            datSetFlag(0x15D4, 1);
            break;
        }
        delay += (u16)btlUnitSlotValueOrOne(0x17B);
    }

    ((BtlBattleState *)iGpffffb3ac)->actionEndFlags = 0;
    ((BtlBattleState *)iGpffffb3ac)->flags &= 0xFFBFFFFF;
    finishPacket = btlCameraCreateSetStatePacket(action, 0x2C);
    finishPacketOwner = (BtlPacket *)finishPacket;
    ((BtlPacket *)finishPacket)->dependencyKind = 4;
    ((BtlPacket *)finishPacket)->dependencyUID = ((BtlPacket *)initialAnimation)->uid;
    if (formationPacket != NULL) {
        ((BtlPacket *)finishPacket)->dependencyKind2 = 4;
        ((BtlPacket *)finishPacket)->dependencyUID2 = ((BtlPacket *)formationPacket)->uid;
    }
    ((BtlPacket *)finishPacket)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(finishPacket, 0);

    packet = (u8 *)btlFormationCreateSlotPacket(2, 0xFFF);
    ((BtlPacket *)packet)->dependencyKind = 4;
    ((BtlPacket *)packet)->dependencyUID = ((BtlPacket *)finishPacket)->uid;
    ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 0);

    packet = (u8 *)(btlUnitCreateAnimPacket((struct BtlUnit *)((u8 *)sequenceActionWork->unit),  (s16)(0xB),  (u16)(0),  1.0f,  (u16)(0)));
    ((BtlPacket *)packet)->dependencyKind = 4;
    ((BtlPacket *)packet)->dependencyUID = finishPacketOwner->uid;
    ((BtlPacket *)packet)->duration = 0x60;
    ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 0);

    for (returnIndex = 0; (u16)returnIndex < sequenceActionWork->unk_6a;
         returnIndex = (u16)(returnIndex + 1)) {
        returnTarget = *(u8 **)&((BtlAction *)(action + (u32)(u16)returnIndex * 4))->unk_38;
        returnTargetOwner = (BtlAction *)returnTarget;
        returnUnit = *(u8 **)&((BtlAction *)returnTarget)->unit;
        if (((BtlUnit *)returnUnit)->genus != 0)
            continue;
        if (((BtlUnit *)returnUnit)->charId == 1)
            continue;
        if ((((BtlAction *)returnTarget)->unk_1a & 1) == 0)
            continue;
        if (datCalcIsDead((struct DatUnit *)(*(u8 **)&((BtlUnit *)returnUnit)->datUnit), 0) != 0)
            continue;

        returnUnit = (u8 *)returnTargetOwner->unit;
        if (((BtlUnit *)returnUnit)->genus == 0) {
            returnNode = (u8 *)((BtlBattleState *)iGpffffb3ac)->unitLists[1];
            while (returnNode != NULL) {
                if (returnUnit == returnNode)
                    break;
                returnNode = *(u8 **)&((BtlUnit *)returnNode)->prevUnit;
            }
        }

        returnPacket = (u8 *)btlUnitCreateMovePacket((BtlUnit *)returnUnit,
                                                       NULL, fGpffff809c, 0x18);
        ((BtlPacket *)returnPacket)->dependencyKind = 4;
        ((BtlPacket *)returnPacket)->dependencyUID = finishPacketOwner->uid;
        ((BtlPacket *)returnPacket)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(returnPacket, 1);

        packet = (u8 *)btlUnitCreateRotatePacket(returnTargetOwner->unit,
                                                 (const RwV3d *)D_006354C0, 0);
        ((BtlPacket *)packet)->dependencyKind = 4;
        ((BtlPacket *)packet)->dependencyUID = ((BtlPacket *)returnPacket)->uid;
        ((BtlPacket *)packet)->actionUID = ((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);
    }
    btlFormationSetPlacement((struct BtlFormationState *)((u32)formation));
}

// Wait until the target presentation finishes, then clear its flag.
// FUN_0022A6B0
s32 btlEncounterWaitCleared(s64 *actionUid) {
    u8 *battle;

    if (btlUnitRecordFindByActionUID(*actionUid,
                      ((u64)0x3FFFFFFF << 32) | 0xFFFFFFFF) == NULL) {
        datSetFlag(0x15FF, 1);
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags &= 0xFFF7FFFF;
        return 0;
    }
    return 1;
}

/* Queues staggered recovery motions and formation updates for affected active units; if no entry is
 * affected, retail tests the uninitialised `last`, so the C does too. */
// FUN_0022A730
void btlActionRunMotionSequence(u8 *action)
{
    BtlAction *otherOwner;
    BtlUnit *unitOwner;
    /* measured: retail reloads the later action and unit fields instead of caching them. */
    extern f32 btlUnitGetGroupBounds(u32 groupFlags, u32 excludedFlags, RwV3d *outCenter, f32 *outTop, f32 *outBottom, u32 options);
    extern BtlPacket *btlUnitCreateLookAtDeactivatePacket(BtlUnit *unit, u16 flags);
    extern u8 D_00635530[];
    union {
        u32 words[8];
        u8 bytes[0x20];
    } params;
    RwV3d center;
    s32 moveDelay;
    u8 *entry;
    s32 delay;
    s32 count;
    u8 *last;
    u8 *other;
    u8 *unit;
    u8 *target;
    u8 *move;
    u8 *packet;

    ((BtlBattleState *)iGpffffb3ac)->flags |= 0x80000;
    count = 0;
    for (entry = ((BtlBattleState *)iGpffffb3ac)->actions; entry != NULL; entry = *(u8 **)&((BtlAction *)entry)->next) {
        if ((((BtlAction *)entry)->unk_1a & 1) == 0) {
            continue;
        }
        unit = *(u8 **)&((BtlAction *)entry)->unit;
        unitOwner = (BtlUnit *)unit;
        if ((((BtlUnit *)unit)->flags3 & 8) == 0) {
            continue;
        }
        if (datCalcIsDead((struct DatUnit *)(*(u8 **)&((BtlUnit *)unit)->datUnit), 0) == 0) {
            packet = (u8 *)(btlUnitCreateMotionRequestPacket((struct BtlUnit *)(unit), 0));
            *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
            btlPacketEnqueue(packet, 0);
        }
        if (datCalcChkBadStatus((struct DatUnit *)(*(s32 *)&unitOwner->datUnit), 0x100) != 0) {
            last = entry;
            count++;
        }
    }
    if (last == NULL) {
        return;
    }
    packet = (u8 *)btlFormationCreateSlotPacket(2, 0xFFF);
    *(s16 *)&((BtlPacket *)packet)->delay = 8;
    *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 0);
    packet = btlPacketCreateEffectCounter(*(s32 *)&((BtlAction *)last)->unit, count == 1 ? 0xAC : 0xAD);
    *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
    btlPacketEnqueue(packet, 3);
    btlTargetClearResultBuffer(params.bytes);
    params.words[3] = 0x100;
    btlUnitGetGroupBounds(2, 1, &center, NULL, NULL, 1);
    if (count != 1) {
        packet = btlCameraCreateSetStatePacket(action, 0x2C);
        *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 0);
    }
    delay = 12;
    for (other = (u8 *)((BtlBattleState *)iGpffffb3ac)->actions; other != NULL; other = *(u8 **)&((BtlAction *)other)->next) {
        otherOwner = (BtlAction *)other;
        if ((((BtlAction *)other)->unk_1a & 1) == 0) {
            continue;
        }
        target = *(u8 **)&((BtlAction *)other)->unit;
        if ((((BtlUnit *)target)->flags3 & 8) == 0) {
            continue;
        }
        if (datCalcChkBadStatus((struct DatUnit *)(*(s32 *)&((BtlUnit *)target)->datUnit), 0x100) == 0) {
            continue;
        }
        otherOwner->unk_1a |= 8;
        **(u16 **)&((BtlUnit *)(*(u8 * *)&((BtlAction *)other)->unit))->datUnit &= 0xFFDF;
        **(u16 **)&((BtlUnit *)((u8 *)((BtlAction *)other)->unit))->datUnit &= 0xFFF7;
        **(u16 **)&((BtlUnit *)((u8 *)((BtlAction *)other)->unit))->datUnit &= 0xFFEF;
        btlTargetPositionToCell((s16 *)(target + 0x94), (s16 *)(target + 0x96), (f32 *)(D_00635530 + btlUnitRosterIndex(target) * 12));
        if (count == 1) {
            packet = btlCameraCreateSetStatePacket(other, 10);
            *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
            btlPacketEnqueue(packet, 0);
        }
        packet = (u8 *)btlFormationCreatePacket(*(u32 *)&((BtlBattleState *)iGpffffb3ac)->formations[28], (u32)target, (u32)target, 1, 0);
        *(s16 *)&((BtlPacket *)packet)->delay = delay;
        *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 2);
        packet = (u8 *)btlTargetCreateDataPacket((s32)other, (s32)other, params.bytes, 1, 1);
        *(s16 *)&((BtlPacket *)packet)->delay = delay;
        *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);
        packet = (u8 *)btlUnitCreateLookAtDeactivatePacket(otherOwner->unit, 0);
        *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);
        if (count == 1) {
            moveDelay = delay + 0x22;
            packet = btlCameraCreateSetStatePacket(other, 0x2C);
            *(s16 *)&((BtlPacket *)packet)->delay = moveDelay;
            *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
            btlPacketEnqueue(packet, 0);
        } else {
            moveDelay = delay + 0x1A;
        }
        move = (u8 *)btlUnitCreateMovePacket((BtlUnit *)target, NULL, fGpffff809c, 0x18);
        *(s16 *)&((BtlPacket *)move)->delay = moveDelay;
        *(s64 *)&((BtlPacket *)move)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(move, 1);
        packet = (u8 *)btlUnitCreateRotatePacket(otherOwner->unit, &center, 0);
        *packet = 4;
        *(s64 *)&((BtlPacket *)packet)->dependencyUID = *(s64 *)&((BtlPacket *)move)->uid;
        *(s64 *)&((BtlPacket *)packet)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(packet, 1);
        delay += 4;
    }
}

// Wait for the presentation to finish, then clear the release flags.
// FUN_0022ABD0
s32 btlEncounterReleaseFlags(s64 *actionUid) {
    u8 *battle;

    if (btlUnitRecordFindByActionUID(*actionUid,
                      ((u64)0x3FFFFFFF << 32) | 0xFFFFFFFF) == NULL) {
        datSetFlag(0x15FF, 0);
        datSetFlag(0x15CF, 0);
        datSetFlag(0x15D0, 0);
        datSetFlag(0x15D1, 0);
        datSetFlag(0x15D2, 0);
        datSetFlag(0x15D3, 0);
        datSetFlag(0x15D4, 0);
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags &= 0xFFF7FFFF;
        return 0;
    }
    return 1;
}

// Start the camera state packet and effect counter for the encounter.
// FUN_0022ACB0
void btlEncounterStartCameraState(u8 *action)
{
    u8 *cameraPacket;
    u8 *messagePacket;

    *(s32 *)&((BtlBattleState *)DAT_0076449c)->flags |= 0x80000;
    cameraPacket = btlCameraCreateSetStatePacket(action, 0x2C);
    *(s64 *)&((BtlPacket *)cameraPacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
    btlPacketEnqueue(cameraPacket, 0);
    messagePacket = btlPacketCreateEffectCounter(*(s32 *)&((BtlAction *)action)->unit, 0xAF);
    *(s64 *)&((BtlPacket *)messagePacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
    btlPacketEnqueue(messagePacket, 3);
}

// Wait for the release events to finish.
// FUN_0022AD40
s32 btlEncounterWaitReleaseEvents(s64 *actionUid) {
    u8 *battle;

    if (btlUnitRecordFindByActionUID(*actionUid,
                      ((u64)0x3FFFFFFF << 32) | 0xFFFFFFFF) == NULL) {
        datSetFlag(0x1435, 0);
        datSetFlag(0x15C5, 0);
        datSetFlag(0x15C6, 0);
        datSetFlag(0x15C7, 0);
        datSetFlag(0x15C8, 0);
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags &= 0xFFF7FFFF;
        return 0;
    }
    return 1;
}

// Clear boss slot overrides and queue the acting unit's animation, status and formation reset.
// FUN_0022AE00
void btlEncounterResetSlots(u8 *action)
{
    BtlAction *sequenceActionWork = (BtlAction *)action;
    /* measured: retail reloads the battle state and action pointers byte-addressed after each call. */
    union {
        LargeBattleHitResult result;
        u8 data[0x20];
    } hitPayload;
    s32 unusedValue; /* Unreferenced local preserved from the matched recovery. */
    s32 formation;

    datSetFlag(0x15C0, 0);
    ((BtlBattleState *)DAT_0076449c)->bossCuePrefix[0] = -1;
    ((BtlBattleState *)DAT_0076449c)->bossCueTail[0] = -1;
    ((BtlBattleState *)DAT_0076449c)->bossCueTail[21] = -1;
    ((BtlBattleState *)DAT_0076449c)->bossCueTail[15] = -1;
    ((BtlBattleState *)DAT_0076449c)->bossCueTail[7] = -1;
    ((BtlBattleState *)DAT_0076449c)->pendingBossCue = -1;
    ((BtlBattleState *)DAT_0076449c)->bossCueTail[5] = -1;
    {
        u8 *unit;
        unit = *(u8 **)&((BtlAction *)action)->unit;
        ((BtlUnit *)unit)->unk_9d8 =
            (u16)(((BtlUnit *)unit)->unk_9d8 & 0xFFDF);
    }
    {
        u8 *battle;
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags |= 0x400000;
    }
    {
        u8 *battle;
        battle = DAT_0076449c;
        ((BtlBattleState *)battle)->actionEndFlags =
            (u16)(((BtlBattleState *)battle)->actionEndFlags | 0x23);
    }
    btlActionFinishPresentation((struct BtlAction *)((s64 *)action));
    formation = btlFormationAllocWork(0);
    btlFormationCopyRecord((int)formation, (u32)btlFormationGetRecord(0xC));
    {
        u8 *activeAction;
        activeAction = (u8 *)btlActionGetActiveOrQueueFront();
        if (activeAction != NULL) {
            ((BtlAction *)activeAction)->flags =
                (u16)(((BtlAction *)activeAction)->flags | 8);
        }
    }
    {
        u8 *battle;
        battle = DAT_0076449c;
        *(s32 *)&((BtlBattleState *)battle)->flags |= 0x80000;
    }
    {
        u8 *animationPacket;
        animationPacket = (u8 *)(btlUnitCreateAnimPacket((struct BtlUnit *)((u8 *)sequenceActionWork->unit),
                                 (s16)(0xC),  (u16)(0),  1.0f,  (u16)(0)));
        *(s64 *)&((BtlPacket *)animationPacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(animationPacket, 0);
    }
    {
        u8 *settlePacket;
        settlePacket = (u8 *)btlUnitCreateMotionSettlePacket((BtlUnit *)((u8 *)sequenceActionWork->unit));
        *(s16 *)&((BtlPacket *)settlePacket)->delay = 1;
        *(s64 *)&((BtlPacket *)settlePacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(settlePacket, 0);
    }
    btlTargetClearResultBuffer((u8 *)hitPayload.data);
    hitPayload.result.addedStatus = 0x100000;
    {
        u8 *statusPacket;
        statusPacket = (u8 *)btlTargetCreateDataPacket((s32)(u32)action, (s32)(u32)action,
                                      (void *)hitPayload.data, 1, 1);
        *(s64 *)&((BtlPacket *)statusPacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(statusPacket, 1);
    }
    {
        u8 *unit;
        u8 *formationPacket;
        unit = (u8 *)sequenceActionWork->unit;
        formationPacket = (u8 *)btlFormationCreatePacket((u32)formation, (u32)unit, (u32)unit, 0, 0x200);
        *(s64 *)&((BtlPacket *)formationPacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(formationPacket, 2);
    }
    {
        u8 *unit;
        u8 *formationPacket;
        unit = (u8 *)sequenceActionWork->unit;
        formationPacket = (u8 *)btlFormationCreatePacket((u32)formation, (u32)unit, (u32)unit, 1, 0x200);
        *(s64 *)&((BtlPacket *)formationPacket)->actionUID = *(s64 *)&((BtlAction *)action)->uid;
        btlPacketEnqueue(formationPacket, 2);
    }
    btlFormationSetPlacement((struct BtlFormationState *)(formation));
}
