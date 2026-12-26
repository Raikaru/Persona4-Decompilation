#include "sdk_wrap_stream_close_internal.h"
#include "sdk_filer_internal.h"
#include "sdk_filer_request_api.h"
#include "h_cdvd_directory_internal.h"
/* Original translation unit sdkWrap.c (from __FILE__ assert strings). */
#include "include_asm.h"
#include "sdk_task_registration.h"
#include "type.h"
#include "h_cdvd_internal.h"
#include "sdktask.h"
#include "member_access.h"
#include "sdk_wrap_worker_internal.h"
/* Request offsets are shared by the polling loop and worker dispatch below.
 * The 0x80-byte path regions end at the next path/state field. */
typedef union SdkWrapDirectory {
    s32 handle;
    u8 *bytes;
    struct HCdvd *cdvd;
} SdkWrapDirectory;
typedef struct SdkWrapRequest {
    u8 *next;
    s32 previous;
    s32 resourceId;
    s32 result;
    u8 *resource;
    s32 operation3Result, operation5Result, operation6Or11Result, resultKind;
    u8 path[0x80];
    u8 directoryPath[0x80];
    u8 contextPath[0x80];
    s32 state;
    s32 directoryFlags;
    s32 operation;
    SdkWrapDirectory directory;
    s32 operation0Result, textureUploadResult, operation4Result, byteCount, buffer, operation7Result, memoryKind;
    u8 *operation8Result;
    s16 waitFrames;
    u8 pad1D6[2];
} SdkWrapRequest;
/* The pool's producer and result collector use FilerRequest, while the
 * worker uses this signed-word view. Keep their shared offsets locked. */
#define SDK_WRAP_REQUEST_OFFSET_CHECK(workerField, filerField) \
    typedef char SdkWrapCheck_##workerField[(MEMBER_OFFSET(SdkWrapRequest, workerField) == MEMBER_OFFSET(FilerRequest, filerField)) ? 1 : -1]
typedef char SdkWrapRequestSizeCheck[(sizeof(SdkWrapRequest) == sizeof(FilerRequest)) ? 1 : -1];
SDK_WRAP_REQUEST_OFFSET_CHECK(next, next);
SDK_WRAP_REQUEST_OFFSET_CHECK(previous, previous);
SDK_WRAP_REQUEST_OFFSET_CHECK(resourceId, source);
SDK_WRAP_REQUEST_OFFSET_CHECK(result, operation2Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(resource, operation1Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation3Result, operation3Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation5Result, operation5Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation6Or11Result, operation6Or11Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(resultKind, resultKind);
SDK_WRAP_REQUEST_OFFSET_CHECK(path, name);
SDK_WRAP_REQUEST_OFFSET_CHECK(directoryPath, path);
SDK_WRAP_REQUEST_OFFSET_CHECK(contextPath, cacheName);
SDK_WRAP_REQUEST_OFFSET_CHECK(state, state);
SDK_WRAP_REQUEST_OFFSET_CHECK(directoryFlags, flags);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation, kind);
SDK_WRAP_REQUEST_OFFSET_CHECK(directory, unk1B0);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation0Result, operation0Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(textureUploadResult, textureUploadResult);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation4Result, operation4Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(byteCount, byteCount);
SDK_WRAP_REQUEST_OFFSET_CHECK(buffer, buffer);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation7Result, operation7Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(memoryKind, memoryKind);
SDK_WRAP_REQUEST_OFFSET_CHECK(operation8Result, operation8Result);
SDK_WRAP_REQUEST_OFFSET_CHECK(waitFrames, waitFrames);
#undef SDK_WRAP_REQUEST_OFFSET_CHECK
typedef struct SdkWrapQueue {
    u8 *head;
    u8 pad4[0x1D4];
} SdkWrapQueue;
typedef struct SdkWrapStreamWork {
    s32 handle;
    u8 *directory;
} SdkWrapStreamWork;

extern void (*jtbl_008873EC[])(void *);
extern void chkmemAllocSiteTag(const void *file, s32 line);
extern void *(*D_008873F4[])(size_t, size_t, u32);

extern u8 D_00712978[];
extern u8 D_007129E0[];
extern u8 D_00712A00[];
extern u8 D_007129A0[];
extern u8 D_007129C0[];
extern s32 sdkWrapStreamCloseUpdate(u8 *task);
extern void func_003ef3a0(s32);
extern void sdkWrapPollRequests(void);

extern u8 D_008E4B50[];
extern s32 func_0042ba20(void);
extern s32 func_0042ba70(void);
extern void WakeupThread(s32 threadId);
extern u8 D_00712990[];
extern s32 D_00724BC8;
extern char iGpffffb010[6];
extern u8 iGpffffbae0[8];
extern f32 iGpffffbb24;

/* measured: retail keeps the null guard and a separate loop backedge on the pointer switch, which
 * needs loop-invariant optimization enabled. */
#pragma opt_loop_invariants on
/* Poll queued directory requests and wake the resource worker once ready. Fields are read through
 * local aliases because direct field access changes the generated code. */
// FUN_00466C60
void sdkWrapPollRequests(void)
{
    s16 queueIndex;
    u8 *request;
    s32 locked;

    for (queueIndex = 0; queueIndex <= 0; queueIndex++) {
        request = ((SdkWrapQueue *)D_008E4B50)[queueIndex].head;
        if (request != NULL) {
            for (;;) {
                switch (((SdkWrapRequest *)request)->state) {
                case 0:
                    if (MEMBER(s8, request, SdkWrapRequest, directoryPath[0]) != 0) {
                        locked = func_0042ba20();
                        func_00440b68(iGpffffb010, D_00712978, 0x233);
                        ((SdkWrapRequest *)request)->directory.bytes =
                            H_Cdvd_AcquireDirectory(((SdkWrapRequest *)request)->directoryPath, ((SdkWrapRequest *)request)->directoryFlags);
                        if (locked != 0) {
                            func_0042ba70();
                        }
                        MEMBER(s32, request, SdkWrapRequest, state) = 1;
                        goto next_queue;
                    }
                    ((SdkWrapRequest *)request)->directory.bytes = NULL;
                    locked = 0;
                    goto enqueue;
                case 1:
                    locked = func_0042ba20();
                    if (H_Cdvd_IsFileLoaded(((SdkWrapRequest *)request)->directory.cdvd) != 0) {
                        if (locked != 0) {
                            func_0042ba70();
                        }
                        locked = 0;
                enqueue:
                        ((SdkWrapWorker *)(iGpffffbae0 + queueIndex * (s32)sizeof(SdkWrapWorker)))->ready = 1;
                        ((SdkWrapWorker *)(iGpffffbae0 + queueIndex * (s32)sizeof(SdkWrapWorker)))->request = request;
                        MEMBER(s32, request, SdkWrapRequest, state) = 2;
                        WakeupThread(*((s32 *)&D_00724BC8 + queueIndex));
                    }
                    if (locked != 0) {
                        func_0042ba70();
                    }
                    goto next_queue;
                case 2:
                    if (++((SdkWrapRequest *)request)->waitFrames > 5) {
                        func_00440b68((const char *)D_00712990, (s32)iGpffffbb24);
                    }
                    goto next_queue;
                case 3:
                    request = ((SdkWrapRequest *)request)->next;
                    if (request == NULL) {
                        return;
                    }
                    break;
                default:
                    goto next_queue;
                }
                switch ((uintptr_t)request) {
                case 0:
                    goto next_queue;
                }
            }
        }
next_queue:
        ;
    }
}
#pragma opt_loop_invariants reset
/* Resource worker loop: dispatch a ready request and release its directory. */
// FUN_00466E80
void sdkWrapWorkerThread(SdkWrapWorker *worker)
{
    SdkWrapRequest *typedRequest;
    SdkWrapWorker *typedWorker = worker;
    SdkWrapRequest *typedNextRequest;
    extern void func_00421700(void);
    extern void func_003eaa80(u8 *worker);
    extern s32 func_003ef740(u8 *worker, s32 value);
    extern u8 iGpffffb01c;
    extern u8 *func_003be180(s32 worker);
    extern void func_003d60e0(u8 *object, s32 value);
    extern u8 D_0070B610[];
    extern s32 func_003c0f20(s32 worker);
    extern s32 func_003d5330(u8 *worker);
    extern s32 func_003e2910(s32 worker, s32 value, s32 options);
    extern s32 func_00395290(s32 worker);
    extern u8 *func_003bba90(u8 *worker);
    extern s32 func_003d6350(s32 worker, s32 value);
    extern u8 *func_003e6a90(s32 worker);
    extern s32 tmxUploadStream(u8 *stream, s32 useDma);
    extern s32 func_003eaf60(u8 *worker);
    extern s32 func_003bb210(s32 worker);
    extern s32 func_0042ba20(void);
    extern s32 func_0042ba70(void);
    u8 *request;
    u8 *nextRequest;
    s32 locked;
    s16 ready;

wait_start:
    for (;;) {
        func_00421700();
        ready = worker->ready;
        switch (ready) {
        case 0:
            goto wait;
        case 1:
            goto process;
        default:
            goto wait;
        }
    wait:
        ;
    }
process:
    for (;;) {
        request = worker->request;
        typedRequest = (SdkWrapRequest *)request;
        switch (((SdkWrapRequest *)request)->operation) {
        case 0:
            if ((s8)typedRequest->contextPath[0] != 0) {
                func_003eaa80(((SdkWrapRequest *)request)->contextPath);
            }
            ((SdkWrapRequest *)typedWorker->request)->operation0Result =
                func_003ef740(typedWorker->request + MEMBER_OFFSET(SdkWrapRequest, path), 0);
            func_003eaa80((u8 *)&iGpffffb01c - 4);
            break;
        case 1:
            if ((s8)typedRequest->contextPath[0] != 0) {
                func_003eaa80(((SdkWrapRequest *)request)->contextPath);
            }
            ((SdkWrapRequest *)typedWorker->request)->resource =
                func_003be180(((SdkWrapRequest *)typedWorker->request)->resourceId);
            func_003eaa80((u8 *)&iGpffffb01c - 4);
            break;
        case 2:
            if ((s8)typedRequest->contextPath[0] != 0) {
                func_003eaa80(((SdkWrapRequest *)request)->contextPath);
            }
            if (((SdkWrapRequest *)typedWorker->request)->memoryKind != 0) {
                func_003d60e0(D_0070B610, ((SdkWrapRequest *)typedWorker->request)->memoryKind);
            }
            ((SdkWrapRequest *)typedWorker->request)->result =
                (s32)func_003c0f20(((SdkWrapRequest *)typedWorker->request)->resourceId);
            func_003eaa80((u8 *)&iGpffffb01c - 4);
            break;
        case 3:
            ((SdkWrapRequest *)typedWorker->request)->operation3Result =
                func_003d5330(((SdkWrapRequest *)request)->path);
            break;
        case 4:
            ((SdkWrapRequest *)typedWorker->request)->operation4Result =
                func_003e2910(((SdkWrapRequest *)request)->resourceId,
                              ((SdkWrapRequest *)request)->buffer,
                              ((SdkWrapRequest *)request)->byteCount);
        case 5:
            ((SdkWrapRequest *)typedWorker->request)->operation5Result =
                (s32)func_00395290(((SdkWrapRequest *)typedWorker->request)->resourceId);
            break;
        case 6:
            ((SdkWrapRequest *)typedWorker->request)->operation6Or11Result =
                (s32)func_003bba90(((SdkWrapRequest *)request)->path);
            break;
        case 7:
            ((SdkWrapRequest *)typedWorker->request)->operation7Result =
                func_003d6350(((SdkWrapRequest *)request)->resultKind, ((SdkWrapRequest *)request)->resourceId);
            break;
        case 8:
            ((SdkWrapRequest *)typedWorker->request)->operation8Result =
                func_003e6a90(((SdkWrapRequest *)request)->resourceId);
            break;
        case 9:
            ((SdkWrapRequest *)typedWorker->request)->textureUploadResult =
                tmxUploadStream((u8 *)((SdkWrapRequest *)request)->buffer, 0);
            break;
        case 10:
            ((SdkWrapRequest *)typedWorker->request)->buffer =
                func_003eaf60(((SdkWrapRequest *)request)->path);
            break;
        case 11:
            ((SdkWrapRequest *)typedWorker->request)->operation6Or11Result =
                func_003bb210(((SdkWrapRequest *)request)->resourceId);
            break;
        }
        if (((SdkWrapRequest *)typedWorker->request)->directory.handle != 0) {
            locked = func_0042ba20();
            H_Cdvd_Destroy(((SdkWrapRequest *)typedWorker->request)->directory.cdvd);
            ((SdkWrapRequest *)typedWorker->request)->directory.handle = 0;
            if (locked != 0) {
                func_0042ba70();
            }
        }
        locked = func_0042ba20();
        ((SdkWrapRequest *)worker->request)->state = 3;
        request = worker->request;
        typedRequest = (SdkWrapRequest *)request;
        if (((SdkWrapRequest *)request)->operation != 8 &&
            ((SdkWrapRequest *)request)->operation != 2) {
            nextRequest = ((SdkWrapRequest *)request)->next;
            typedNextRequest = (SdkWrapRequest *)nextRequest;
            if (nextRequest != NULL &&
                ((SdkWrapRequest *)nextRequest)->state == 0 &&
                (s8)((SdkWrapRequest *)nextRequest)->directoryPath[0] == 0) {
                typedNextRequest->state = 2;
                typedWorker->request = nextRequest;
                if (locked != 0) {
                    func_0042ba70();
                }
                continue;
            }
        }
        worker->ready = 0;
        if (locked == 0) {
            goto wait_start;
        }
        func_0042ba70();
        goto wait_start;
    }
}
/* Stream-close callback registered by func_004672c0; it lies inside func_00466e80's address range
 * but is missing from the retail function table. */
// FUN_004671C0
s32 sdkWrapStreamCloseUpdate(u8 *task)
{
    SdkWrapStreamWork *typedStreamWork;
    s32 completed;
    u8 *streamWork;
    s32 result;

    streamWork = ((SdkTask *)task)->work;
    typedStreamWork = (SdkWrapStreamWork *)streamWork;
    result = (s32)filerTakeCompletedRequest((u8 *)(((SdkWrapStreamWork *)streamWork)->handle), &completed, 0);
    if (completed != 0) {
        if (((SdkWrapStreamWork *)streamWork)->directory != NULL) {
            func_00440b68((const char *)D_007129A0, ((SdkWrapStreamWork *)streamWork)->directory + 0x10);
        } else {
            func_00440b68((const char *)D_007129C0);
        }
        if (result != 0) {
            func_003ef3a0(result);
        }
        if (typedStreamWork->directory != NULL) {
            H_Cdvd_Destroy(*(struct HCdvd **)&typedStreamWork->directory);
        }
        ((SdkWrapStreamWork *)streamWork)->handle = 0;
        typedStreamWork->directory = NULL;
        return -1;
    }
    return 0;
}


// FUN_00467290
void sdkWrapStreamCloseDestroy(u8 *task)
{
    jtbl_008873EC[0]((void *)((SdkTask *)task)->work);
}

/* Create a deferred-close task holding the stream and its acquired directory. taskHandle is
 * declared before work so the two locals land in the same registers as retail. */
// FUN_004672C0
s32 sdkWrapStreamCloseCreate(s32 stream, u8 *directory)
{
    s32 taskHandle;
    u8 *work;

    chkmemAllocSiteTag(D_00712978, 0x3C4);
    work = D_008873F4[0](1, 8, 0x40000);
    if (work == NULL) {
        return 0;
    }
    taskHandle = (s32)kwlnTaskCreateChild((void *)(NULL), (const void *)(D_007129E0), 0, 2, 2, sdkWrapStreamCloseUpdate, sdkWrapStreamCloseDestroy, (u8 *)(work));
    if (taskHandle == 0) {
        return 0;
    }
    if (directory != NULL) {
        func_00440b68((const char *)D_00712A00, directory + 0x10);
    }
    ((SdkWrapStreamWork *)work)->handle = stream;
    ((SdkWrapStreamWork *)work)->directory = directory;
    return taskHandle;
}

