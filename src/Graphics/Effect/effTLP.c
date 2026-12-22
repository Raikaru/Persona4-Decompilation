/* Whole-file translation unit: src/Graphics/Effect/effTLP.c */

#include "type.h"

void kAssertFail(u8 *file, s32 line);
void chkmemAllocSiteTag(u8 *file, s32 line);
void *memcpy(void *dst, const void *src, s32 size);
s32 TnUploadStreamTagged(u8 *stream);
void func_003ef3a0(void *ptr);

extern u8 D_00713300[];
extern void *(*jtbl_008873E8[])(u32 size, u32 align);
extern void (*jtbl_008873EC[])(void *ptr);

typedef struct TlpEntry
{
    s32 size;    // 0x00
    s32 stride;  // 0x04
    u8 pad[8];   // 0x08
} TlpEntry;      // 0x10

typedef struct TLP
{
    u32 magic;        // 0x00
    u32 count;        // 0x04
    u32 flags;        // 0x08
    u32 pad;          // 0x0C
    TlpEntry *entries;// 0x10
    u32 *texIds;      // 0x14
    s32 totalSize;    // 0x18
    s32 refCount;     // 0x1C
    s32 lastTex;      // 0x20
    void *self;       // 0x24
} TLP;                // 0x28

/* Header of the creation description; 0x10-byte entries and the texId
 * pointer array follow it inline in memory. */
typedef struct TlpDesc
{
    u32 magic; // 0x00
    u32 count; // 0x04
    u32 flags; // 0x08
    u32 pad;   // 0x0C
} TlpDesc;

typedef struct TlpSel
{
    f32 a;     // 0x00
    f32 b;     // 0x04
    f32 w;     // 0x08
    f32 h;     // 0x0C
    void *tex; // 0x10
} TlpSel;      // 0x14

// Creates a TLP object from a 0x10-byte descriptor: checks the 'TLP0' magic, allocates the entries and texture-id table, uploads each texture stream, and sets the reference count to one.
// FUN_00482800
TLP *TlpCreate(TlpDesc *desc)
{
    u32 j;
    u32 cnt;
    s32 total;
    TLP *work;
    u32 count;
    u8 *src;
    u8 *p;
    u32 i;

    if (desc->magic != 0x30504C54) {
        kAssertFail(D_00713300, 0x29);
    }
    count = desc->count;
    if (count == 0) {
        kAssertFail(D_00713300, 0x2D);
    }
    chkmemAllocSiteTag(D_00713300, 0x33);
    work = (TLP *)(*jtbl_008873E8)(count * sizeof(TlpEntry) + sizeof(TLP) + count * sizeof(u32), 0x40000);
    work->entries = (TlpEntry *)((u8 *)work + sizeof(TLP));
    work->texIds = (u32 *)((u8 *)work->entries + count * sizeof(TlpEntry));
    work->refCount = 0;
    work->lastTex = -1;
    work->self = work;
    memcpy(work, desc, sizeof(TlpDesc));
    src = (u8 *)desc + sizeof(TlpDesc);
    p = src + count * sizeof(TlpEntry);
    for (i = 0; i < count; i++) {
        memcpy((u8 *)work->entries + i * sizeof(TlpEntry), src, sizeof(TlpEntry));
        work->texIds[i] = (u32)TnUploadStreamTagged(p);
        p += ((TlpEntry *)src)->stride;
        src += sizeof(TlpEntry);
    }
    total = 0;
    j = 0;
    cnt = work->count;
    for (; j < cnt; j++) {
        total = total + 1;
        total = total + work->entries[j].size;
    }
    work->totalSize = total;
    work->refCount = work->refCount + 1;
    return work;
}

// Drops a reference; at zero releases every texture id and the object.
// FUN_004829C0
void TlpRelease(TLP *work)
{
    s32 n;
    u32 i;

    if (work->refCount == 0) {
        kAssertFail(D_00713300, 0x56);
    }
    n = work->refCount - 1;
    work->refCount = n;
    if (n == 0) {
        for (i = 0; i < work->count; i++) {
            func_003ef3a0((void *)work->texIds[i]);
        }
        (*jtbl_008873EC)(work->self);
    }
}

// Adds a reference and returns the object; asserts that it is live.
// FUN_00482A70
TLP *TlpAddRef(TLP *work)
{
    if (work->refCount == 0) {
        kAssertFail(D_00713300, 0x68);
    }
    work->refCount = work->refCount + 1;
    return work;
}

// Chooses the entry for index (wrapping when flags bit 0 is set, otherwise clamping to the last entry) and fills out with its texture and size; flags bit 2 doubles the scale.
// FUN_00482AD0
void TlpSelectFrame(TLP *work, u32 index, TlpSel *out)
{
    TlpEntry *e;
    u32 j;
    u32 acc;
    u32 i = 0;
    s32 sel = -1;
    u32 count = work->count;
    f32 scale;
    u8 *texData;
    void *tex;

    if (count == 1) {
        sel = 0;
    } else {
        if (work->flags & 1) {
            i = index % work->totalSize;
        } else if (index >= work->totalSize) {
            sel = count - 1;
        } else {
            i = index;
        }
        if (sel == -1) {
            e = work->entries;
            acc = 0;
            for (j = 0; j < count; j++, e++) {
                if (i <= acc + e->size) {
                    sel = (s32)j;
                    break;
                }
                acc = acc + e->size + 1;
            }
            if (sel < 0) {
                kAssertFail(D_00713300, 0x9A);
            }
        }
    }
    scale = 1.0f;
    out->a = 1.0f;
    if (work->flags & 4) {
        scale = 2.0f;
    }
    out->b = scale;
    tex = (void *)work->texIds[sel];
    out->tex = tex;
    texData = *(u8 **)tex;
    out->w = (f32)((s32 *)texData)[3];
    out->h = (f32)((s32 *)texData)[4];
}
