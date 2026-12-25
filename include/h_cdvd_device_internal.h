#ifndef H_CDVD_DEVICE_INTERNAL_H
#define H_CDVD_DEVICE_INTERNAL_H

#include "type.h"

/* The two 0x5C device allocations register distinct callback families.
 * Count and slots are filled/read by the registration helper and GetSlot;
 * callbacks are not interchangeable merely because their slots coincide. */
struct HCdvdStreamContext;

typedef struct HCdvdStreamContext {
    u32 reserved00;
    u32 count;
    u8 reserved08[0xC];
    u8 *(*getSlot)(struct HCdvdStreamContext *, u32);
    void (*freeContext)(void *);
    u8 reserved1C[0xC];
    s32 (*attachCache)(void *, void *, uintptr_t);
    void (*close)(void);
    u32 (*read)(void *, void *, u32);
    u8 reserved34[4];
    void (*seek)(void *, void *, s32, s32);
    u8 reserved3C[8];
    u32 (*atEnd)(void *);
    u8 reserved48[4];
    s32 (*isCached)(void *, const char *);
    u8 reserved50[8];
    void *slots;
} HCdvdStreamContext;

typedef struct HCdvdFileContext {
    u32 reserved00;
    u32 count;
    u8 reserved08[0xC];
    void *(*slot)(void *, u32);
    void (*release)(void *);
    u8 *(*path)(void);
    u8 reserved20[8];
    s32 (*open)(s32, u8 *, u8 *, s32);
    void (*close)(u8 *);
    s32 (*read)(void *, void *, u32);
    s32 (*write)(void *, void *, u32);
    void (*seek)(void *, void *, s32, s32);
    u8 reserved3C[8];
    s32 (*exitTest)(void);
    u8 reserved48[4];
    s32 (*probe)(void *, const char *);
    u8 reserved50[8];
    u8 *slots;
} HCdvdFileContext;

/* Device registration receives context and owner name buffers. */
u8 *H_Cdvd_CreateStreamDevice(s32 slotCount, u8 *buffer, s32 slotSize, u8 *context, u8 *owner);
void *H_Cdvd_CreateFileDevice(s32 slotCount, void *buffer, s32 bufferSize, void *deviceFlags, void *deviceId);

u8 *H_Cdvd_StreamGetSlot(HCdvdStreamContext *context, u32 index);
void H_Cdvd_StreamContextFree(void *contextData);
s32 H_Cdvd_StreamAttachCacheEntry(void *unused, void *slotData, uintptr_t pathOrMode);
void H_Cdvd_StreamCloseNoop(void);
u32 H_Cdvd_StreamReadChunk(void *slotData, void *dst, u32 size);
void H_Cdvd_StreamSeek(void *resultData, void *slotData, s32 amount, s32 mode);
u32 H_Cdvd_StreamAtEnd(void *slotData);
s32 H_Cdvd_IsCached(void *unused, const char *path);

void *H_Cdvd_FileContextSlot(void *contextData, u32 index);
void H_Cdvd_FileContextFree(void *contextData);
u8 *H_Cdvd_FileContextPath(void);
s32 H_Cdvd_FileOpen(s32 unusedContext, u8 *slot, u8 *name, s32 openMode);
void H_Cdvd_FileClose(u8 *slot);
s32 H_Cdvd_SlotRead(void *slot, void *dst, u32 size);
s32 H_Cdvd_SlotWrite(void *slot, void *dst, u32 size);
void H_Cdvd_SlotSeek(void *resultData, void *slot, s32 amount, s32 mode);

#endif
