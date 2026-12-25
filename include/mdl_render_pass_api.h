#ifndef MDL_RENDER_PASS_API_H
#define MDL_RENDER_PASS_API_H

#include "type.h"

struct Model;
struct MdlDrawState;
/* Model draw/update passes and matrix operations share the model/clump pointer transport. */
void mdlApplyModelMatrix(void *model, void *matrix, s32 combineOp);
s32 mdlComputeIndexedAttachMatrix(void *model, s32 index, void *destination);
void mdlClumpSetEnvMapState(void *clump);
void mdlClumpSetEnvMapValue(void *clump, s32 envMapValue);
void mdlDrawSkyPass(struct Model *model);
void mdlDrawVisibleAtomics(void *clump);
void mdlUpdateDrawState(struct MdlDrawState *owner);

#endif
