#ifndef K_CLUMP_LIGHTING_API_H
#define K_CLUMP_LIGHTING_API_H

#include "type.h"

/* The clump light getters return independent byte pointers; the color store reads all four RGBA bytes. */
u8 *K_Clump_GetLightA(void);
u8 *K_Clump_GetLightB(void);
u8 *K_Clump_GetLightC(void);
void K_ClumpMatColorStore(u8 *material, u8 *color);

#endif
