#ifndef FCL_NAME_TAGS_API_H
#define FCL_NAME_TAGS_API_H

#include "type.h"

/* Expands names in the text byte buffer and returns that text address. */
u8 *fclExpandNameTags(u8 *text, u8 *firstName, u8 *secondName, u8 *thirdName, u8 *fourthName);

#endif
