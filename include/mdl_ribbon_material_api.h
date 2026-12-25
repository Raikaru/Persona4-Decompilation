#ifndef MDL_RIBBON_MATERIAL_API_H
#define MDL_RIBBON_MATERIAL_API_H

#include "type.h"

/* Four packed material color bytes; the setter temporarily substitutes alpha
 * 254 for 255 while writing the two material entries. */
typedef struct MdlRibbonColor {
    u8 c0, c1, c2, c3;
} MdlRibbonColor;

void mdlEffectSetRibbonMaterialColor(u8 *ribbons, u16 materialIndex, MdlRibbonColor *color);

#endif
