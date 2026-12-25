#ifndef MDL_EFFECT_GEOMETRY_API_H
#define MDL_EFFECT_GEOMETRY_API_H

#include "type.h"

/* Multipart geometry lifetime, texture setup/upload and wind fade rows. */
void mdlEffectDestroyMultipartGeometry(u8 *source);
void mdlEffectSetGeometryTexture(u8 *source, s32 texture);
void mdlEffectUploadGeometryTexture(u8 *geometry, s32 stream);
void mdlEffectBuildWindFadeRows(u8 *instance, u8 *parameters);
/* Ribbon update operates on the track and its packed color/point records. */
void mdlEffectInterpolateRibbonColors(u8 *track, u32 *colors);
void mdlEffectAdvanceRibbon(u8 *track, u16 trackIndex, u8 *point, f32 width);

#endif
