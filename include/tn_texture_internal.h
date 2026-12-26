#ifndef TN_TEXTURE_INTERNAL_H
#define TN_TEXTURE_INTERNAL_H

#include "type.h"

void TnSetTableBase(void *table);
void *TnGetTableBase(void);
u8 *TnUploadStreamTagged(u8 *stream);

#endif
