#include "rw_matrix_multiply_api.h"
#include "k_clump_texture_list_internal.h"
#include "runtime_debug_site_internal.h"
#include "include_asm.h"
#include "type.h"
#include "effect_instance_internal.h"
#include "mdl_effect_internal.h"
#include "member_access.h"
#include "Kosaka/k_clump_internal.h"
#include "texture_callback_internal.h"
#include "effect_vu0_internal.h"
#include "particle_spawn_internal.h"

/* The initializer and draw use the same 0x18-byte direction entry.
 * In the draw path the initializer's speed is angular velocity. */
typedef char ObjectParticleRecordSizeCheck[sizeof(MdlEffectDirectionEntry) == 0x18 ? 1 : -1];
typedef char ObjectParticleInstanceSizeCheck[sizeof(ObjectParticleInstance) == 0x94 ? 1 : -1];
typedef char ObjectParticleSpawnSizeCheck[sizeof(SpawnParticle) == 0x20 ? 1 : -1];

/* RpClump starts with RwObject; its parent at +4 is the attached frame. */
typedef struct RpClump {
    u8 objectHeader[4];
    void *frame;
} RpClump;

typedef unsigned int u_long128 __attribute__((mode(TI)));

extern void (*jtbl_008873EC[])(void *ptr);
extern void mdlEffectFreeEmitterAllocation(void *instance);
extern void func_003c0700(void *particle);
extern u8 *func_003c0520(void *ptr);

extern char D_00714520[];
extern void *mdlEffectSetFlag40(void *instance, void *data);
extern void mdlEffectAdvanceEmitter(void *object);
extern void mdlEffectInitDirectionEntry(u8 *parameters, u8 *entry);
extern void *(*jtbl_008873E8[])(u32 size, u32 align);
extern u8 *mdlEffectAllocateTrackPath(u16 kind, u32 primaryCount, void *parameters);

extern void *memset(void *dest, s32 value, s32 size);
extern void memcpy(void *dst, const void *src, u32 size);
extern char D_00714508[];
extern s32 func_003e2f60(s32 particle, s32 sourceId, s32 *sourceData);
extern s32 func_003df3c0(s32 particle, s32 *sourceId);
extern s32 func_003e2e40(s32 particle, s32 *sourceId);
extern u8 *func_003e6a90(s32 particle);
extern void func_003ef1b0(void *particle);
extern u8 *func_003c0f20(s32 particle);
extern void func_003e2ce0(s32 particle, u32 sourceId);

void ObjectParticleLoadClump(u8 *particle, s32 resource, s32 resourceInput);

void ObjectParticleShareClump(u8 *particle, u8 *sourceParticle);
void ObjectParticleRebuildRecords(u8 *particle, u32 sourceId, u8 *sourceData);

// Creates an object particle from an effect source: sizes the record buffer from the source's count (capped at 100), copies its 0x44-byte header, rebuilds the records and loads the clump when the kind at +0x1C is 3 and the lookup returns one.
// FUN_004AE460
void *ObjectParticleCreateFromSource(void *opaqueSource)
{
    EffSourceDescriptor *desc = (EffSourceDescriptor *)opaqueSource;
    EffSourceBlock *src;
    ObjectParticleInstance *inst;
    s32 resourceAddress;
    s32 sourceCount;
    u32 recordCapacity;

    src = (EffSourceBlock *)mdlEffectResolveRelPtrA(opaqueSource);
    if (src == NULL) {
        kAssertFail(D_00714520, 0xFD);
    }
    sourceCount = src->recordCount;
    if (sourceCount == 0) {
        recordCapacity = src->fallbackCount * src->recordMultiplier;
    } else {
        recordCapacity = sourceCount * src->recordMultiplier;
    }
    if (recordCapacity > 0x64) {
        recordCapacity = 0x64;
    }
    chkmemAllocSiteTag(D_00714508, 0x171);
    inst = (ObjectParticleInstance *)jtbl_008873E8[0](sizeof(ObjectParticleInstance), 0x40000);
    memset(inst, 0, sizeof(ObjectParticleInstance));
    if (inst == NULL) {
        kAssertFail(D_00714520, 0xC5);
    }
    inst->recordCount = recordCapacity;
    inst->packedColour = -1;
    *(u32 *)&inst->field_0x08 = 0x3F800000;
    inst->recordStride = sizeof(MdlEffectDirectionEntry);
    inst->self = inst;
    if (inst == NULL) {
        kAssertFail(D_00714520, 0xFF);
    }
    memcpy((u8 *)inst + 0x10, src, sizeof(src->header));
    ObjectParticleRebuildRecords((u8 *)inst, desc->id, (u8 *)src + MEMBER_OFFSET(EffSourceBlock, field_0x44));
    if (((WaveSpawnEmitter *)inst->list)->totalCount == 0) {
        return inst;
    }
    resourceAddress = (s32)mdlEffectResolveRelPtrB(opaqueSource);
    if (resourceAddress != 0) {
        switch (desc->kind) {
        case 3:
            ObjectParticleLoadClump((u8 *)inst, resourceAddress, desc->clumpInput);
            break;
        default:
            kAssertFail(D_00714520, 0x114);
            break;
        }
        inst->kind = desc->kind;
    }
    return inst;
}

// Releases the particle's source block, clump, record table and the particle itself.
// FUN_004AE650
void ObjectParticleFree(u8 *particle)
{
    u32 sourceList;
    u32 recordAllocation;
    u8 *clump;
    ObjectParticleInstance *inst = (ObjectParticleInstance *)particle;

    sourceList = (u32)inst->list;
    if (sourceList != 0) {
        mdlEffectFreeEmitterAllocation((void *)sourceList);
    }
    recordAllocation = (u32)inst->recordTable;
    if (recordAllocation != 0) {
        jtbl_008873EC[0]((void *)recordAllocation);
    }
    clump = inst->clump;
    if (clump != 0) {
        func_003c0700(clump);
    }
    jtbl_008873EC[0](particle);
}

// Creates an object particle from a parent record: sizes the record buffer from the parent's block and shares its clump; asserts the parent block exists.
// FUN_004AE6D0
/* Separate typed locals for the parent, allocation and parameter block are needed; folding them
 * into casts changes the constructor allocation. */
void *ObjectParticleCreateFromParent(void *opaqueSource)
{
    u8 *particle = opaqueSource;
    u32 sourceCount;
    u32 recordCapacity;
    u8 *parameters;
    u8 *createdObject;
    ObjectParticleInstance *parent = (ObjectParticleInstance *)particle;
    ObjectParticleInstance *created;
    WaveSpawnParameters *settings;
    if (parent->list == 0) {
        kAssertFail(D_00714520, 0x148);
    }
    parameters = (u8 *)((WaveSpawnEmitter *)parent->list)->originalParameters;
    settings = (WaveSpawnParameters *)parameters;
    if (parameters == 0) {
        kAssertFail(D_00714520, 0x14A);
    }
    sourceCount = (u32)settings->emissionDuration;
    if (sourceCount == 0) {
        recordCapacity = (u32)settings->lifetime * settings->emissionRate;
    } else {
        recordCapacity = sourceCount * settings->emissionRate;
    }
    if (recordCapacity > 0x64) {
        recordCapacity = 0x64;
    }
    chkmemAllocSiteTag(D_00714508, 0x171);
    createdObject = (u8 *)jtbl_008873E8[0](sizeof(ObjectParticleInstance), 0x40000);
    created = (ObjectParticleInstance *)createdObject;
    memset(createdObject, 0, sizeof(ObjectParticleInstance));
    if (createdObject == 0) {
        kAssertFail(D_00714520, 0xC5);
    }
    created->recordCount = recordCapacity;
    created->packedColour = -1;
    *(u32 *)&created->field_0x08 = 0x3F800000;
    created->recordStride = sizeof(MdlEffectDirectionEntry);
    created->self = (ObjectParticleInstance *)createdObject;
    if (createdObject == 0) {
        kAssertFail(D_00714520, 0x14C);
    }
    memcpy(createdObject + 0x10, particle + 0x10, sizeof(((EffSourceBlock *)0)->header));
    ObjectParticleRebuildRecords(createdObject, ((WaveSpawnEmitter *)parent->list)->kind, parameters);
    if (((WaveSpawnEmitter *)created->list)->totalCount == 0) {
        return createdObject;
    }
    ObjectParticleShareClump(createdObject, particle);
    return createdObject;
}
// Shares the clump of arg1 with arg0 after releasing arg0's own clump; asserts that the kind at +0xC of arg1 is 3.
// FUN_004AE880
void ObjectParticleShareClump(u8 *particle, u8 *sourceParticle)
{
    u8 *createdObject;
    ObjectParticleInstance *dst = (ObjectParticleInstance *)particle;
    ObjectParticleInstance *src = (ObjectParticleInstance *)sourceParticle;

    switch (src->kind) {
    case 3:
        if (dst->clump != 0) {
            func_003c0700(dst->clump);
        }
        createdObject = func_003c0520(src->clump);
        dst->clump = createdObject;
        RpClumpForAllAtomics(createdObject, mdlEffectSetFlag40, 0);
        break;
    default:
        kAssertFail(D_00714520, 0x172);
        break;
    }
    dst->kind = src->kind;
}

// Rebuilds the source block for id arg1 with parameters arg2, then re-allocates the 0x18-byte record table and seeds each record through func_004ae0a0.
// FUN_004AE930
void ObjectParticleRebuildRecords(u8 *particle, u32 sourceId, u8 *sourceData)
{
    ObjectParticleInstance *inst = (ObjectParticleInstance *)particle;
    u32 recordCount;
    u8 *recordCursor;
    u32 recordIndex;
    u8 *sourceList;

    sourceList = inst->list;
    if (sourceList != 0) {
        mdlEffectFreeEmitterAllocation(sourceList);
    }
    if ((u32)((WaveSpawnParameters *)sourceData)->trailCount != 0) {
        kAssertFail(D_00714520, 0x18B);
    }
    inst->list = mdlEffectAllocateTrackPath(sourceId & 0xFFFF, inst->recordCount, sourceData);
    if (inst->recordTable != 0) {
        jtbl_008873EC[0](inst->recordTable);
    }
    recordCount = ((WaveSpawnEmitter *)inst->list)->totalCount;
    chkmemAllocSiteTag(D_00714520, 0x195);
    inst->recordTable = (u8 *)jtbl_008873E8[0](recordCount * sizeof(MdlEffectDirectionEntry), 0x40000);
    if (inst->recordTable == 0) {
        kAssertFail(D_00714520, 0x196);
    }
    recordCursor = inst->recordTable;
    inst->entries = recordCursor;
    recordIndex = 0;
    while (recordIndex < recordCount) {
        mdlEffectInitDirectionEntry(particle, recordCursor);
        recordIndex++;
        recordCursor += sizeof(MdlEffectDirectionEntry);
    }
}

/* measured: the work struct's value field must be unsigned u32 so the default call's arguments are
 * set up the way retail does it. // Walks the resource records of the source until opcode 0: opcode
 * 22 gathers the texture-name list, opcode 16 fetches the clump; the clump is stored at +0x54 with
 * its atomic callback set. */
/* Read the particle's resource stream, gathering texture names from the texture dictionary and
 * loading the clump, then store the clump on the instance and flag all its atomics. */
// FUN_004AEA70
/* A distinct typed instance pointer preserves the resource loop's stack layout. */
void ObjectParticleLoadClump(u8 *particle, s32 resource, s32 resourceInput) {
    struct ObjectParticleResourceWork { s32 code; u32 value; u8 pad8[0x18]; s32 in1; s32 in2; s32 outpad; s32 out; } work;
    s32 stream; u8 *clump; u8 *textureDictionary;
    ObjectParticleInstance *inst = (ObjectParticleInstance *)particle;
    clump = NULL; textureDictionary = NULL; work.out = 0;
    if (inst->list == NULL) kAssertFail(D_00714520, 0x1B3);
    if ((s32)((WaveSpawnEmitter *)inst->list)->totalCount == 0) kAssertFail(D_00714520, 0x1B4);
    work.in1 = resource; work.in2 = resourceInput; stream = func_003e2f60(3, 1, &work.in1);
    while (func_003df3c0(stream, &work.code) != 0) {
      if (work.code == 0) goto done;
      switch (work.code) {
      case 22:
        if (textureDictionary == NULL) {
          textureDictionary = func_003e6a90(stream);
          func_003ef260((const struct RwTexDictionary *)textureDictionary, K_Clump_AppendTextureName, &work.out);
          func_003ef1b0(textureDictionary);
        }
        break;
      case 16:
        if (clump == NULL) clump = func_003c0f20(stream);
        break;
      default:
        func_003e2ce0(stream, work.value);
        break;
      }
    }
  done:
    func_003e2e40(stream, &work.in1); if (work.out != 0) K_Clump_FreeTextureNameList((u32 *)(void *)work.out); if (clump == NULL) kAssertFail(D_00714520, 0x1DF); inst->clump = clump; RpClumpForAllAtomics(clump, mdlEffectSetFlag40, NULL);
}


// Releases the source block at +0x58 through func_00492d00 when one is set.
// FUN_004AEC50
void ObjectParticleReleaseSource(u8 *particle)
{
    u32 sourceList;
    ObjectParticleInstance *inst = (ObjectParticleInstance *)particle;

    sourceList = (u32)inst->list;
    if (sourceList != 0) {
        mdlEffectResetEmitterTicks(sourceList);
    }
}

// Advances the record table: refreshes it through func_00492d10, then re-seeds each record whose source-side word at +0x10 is zero through func_004ae0a0.
// FUN_004AEC80
void ObjectParticleUpdateRecords(u8 *particle)
{
    s32 recordCount;
    s32 entryIndex;
    u8 *sourceRecord;
    u8 *objectRecord;
    u8 *sourceList;
    ObjectParticleInstance *inst = (ObjectParticleInstance *)particle;

    mdlEffectAdvanceEmitter((void *)inst->list);
    sourceList = inst->list;
    recordCount = (s32)((WaveSpawnEmitter *)sourceList)->totalCount;
    if ((recordCount != 0) && (((WaveSpawnEmitter *)sourceList)->ticks != 0)) {
        sourceRecord = (u8 *)((WaveSpawnEmitter *)sourceList)->particles;
        objectRecord = inst->entries;
        switch (inst->kind) {
        case 3:
            entryIndex = 0;
            while (entryIndex < recordCount) {
                if (((SpawnParticle *)sourceRecord)->age == 0) {
                    mdlEffectInitDirectionEntry(particle, objectRecord);
                }
                entryIndex++;
                sourceRecord += sizeof(SpawnParticle);
                objectRecord += sizeof(MdlEffectDirectionEntry);
            }
            break;
        default:
            kAssertFail(D_00714520, 0x213);
            break;
        }
    }
}

typedef struct EffObjectRGBA {
    u32 rgba;
} EffObjectRGBA;

typedef struct EffObjectMatrix {
    f32 right[3];
    u32 flags;
    f32 up[3];
    u32 pad1;
    f32 at[3];
    u32 pad2;
    f32 pos[3];
    u32 pad3;
} __attribute__((aligned(16))) EffObjectMatrix;

#define EFF_OBJECT_PACK_COLOR10(packed, scale)                          \
    do {                                                                 \
        __asm__ volatile(                                                \
            "qmtc2.ni %0, $vf2\n"                                         \
            "vmulx.xyzw $vf10, $vf10, $vf2x\n" : : "r"(scale) : "$vf2", "$vf10"); \
        __asm__ volatile(                                                \
            "vftoi0.xyzw $vf10, $vf10\n"                                  \
            "qmfc2.ni %0, $vf10\n"                                        \
            "ppach %0, $0, %0\n"                                          \
            "ppacb %0, $0, %0\n" : "=r"(packed) : : "$vf10");            \
    } while (0)

/* Draws the object particle's live records through RwMatrix transforms and the VU0 colour pack
 * path, draws the clump atomics, and invokes TnInvokeCallback. The pos copy is three one-element
 * array copies so the particle life reload is not folded into the loop test. */
// FUN_004AED70
void ObjectParticleDraw(u8 *particle)
{
    extern u_long128 mdlEffectLoadQuadB(int instance, u32 *quadData);
    extern u_long128 mdlEffectLoadQuadA(int instance, u32 *quadData);
    extern void effMiscBuildRotationVU(void);
    extern void mdlEffectMultiplyPaletteColorVU(u8 *parameters, u8 *entry, s32 elapsed);
    extern void *mdlEffectSetAllColors(void *instance, void *value);
    extern u8 *func_003bfe90(u8 *particle);

    extern void RwMatrixRotate(EffObjectMatrix *m, f32 *axis, f32 angle, s32 op);
    extern void RwMatrixScale(EffObjectMatrix *m, f32 *scale, s32 op);
    extern void RwMatrixTranslate(EffObjectMatrix *m, f32 *pos, s32 op);
    extern void func_003e9cb0(void *frame, EffObjectMatrix *transform, s32 combine);
    extern void TnInvokeCallback(void);
    extern f32 fGpffff81f4;
    extern f32 fGpffff8048;
    extern f32 D_00713D20[];
    extern f32 D_00713D24[];
    extern f32 D_00713D28[];
    extern f32 D_00713D10[];
    extern f32 D_00713D14[];
    extern f32 D_00713D18[];
    extern EffectVuVector D_00713CE0;
    EffObjectRGBA packedArg;
    u32 colorWord;
    u32 colorA;
    u32 colorB;
    EffObjectRGBA packedA;
    EffObjectRGBA packedB;
    f32 vec[3];
    f32 pos[3];
    f32 axisA[3];
    f32 axisB[3];
    EffectVuVector colorBase;
    EffectVuVector snapB;
    EffectVuVector snapA;
    EffectVuVector snap[4];
    EffObjectMatrix matB;
    EffObjectMatrix base;
    EffObjectMatrix matA;
    f32 inv;
    f32 cscale;
    f32 full;
    f32 half;
    f32 zero;
    f32 one;
    f32 gscale;
    s32 i;
    ObjectParticleInstance *self;
    u8 *list;
    s32 count;
    u8 *sourceRecord;
    u8 *objectRecord;
    u8 *clump;
    SpawnParticle *spawnRecord;
    RpClump *objectClump;

    self = (ObjectParticleInstance *)particle;
    colorWord = self->packedColour;
    {
        const u32 *word = &colorWord;

        cscale = fGpffff81f4;
        effectVuUnpackColor10V0(word, cscale);
    }
    effectVuStore10(&colorBase);
    list = self->list;
    count = (s32)((WaveSpawnEmitter *)list)->totalCount;
    if (count != 0 && ((WaveSpawnEmitter *)list)->ticks != 0) {
    sourceRecord = (u8 *)((WaveSpawnEmitter *)list)->particles;
    objectRecord = self->entries;
    clump = self->clump;
    objectClump = (RpClump *)clump;
    {
        f32 v = self->field_0x08;

        if (v != 0.0f) {
            one = 1.0f;
            inv = one / v;
        } else {
            one = 1.0f;
            inv = one;
        }
    }
    switch (self->kind) {
    case 3:
        if (((s32)((WaveSpawnEmitter *)list)->flags & 1) == 0) {
            mdlEffectLoadQuadB((int)list, (u32 *)&snapA);
            effectVuLoad10(&snapA);
            effMiscBuildRotationVU();
            __asm__ volatile(
                "sqc2 $vf28, 0x0(%1)\n"
                "sqc2 $vf29, 0x10(%1)\n"
                "sqc2 $vf30, 0x20(%1)\n"
                "sqc2 $vf31, 0x30(%1)\n" : "=m"(snap) : "r"(snap) : "memory");
            base.right[0] = snap[0].lane[0];
            base.right[1] = snap[0].lane[1];
            base.right[2] = snap[0].lane[2];
            base.up[0] = snap[1].lane[0];
            base.up[1] = snap[1].lane[1];
            base.up[2] = snap[1].lane[2];
            base.at[0] = snap[2].lane[0];
            base.at[1] = snap[2].lane[1];
            base.at[2] = snap[2].lane[2];
            base.pos[0] = snap[3].lane[0];
            base.pos[1] = snap[3].lane[1];
            base.pos[2] = snap[3].lane[2];
            for (i = 0; i < count; i++, sourceRecord += sizeof(SpawnParticle), objectRecord += sizeof(MdlEffectDirectionEntry)) {
                s32 life = ((SpawnParticle *)sourceRecord)->age;
                spawnRecord = (SpawnParticle *)sourceRecord;

                if (life >= 0) {
                    f32 f;

                    colorA = ((SpawnParticle *)sourceRecord)->color;
                    effectVuUnpackColor10V0(&colorA, cscale);
                    effectVuLoad11(&colorBase);
                    __asm__ volatile("vmul.xyzw $vf10, $vf10, $vf11" : : : "$vf10");
                    if (((MdlEffectDirectionEntry *)objectRecord)->face.signedValue >= 0) {
                        mdlEffectMultiplyPaletteColorVU((u8 *)self, objectRecord, life);
                    }
                    __asm__ volatile(
                        "lui $2, 0x437F\n"
                        "qmtc2.ni $2, $vf2\n"
                        "vmulx.xyzw $vf10, $vf10, $vf2x\n"
                        "vftoi0.xyzw $vf10, $vf10\n"
                        "qmfc2.ni $2, $vf10\n"
                        "ppach $2, $0, $2\n"
                        "ppacb $2, $0, $2\n"
                        "sw $2, packedA\n" : "=m"(packedA) : : "$2", "$vf2", "$vf10");
                    *(u32 *)&packedArg = *(u32 *)&packedA;
                    RpClumpForAllAtomics(clump, (KClumpCallback)mdlEffectSetAllColors, &packedArg);
                    {
                        f32 age = (f32)spawnRecord->age;

                        f = ((MdlEffectDirectionEntry *)objectRecord)->speed * age;
                        f = f + 0.5f * (age * (self->ageFactor * age));
                    }
                    if (f < 0.0f) {
                        matA.right[0] = matA.up[1] = matA.at[2] = 1.0f;
                        matA.right[1] = matA.right[2] = matA.up[0] = 0.0f;
                        matA.up[2] = matA.at[0] = matA.at[1] = 0.0f;
                        matA.pos[0] = matA.pos[1] = matA.pos[2] = 0.0f;
                        matA.flags = matA.flags | 0x20003;
                    } else {
                        axisA[0] = ((MdlEffectDirectionEntry *)objectRecord)->direction[0];
                        axisA[1] = ((MdlEffectDirectionEntry *)objectRecord)->direction[1];
                        axisA[2] = ((MdlEffectDirectionEntry *)objectRecord)->direction[2];
                        RwMatrixRotate(&matA, axisA, fGpffff8048 * (f + ((MdlEffectDirectionEntry *)objectRecord)->angle), 0);
                    }
                    RwMatrixMultiply((struct RwMatrixTag *)(&matB), (const struct RwMatrixTag *)(&matA), (const struct RwMatrixTag *)(&base));
                    if (self->field_0x30 == 0) {
                        vec[0] = D_00713D20[0] * ((SpawnParticle *)sourceRecord)->size;
                        vec[1] = D_00713D24[0] * ((SpawnParticle *)sourceRecord)->size;
                        vec[2] = D_00713D28[0] * ((SpawnParticle *)sourceRecord)->size;
                    } else {
                        f32 s = ((SpawnParticle *)sourceRecord)->size * inv;

                        vec[0] = D_00713D20[0] * s;
                        vec[1] = D_00713D24[0] * s;
                        vec[2] = D_00713D28[0] * s;
                    }
                    RwMatrixScale(&matB, vec, 2);
                    vec[0] = ((SpawnParticle *)sourceRecord)->position.lane[0];
                    vec[1] = ((SpawnParticle *)sourceRecord)->position.lane[1];
                    vec[2] = ((SpawnParticle *)sourceRecord)->position.lane[2];
                    RwMatrixTranslate(&matB, vec, 2);
                    func_003e9cb0(objectClump->frame, &matB, 0);
                    func_003bfe90(clump);
                }
            }
        } else {
            u32 mask;

            mdlEffectLoadQuadB((int)list, (u32 *)&snapA);
            mdlEffectLoadQuadA((int)self->list, (u32 *)&snapB);
            effectVuLoad10(&snapA);
            effMiscBuildRotationVU();
            __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(&snapB), "m"(snapB) : "$vf31");
            __asm__ volatile(
                "sqc2 $vf28, 0x0(%1)\n"
                "sqc2 $vf29, 0x10(%1)\n"
                "sqc2 $vf30, 0x20(%1)\n"
                "sqc2 $vf31, 0x30(%1)\n" : "=m"(snap) : "r"(snap) : "memory");
            i = 0;
            full = 255.0f;
            half = 0.5f;
            zero = 0.0f;
            mask = 0x20003;
            gscale = fGpffff8048;
            for (; i < count; i++, sourceRecord += sizeof(SpawnParticle), objectRecord += sizeof(MdlEffectDirectionEntry)) {
                spawnRecord = (SpawnParticle *)sourceRecord;
                if (((SpawnParticle *)sourceRecord)->age >= 0) {
                    f32 f;

                    __asm__ volatile(
                        "lqc2 $vf28, 0x0(%0)\n"
                        "lqc2 $vf29, 0x10(%0)\n"
                        "lqc2 $vf30, 0x20(%0)\n"
                        "lqc2 $vf31, 0x30(%0)\n" : : "r"(snap), "m"(snap) : "$vf28", "$vf29", "$vf30", "$vf31");
                    effectVuLoad10((EffectVuVector *)sourceRecord);
                    __asm__ volatile(
                        "vmulax.xyzw $ACC, $vf28, $vf10x\n"
                        "vmadday.xyzw $ACC, $vf29, $vf10y\n"
                        "vmaddaz.xyzw $ACC, $vf30, $vf10z\n"
                        "vmaddw.xyzw $vf10, $vf31, $vf0w\n" : : : "$vf10");
                    __asm__ volatile("sqc2 $vf10, 0(%1)" : "=m"(*(EffectVuVector *)D_00713D10) : "r"(D_00713D10) : "memory");
                    *(f32 (*)[1])&pos[0] = *(f32 (*)[1])D_00713D10;
                    *(f32 (*)[1])&pos[1] = *(f32 (*)[1])D_00713D14;
                    *(f32 (*)[1])&pos[2] = *(f32 (*)[1])D_00713D18;
                    colorB = ((SpawnParticle *)sourceRecord)->color;
                    effectVuUnpackColor10V0(&colorB, cscale);
                    effectVuLoad11(&colorBase);
                    __asm__ volatile("vmul.xyzw $vf10, $vf10, $vf11" : : : "$vf10");
                    if (((MdlEffectDirectionEntry *)objectRecord)->face.signedValue >= 0) {
                        mdlEffectMultiplyPaletteColorVU((u8 *)self, objectRecord, ((SpawnParticle *)sourceRecord)->age);
                    }
                    effectVuScale10(full);
                    __asm__ volatile(
                        "vftoi0.xyzw $vf10, $vf10\n"
                        "qmfc2.ni $2, $vf10\n"
                        "ppach $2, $0, $2\n"
                        "ppacb $2, $0, $2\n"
                        "sw $2, packedB\n" : "=m"(packedB) : : "$2", "$vf10");
                    *(u32 *)&packedArg = *(u32 *)&packedB;
                    RpClumpForAllAtomics(clump, (KClumpCallback)mdlEffectSetAllColors, &packedArg);
                    {
                        f32 age = (f32)spawnRecord->age;

                        f = ((MdlEffectDirectionEntry *)objectRecord)->speed * age;
                        f = f + half * (age * (self->ageFactor * age));
                    }
                    if (f < zero) {
                        matB.right[0] = matB.up[1] = matB.at[2] = one;
                        matB.right[1] = matB.right[2] = matB.up[0] = zero;
                        matB.up[2] = matB.at[0] = matB.at[1] = zero;
                        matB.pos[0] = matB.pos[1] = matB.pos[2] = zero;
                        matB.flags = matB.flags | mask;
                    } else {
                        axisB[0] = ((MdlEffectDirectionEntry *)objectRecord)->direction[0];
                        axisB[1] = ((MdlEffectDirectionEntry *)objectRecord)->direction[1];
                        axisB[2] = ((MdlEffectDirectionEntry *)objectRecord)->direction[2];
                        RwMatrixRotate(&matB, axisB, gscale * (f + ((MdlEffectDirectionEntry *)objectRecord)->angle), 0);
                    }
                    effectVuLoad10(&D_00713CE0);
                    if (self->field_0x30 == 0) {
                        vec[0] = D_00713D20[0] * ((SpawnParticle *)sourceRecord)->size;
                        vec[1] = D_00713D24[0] * ((SpawnParticle *)sourceRecord)->size;
                        vec[2] = D_00713D28[0] * ((SpawnParticle *)sourceRecord)->size;
                    } else {
                        f32 s = ((SpawnParticle *)sourceRecord)->size * inv;

                        vec[0] = D_00713D20[0] * s;
                        vec[1] = D_00713D24[0] * s;
                        vec[2] = D_00713D28[0] * s;
                    }
                    RwMatrixScale(&matB, vec, 2);
                    RwMatrixTranslate(&matB, pos, 2);
                    func_003e9cb0(objectClump->frame, &matB, 0);
                    func_003bfe90(clump);
                }
            }
        }
        break;
    default:
        kAssertFail(D_00714520, 0x2A2);
        break;
    }
    TnInvokeCallback();
    }
}
