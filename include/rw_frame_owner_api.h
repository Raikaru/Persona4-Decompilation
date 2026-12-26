#ifndef RW_FRAME_OWNER_API_H
#define RW_FRAME_OWNER_API_H

struct RwFrame;
/* RwFrameCreate allocates and initializes a frame; NULL on failure. */
struct RwFrame *func_003e9320(void);
/* _rwObjectHasFrameSetFrame attaches any frame-bearing object, or detaches
 * it when frame is NULL. The SDK helper returns void. */
void func_003efd20(void *object, struct RwFrame *frame);

#endif
